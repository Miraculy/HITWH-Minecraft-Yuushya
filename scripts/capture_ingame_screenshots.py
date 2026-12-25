#!/usr/bin/env python3
"""
Launch the real installed Minecraft 1.21.1 + Fabric 0.20.1 + Yuushya 2.3.0 client
into HITWH_Campus using --quickPlaySingleplayer, wait for chunks to render on the GPU,
trigger Minecraft's native F2 screenshot (via X11/XTest), and exit cleanly.
"""
import ctypes
import ctypes.util
import json
import os
import shutil
import signal
import subprocess
import sys
import time
import zipfile
from pathlib import Path

MC_ROOT = Path("/home/miraculy/.minecraftx")
INST = MC_ROOT / "instances" / "HITWH-Campus-1.21.1"
JAVA = MC_ROOT / "jre" / "java-runtime-delta" / "bin" / "java"
NATIVES = MC_ROOT / "versions" / "1.21.1-fabric0.20.1" / "1.21.1-fabric0.20.1-natives"


def rule_matches_linux(rules) -> bool:
    if not rules:
        return True
    allowed = False
    for r in rules:
        action = r.get("action") == "allow"
        os_req = r.get("os")
        if os_req is None:
            allowed = action
        else:
            if os_req.get("name", "linux") == "linux" and os_req.get("arch", "x86_64") in ("x86_64", "x64"):
                allowed = action
    return allowed


def maven_to_path(name: str) -> str:
    parts = name.split(":")
    g, a, v = parts[0], parts[1], parts[2]
    cls = f"-{parts[3]}" if len(parts) > 3 else ""
    return f"{g.replace('.', '/')}/{a}/{v}/{a}-{v}{cls}.jar"


def build_classpath():
    v1211 = json.loads((MC_ROOT / "versions" / "1.21.1" / "1.21.1.json").read_text("utf-8"))
    fab = json.loads((MC_ROOT / "versions" / "1.21.1-fabric0.20.1" / "1.21.1-fabric0.20.1.json").read_text("utf-8"))
    lib_root = MC_ROOT / "libraries"
    NATIVES.mkdir(parents=True, exist_ok=True)

    cp = []
    seen = set()
    # Fabric libs first (ASM 9.10.1, loader, mixin, intermediary)
    for lib in fab["libraries"]:
        p = lib_root / maven_to_path(lib["name"])
        assert p.exists(), f"Missing fabric lib: {p}"
        if str(p) not in seen:
            cp.append(str(p)); seen.add(str(p))

    for lib in v1211["libraries"]:
        if not rule_matches_linux(lib.get("rules")):
            continue
        art = (lib.get("downloads") or {}).get("artifact")
        if not art:
            continue
        p = lib_root / art["path"]
        assert p.exists(), f"Missing mc lib: {p}"
        if "natives-linux" in p.name:
            with zipfile.ZipFile(p) as z:
                for n in z.namelist():
                    if n.endswith(".so"):
                        dst = NATIVES / Path(n).name
                        if not dst.exists():
                            dst.write_bytes(z.read(n))
        if str(p) not in seen:
            cp.append(str(p)); seen.add(str(p))

    client_jar = MC_ROOT / "versions" / "1.21.1" / "1.21.1.jar"
    cp.append(str(client_jar))
    return cp


def find_mc_window_id():
    try:
        out = subprocess.check_output(["xwininfo", "-root", "-tree"], env={**os.environ, "DISPLAY": ":0"}, text=True)
        for line in out.splitlines():
            if "Minecraft" in line:
                wid_str = line.strip().split()[0]
                return int(wid_str, 16)
    except Exception as e:
        print("xwininfo err:", e)
    return None


class XKeyEvent(ctypes.Structure):
    _fields_ = [
        ("type", ctypes.c_int),
        ("serial", ctypes.c_ulong),
        ("send_event", ctypes.c_int),
        ("display", ctypes.c_void_p),
        ("window", ctypes.c_ulong),
        ("root", ctypes.c_ulong),
        ("subwindow", ctypes.c_ulong),
        ("time", ctypes.c_ulong),
        ("x", ctypes.c_int),
        ("y", ctypes.c_int),
        ("x_root", ctypes.c_int),
        ("y_root", ctypes.c_int),
        ("state", ctypes.c_uint),
        ("keycode", ctypes.c_uint),
        ("same_screen", ctypes.c_int),
        ("_pad", ctypes.c_long * 16),
    ]


def press_x11_key(wid, keysym_hex: int):
    x11 = ctypes.cdll.LoadLibrary("libX11.so.6")
    xtst = ctypes.cdll.LoadLibrary("libXtst.so.6")
    x11.XOpenDisplay.restype = ctypes.c_void_p
    x11.XDefaultRootWindow.restype = ctypes.c_ulong
    x11.XDefaultRootWindow.argtypes = [ctypes.c_void_p]
    dpy = x11.XOpenDisplay(b":0")
    if not dpy:
        print("Failed to open X11 display :0")
        return False
    root = x11.XDefaultRootWindow(dpy)
    keycode = x11.XKeysymToKeycode(dpy, ctypes.c_ulong(keysym_hex))
    print(f"Sending XSendEvent + XTest keycode {keycode} (keysym 0x{keysym_hex:x}) to wid={hex(wid) if wid else None}", flush=True)
    if wid:
        ev = XKeyEvent()
        ev.type = 2  # KeyPress
        ev.send_event = 1
        ev.display = dpy
        ev.window = wid
        ev.root = root
        ev.same_screen = 1
        ev.keycode = keycode
        x11.XSendEvent(dpy, ctypes.c_ulong(wid), 1, ctypes.c_long(1), ctypes.byref(ev))
        x11.XFlush(dpy)
        time.sleep(0.08)
        ev.type = 3  # KeyRelease
        x11.XSendEvent(dpy, ctypes.c_ulong(wid), 1, ctypes.c_long(2), ctypes.byref(ev))
        x11.XFlush(dpy)
        time.sleep(0.2)
    xtst.XTestFakeKeyEvent(dpy, keycode, 1, 0)
    x11.XFlush(dpy)
    time.sleep(0.08)
    xtst.XTestFakeKeyEvent(dpy, keycode, 0, 0)
    x11.XFlush(dpy)
    x11.XCloseDisplay(dpy)
    return True


