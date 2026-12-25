#!/usr/bin/env python3
"""Batch-capture 4 iconic HITWH campus angles under 32-chunk Complementary Unbound shaders."""
import re
import shutil
import subprocess
import sys
from pathlib import Path

INST = Path("/home/miraculy/.minecraftx/instances/HITWH-Campus-1.21.1")
SAVE = INST / "saves" / "HITWH_Campus"
PREV = Path("/home/miraculy/文档/mchitwh/previews")
SCRATCH = Path("/home/miraculy/.gemini/antigravity/brain/2a816640-bb15-46ef-a7e4-89cf6968b6fc/scratch")
FINALIZE_SRC = Path("/home/miraculy/文档/mchitwh/scripts/finalize_world_and_config.py").read_text("utf-8")

SHOTS = [
    # (filename, x, y, z, yaw, pitch, daytime, wait_sec, desc)
    ("ingame_angle_south_gate.png", 0.5, 76.0, 426.0, 180.0, -3.5, 2200, 38.0, "南校门正面与中轴线远眺主楼"),
    ("ingame_angle_stadium.png", -192.0, 114.0, 236.0, 142.0, 24.0, 2800, 42.0, "田径体育场、足球场与篮球场俯瞰"),
    ("ingame_angle_library.png", -185.0, 140.0, -638.0, 141.0, 17.0, 2400, 45.0, "图书馆椭圆幕墙与北校区全景"),
    ("ingame_angle_coast.png", -855.0, 96.0, -25.0, 132.0, 11.0, 12300, 45.0, "金海滩、小石岛湾与黄海落日"),
]


def set_camera_level_dat(x, y, z, yaw, pitch, daytime):
    pd = SAVE / "playerdata"
    if pd.exists():
        shutil.rmtree(pd)
    mod = (
        FINALIZE_SRC
        .replace("n._f64(0.5)\n    n._f64(69.0)\n    n._f64(366.5)", f"n._f64({x})\n    n._f64({y})\n    n._f64({z})")
        .replace("n._f32(180.0)", f"n._f32({yaw})")
        .replace("n._f32(-6.0)", f"n._f32({pitch})")
        .replace('n.byte("flying", 0)', 'n.byte("flying", 1)')
        .replace('n.int("SpawnX", 0)', f'n.int("SpawnX", {int(round(x))})')
        .replace('n.int("SpawnY", 69)', f'n.int("SpawnY", {int(round(y))})')
        .replace('n.int("SpawnZ", 366)', f'n.int("SpawnZ", {int(round(z))})')
        .replace('n.long("DayTime", 2000)', f'n.long("DayTime", {daytime})')
    )
    ns = {}
    exec(mod, ns)
    ns["write_level_dat"]()


def set_chat_vis(val: int):
    opt = INST / "options.txt"
    txt = opt.read_text("utf-8")
    if "chatVisibility:" in txt:
        txt = re.sub(r"^chatVisibility:.*$", f"chatVisibility:{val}", txt, flags=re.M)
    else:
        txt += f"chatVisibility:{val}\n"
    opt.write_text(txt, "utf-8")


def main():
    # Backup original clean level.dat
    bak = SAVE / "level.dat.bak_multishot"
    shutil.copy2(SAVE / "level.dat", bak)
    set_chat_vis(2)

    cap_script = Path("/home/miraculy/文档/mchitwh/scripts/capture_ingame_screenshots.py")
    try:
        for idx, (fname, x, y, z, yaw, pitch, daytime, wsec, desc) in enumerate(SHOTS, 1):
            print(f"\n=== [{idx}/{len(SHOTS)}] {desc} -> {fname} ===", flush=True)
            set_camera_level_dat(x, y, z, yaw, pitch, daytime)
            ct = cap_script.read_text("utf-8")
            ct = re.sub(r">=\s*[0-9.]+\s*:", f">= {wsec}:", ct)
            cap_script.write_text(ct, "utf-8")
            out_path = PREV / fname
            r = subprocess.run([sys.executable, "-u", str(cap_script), "HITWH_Campus", str(out_path)], check=False)
            print(f"=== [{idx}/{len(SHOTS)}] exit={r.returncode}, exists={out_path.exists()} ===", flush=True)
    finally:
        # Always restore clean South Gate spawn & chatVisibility:0 & clean gl_snap!
        if bak.exists():
            shutil.move(bak, SAVE / "level.dat")
        pd = SAVE / "playerdata"
        if pd.exists():
            shutil.rmtree(pd)
        set_chat_vis(0)
        for fn in ["gl_snap.c", "gl_snap.so", "snap_trigger", "mc_snap.ppm"]:
            (SCRATCH / fn).unlink(missing_ok=True)
        print("\n=== ALL 4 SHOTS COMPLETE & CLEAN SPAWN RESTORED ===", flush=True)


if __name__ == "__main__":
    main()
