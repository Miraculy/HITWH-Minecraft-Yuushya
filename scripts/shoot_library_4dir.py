#!/usr/bin/env python3
"""Batch-capture HITWH Library from all 4 cardinal directions (South, North, East, West)
under 32-chunk Complementary Unbound shaders."""
import re
import shutil
import subprocess
import sys
from pathlib import Path

INST = Path("/home/miraculy/.minecraftx/instances/HITWH-Campus-1.21.1")
SAVE = INST / "saves" / "HITWH_Campus"
PREV = Path("/home/miraculy/文档/mchitwh/previews")
FINALIZE_SRC = Path("/home/miraculy/文档/mchitwh/scripts/finalize_world_and_config.py").read_text("utf-8")

# Library roof center: (-255.5, -727.5), X in [-292, -219], Z in [-777, -678], roof Y=118, ground Y=87-90
SHOTS = [
    # (filename, x, y, z, yaw, pitch, daytime, wait_sec, desc)
    ("ingame_lib_south.png", -255.5, 118.0, -638.0, 180.0, 15.0, 2400, 34.0, "南侧视角（由南向北望图书馆南立面）"),
    ("ingame_lib_north.png", -255.5, 118.0, -826.0, 0.0, 13.0, 9600, 34.0, "北侧视角（由北向南望图书馆北立面）"),
    ("ingame_lib_east.png", -155.0, 122.0, -727.5, 90.0, 13.0, 2200, 34.0, "东侧视角（由东向西望图书馆东立面）"),
    ("ingame_lib_west.png", -356.0, 118.0, -727.5, -90.0, 11.0, 9600, 34.0, "西侧视角（由西向东望图书馆西立面）"),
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
    bak = SAVE / "level.dat.bak_lib4dir"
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
        if bak.exists():
            shutil.move(bak, SAVE / "level.dat")
        pd = SAVE / "playerdata"
        if pd.exists():
            shutil.rmtree(pd)
        set_chat_vis(0)
        print("\n=== ALL 4 LIBRARY SHOTS COMPLETE & CLEAN SPAWN RESTORED ===", flush=True)


if __name__ == "__main__":
    main()