def run_capture(world_folder: str, out_png: Path, hide_hud: bool = False):
    cp = build_classpath()
    scratch = Path("/home/miraculy/.gemini/antigravity/brain/2a816640-bb15-46ef-a7e4-89cf6968b6fc/scratch")
    snap_so = scratch / "gl_snap.so"
    trig_path = scratch / "snap_trigger"
    ppm_path = scratch / "mc_snap.ppm"
    trig_path.unlink(missing_ok=True)
    ppm_path.unlink(missing_ok=True)

    cmd = [
        str(JAVA),
        "-Xms2G", "-Xmx6G",
        f"-Djava.library.path={NATIVES}",
        "-DFabricMcEmu= net.minecraft.client.main.Main ",
        "-cp", ":".join(cp),
        "net.fabricmc.loader.impl.launch.knot.KnotClient",
        "--username", "Miraculy",
        "--version", "1.21.1-fabric0.20.1",
        "--gameDir", str(INST),
        "--assetsDir", str(MC_ROOT / "assets"),
        "--assetIndex", "17",
        "--uuid", "c3ec330fe4634e15a3e641f78188ee57",
        "--accessToken", "0",
        "--userType", "msa",
        "--versionType", "release",
        "--width", "1600",
        "--height", "900",
        "--quickPlaySingleplayer", world_folder,
    ]
    env = os.environ.copy()
    env["DISPLAY"] = ":0"
    env.setdefault("XDG_RUNTIME_DIR", f"/run/user/{os.getuid()}")
    env["__NV_PRIME_RENDER_OFFLOAD"] = "1"
    env["__GLX_VENDOR_LIBRARY_NAME"] = "nvidia"
    env["LD_PRELOAD"] = str(snap_so)
    env["MC_SNAP_TRIGGER"] = str(trig_path)
    env["MC_SNAP_OUTPUT"] = str(ppm_path)

    print(f"[Launch] Starting real MC 1.21.1 + Fabric + Yuushya 2.3.0 -> {world_folder}...", flush=True)
    proc = subprocess.Popen(cmd, cwd=str(INST), env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True)

    joined_time = None
    t_start = time.time()
    triggered = False
    captured = False

    import select
    fd = proc.stdout.fileno()
    buf = ""
    while proc.poll() is None:
        r, _, _ = select.select([fd], [], [], 0.25)
        if r:
            chunk = os.read(fd, 4096).decode("utf-8", errors="replace")
            if chunk:
                buf += chunk
                while "\n" in buf:
                    line, buf = buf.split("\n", 1)
                    if any(k in line for k in ["Loading Minecraft", "Yuushya", "joined the game", "GL_SNAP", "OpenGL Renderer", "ERROR", "Crash"]):
                        if "create:" not in line and "audio_" not in line and "Missing textures" not in line and "hitbox" not in line and "Failed to load model" not in line:
                            print("  [MC]", line[:180], flush=True)
                    if "joined the game" in line or "Yuushya系列作品" in line or "logged in with entity id" in line:
                        if joined_time is None:
                            joined_time = time.time()
                            print("[Launch] Entered HITWH world! Waiting 10s for Sodium to mesh all campus chunks...", flush=True)
                    if "[GL_SNAP] Captured" in line:
                        captured = True

        if joined_time and not triggered and (time.time() - joined_time) >= 34.0:
            triggered = True
            trig_path.write_text("1")
            print("[Capture] Triggered OpenGL framebuffer capture!", flush=True)

        if captured and ppm_path.exists() and ppm_path.stat().st_size > 100000:
            time.sleep(0.3)
            break

        if time.time() - t_start > 160:
            print("[Launch] Timeout reached!", flush=True)
            break

    if proc.poll() is None:
        proc.send_signal(signal.SIGINT)
        try:
            proc.wait(timeout=15)
        except subprocess.TimeoutExpired:
            proc.terminate()
            proc.wait(timeout=5)

    if ppm_path.exists() and ppm_path.stat().st_size > 100000:
        from PIL import Image
        out_png.parent.mkdir(parents=True, exist_ok=True)
        Image.open(ppm_path).save(out_png)
        ppm_path.unlink(missing_ok=True)
        print(f"[Saved] Crisp in-game PNG -> {out_png} ({out_png.stat().st_size // 1024} KB)", flush=True)
        return True
    return False


if __name__ == "__main__":
    world = sys.argv[1] if len(sys.argv) > 1 else "HITWH_Campus"
    out = Path(sys.argv[2]) if len(sys.argv) > 2 else Path("/home/miraculy/文档/mchitwh/previews/ingame_south_gate.png")
    hide = "--no-hud" in sys.argv
    ok = run_capture(world, out, hide_hud=hide)
    sys.exit(0 if ok else 1)
