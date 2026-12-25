#!/usr/bin/env python3
"""
Pack materials.json and campus_instances.json into compact binary files
(materials.bin, instances.bin) so C++17 hitwh_builder has zero JSON parsing deps.
Also generates landmark waypoints & sign placements list.
"""
import json
import math
import struct
from pathlib import Path

SCRATCH = Path("/home/miraculy/.gemini/antigravity/brain/2a816640-bb15-46ef-a7e4-89cf6968b6fc/scratch")


def classify_material(name: str, alpha_mode: str) -> int:
    """
    Semantic material class ID for C++:
      0 = DEFAULT_ARCH (color-matched masonry/concrete/brick/tile)
      1 = GLASS (transparent stained/clear glass, priority 10)
      2 = ASPHALT (yuushya:asphalt)
      3 = LAWN (grass_block)
      4 = SAND (sand)
      5 = WATER (water)
      6 = GOLD_TRIM (gold_block / yellow accent)
      7 = EMISSIVE (froglight / sea_lantern)
      8 = WOOD (planks)
      9 = IRON_FENCE (iron bars / dark metal)
      10 = MARBLE_STONE (smooth_marble / stonetile / square_brick)
      11 = RED_TILE (scarlet_tile / terracotta)
      12 = FOLIAGE (leaves)
      13 = SKIP (shadow / invisible helper)
    """
    n = name.lower()
    if n == "shadow":
        return 13
    if n in ("pane", "facadeglass", "hcurtain", "portalglass", "clear", "smoke", "frost", "glassdeck", "strip", "hall", "aqua"):
        return 1
    if alpha_mode == "BLEND":
        return 1
    if n in ("asphalt", "simroad", "autumnroad"):
        return 2
    if n in ("lawn",):
        return 3
    if n in ("shoresand",):
        return 4
    if n in ("sea", "tide", "pond", "weihaibay", "whitecap"):
        return 5
    if n in ("brass",):
        return 6
    if n in ("creamlight", "bluelite", "readerglow", "light"):
        return 7
    if n in ("oak", "walnut", "beech", "ash"):
        return 8
    if n in ("gateiron", "steel", "chrome", "raisedmetal", "portalalloy"):
        return 9
    if n in ("granite", "polished", "terrazzo", "axiscourt", "axisgrey", "veined", "hotelstone", "renderedstone", "lime"):
        return 10
    if n in ("axisred", "roserock", "brick"):
        return 11
    if n in ("leaf", "sprig", "spruce", "boxwood", "pine", "muhly", "xzsneedles"):
        return 12
    return 0


def pack_materials():
    meta = json.loads((SCRATCH / "materials.json").read_text("utf-8"))
    mats = meta["materials"]
    with open(SCRATCH / "materials.bin", "wb") as out:
        out.write(struct.pack("<I", len(mats)))
        for m in mats:
            cls = classify_material(m["name"], m["alphaMode"])
            am = 0 if m["alphaMode"] == "OPAQUE" else (1 if m["alphaMode"] == "MASK" else 2)
            bf = m.get("baseColorFactor", [1, 1, 1, 1])
            em = m.get("emissiveFactor", [0, 0, 0])
            # Convert baseColorFactor linear -> sRGB 0..255
            def l2s(v):
                v = max(0.0, min(1.0, float(v)))
                s = v * 12.92 if v <= 0.0031308 else 1.055 * (v ** (1 / 2.4)) - 0.055
                return int(round(max(0.0, min(1.0, s)) * 255))
            r, g, b = l2s(bf[0]), l2s(bf[1]), l2s(bf[2])
            a = int(round(max(0.0, min(1.0, float(bf[3]))) * 255))
            is_em = 1 if (em[0] + em[1] + em[2]) > 0.4 else 0
            if is_em and cls == 0:
                cls = 7
            cutoff = int(round(float(m.get("alphaCutoff", 0.5)) * 255))
            img_idx = int(m.get("imgIndex", -1))
            out.write(struct.pack("<BBhBBBBBB", cls, am, img_idx, r, g, b, a, cutoff, is_em))
    print(f"[Materials] Packed {len(mats)} materials into materials.bin")


def yaw_to_dir4(yaw: float) -> int:
    # 0=north(-Z), 1=south(+Z), 2=east(+X), 3=west(-X)
    # In Three.js, local +Z rotated by yaw around Y gives (sin(yaw), cos(yaw))
    sx, sz = math.sin(yaw), math.cos(yaw)
    if abs(sx) > abs(sz):
        return 2 if sx > 0 else 3
    return 1 if sz > 0 else 0


def hex_to_bike_color(hx: str) -> int:
    # 0=blue, 1=gray, 2=red, 3=white, 4=yellow
    try:
        r = int(hx[0:2], 16)
        g = int(hx[2:4], 16)
        b = int(hx[4:6], 16)
    except Exception:
        return 0
    if r > 180 and g > 180 and b > 180:
        return 3
    if r > 160 and g > 130 and b < 110:
        return 4
    if r > 140 and r > g + 35 and r > b + 35:
        return 2
    if b > r + 25:
        return 0
    return 1


def pack_instances():
    inst = json.loads((SCRATCH / "campus_instances.json").read_text("utf-8"))
    tree_kind_map = {"broadleaf": 0, "pine": 1, "plane": 2, "small_tree": 3}

    # Combine GLB lamps + dusk lamps (deduplicated within 2.5m)
    all_lamps = []
    for lp in inst["lamps"]:
        all_lamps.append((lp["x"], lp["y"], lp["z"], yaw_to_dir4(lp["yaw"]), 1 if lp["k"] == "road_lamp" else 0))
    # dusk_lamps format: [x_data, y_data, z_height, radius] -> glb: (x_data, z_height, -y_data)
    for dl in inst["dusk_lamps"]:
        lx, ly, lz = float(dl[0]), float(dl[2]), -float(dl[1])
        if -1380 <= lx <= 450 and -1120 <= lz <= 800:
            # Check not duplicate within 3m
            dup = False
            for ex, ey, ez, _, _ in all_lamps:
                if abs(ex - lx) < 3.0 and abs(ez - lz) < 3.0:
                    dup = True
                    break
            if not dup:
                all_lamps.append((lx, ly, lz, 2 if lx < 0 else 3, 1))

    # Roads polylines: DATA.roads points are [x_data, y_data] -> glb (x, -y)
    road_segs = []
    for poly in inst["roads"]:
        for i in range(len(poly) - 1):
            x0, z0 = float(poly[i][0]), -float(poly[i][1])
            x1, z1 = float(poly[i + 1][0]), -float(poly[i + 1][1])
            if max(x0, x1) < -1380 or min(x0, x1) > 450 or max(z0, z1) < -1120 or min(z0, z1) > 800:
                continue
            road_segs.append((x0, z0, x1, z1))

    # Bridges: [x_data, y_data, angle, len, width, height, mat]
    bridges = []
    for br in inst.get("bridges", []):
        bx, bz = float(br[0]), -float(br[1])
        ang, blen, bw, bh = float(br[2]), float(br[3]), float(br[4]), float(br[5])
        if -1380 <= bx <= 450 and -1120 <= bz <= 800:
            bridges.append((bx, bz, ang, blen, bw, bh))

    with open(SCRATCH / "instances.bin", "wb") as out:
        # Trees: float x, y, z, scale; uint8 kind
        trees = inst["trees"]
        out.write(struct.pack("<I", len(trees)))
        for t in trees:
            out.write(struct.pack("<ffffB", t["x"], t["y"], t["z"], t["s"], tree_kind_map.get(t["k"], 0)))

        # Shrubs: float x, y, z, scale; uint8 kind (0=bush, 1=trimmed_hedge)
        shrubs = inst["shrubs"]
        out.write(struct.pack("<I", len(shrubs)))
        for s in shrubs:
            out.write(struct.pack("<ffffB", s["x"], s["y"], s["z"], s["s"], 1 if s["k"] == "trimmed_hedge" else 0))

        # Lamps: float x, y, z; uint8 dir4, kind
        out.write(struct.pack("<I", len(all_lamps)))
        for x, y, z, d, k in all_lamps:
            out.write(struct.pack("<fffBB", x, y, z, d, k))

        # ACs: float x, y, z; uint8 dir4
        acs = inst["ac_units"]
        out.write(struct.pack("<I", len(acs)))
        for a in acs:
            out.write(struct.pack("<fffB", a["x"], a["y"], a["z"], yaw_to_dir4(a["yaw"])))

        # Bikes: float x, y, z; uint8 dir4, color
        bikes = inst["bikes"]
        out.write(struct.pack("<I", len(bikes)))
        for b in bikes:
            out.write(struct.pack("<fffBB", b["x"], b["y"], b["z"], yaw_to_dir4(b["yaw"]), hex_to_bike_color(b["c"])))

        # Cones: float x, y, z
        cones = inst["cones"]
        out.write(struct.pack("<I", len(cones)))
        for c in cones:
            out.write(struct.pack("<fff", c["x"], c["y"], c["z"]))

        # Road segments: float x0, z0, x1, z1
        out.write(struct.pack("<I", len(road_segs)))
        for x0, z0, x1, z1 in road_segs:
            out.write(struct.pack("<ffff", x0, z0, x1, z1))

        # Bridges: float bx, bz, ang, blen, bw, bh
        out.write(struct.pack("<I", len(bridges)))
        for bx, bz, ang, blen, bw, bh in bridges:
            out.write(struct.pack("<ffffff", bx, bz, ang, blen, bw, bh))

    print(f"[Instances] Packed trees={len(trees)}, shrubs={len(shrubs)}, lamps={len(all_lamps)}, ACs={len(acs)}, bikes={len(bikes)}, cones={len(cones)}, road_segs={len(road_segs)}, bridges={len(bridges)}")

    # Also build clean landmark coordinates list (in MC X, Y, Z) for signs & Xaero waypoints!
    landmarks = [
        {"name": "南校门 (出生点)", "abbr": "南门", "x": 0, "y": 69, "z": 366, "color": 12},
        {"name": "哈工大星雕塑 (哈工大路)", "abbr": "工大星", "x": 5, "y": 69, "z": 748, "color": 6},
        {"name": "校训石 (规格严格 功夫到家)", "abbr": "校训", "x": 0, "y": 69, "z": 227, "color": 14},
        {"name": "阳光广场", "abbr": "阳光", "x": 0, "y": 69, "z": 90, "color": 14},
        {"name": "主楼 (H楼)", "abbr": "主楼", "x": 0, "y": 69, "z": 16, "color": 4},
        {"name": "图书馆", "abbr": "图书", "x": -265, "y": 93, "z": -727, "color": 11},
        {"name": "体育场 (操场)", "abbr": "体育", "x": -265, "y": 69, "z": 145, "color": 10},
        {"name": "篮球场", "abbr": "篮球", "x": -390, "y": 69, "z": 200, "color": 9},
        {"name": "网球场", "abbr": "网球", "x": -163, "y": 69, "z": 160, "color": 2},
        {"name": "金海滩 (海滨)", "abbr": "海滩", "x": -960, "y": 66, "z": -160, "color": 3},
        {"name": "小石岛防波堤", "abbr": "海堤", "x": -900, "y": 70, "z": -860, "color": 1},
        {"name": "日湖", "abbr": "日湖", "x": 65, "y": 69, "z": 130, "color": 11},
        {"name": "月湖与红顶小屋", "abbr": "月湖", "x": -93, "y": 69, "z": 129, "color": 12},
        {"name": "天鹅湖", "abbr": "天鹅", "x": -435, "y": 80, "z": -495, "color": 3},
        {"name": "工大时刻花钟", "abbr": "花钟", "x": -120, "y": 84, "z": -364, "color": 13},
        {"name": "望海园", "abbr": "望海", "x": -48, "y": 96, "z": -412, "color": 5},
        {"name": "赛车场", "abbr": "赛车", "x": -42, "y": 94, "z": -504, "color": 4},
        {"name": "研学楼 (1号楼)", "abbr": "研学", "x": 156, "y": 71, "z": 324, "color": 9},
        {"name": "科学与工业技术研究院", "abbr": "研究院", "x": 235, "y": 71, "z": 324, "color": 1},
        {"name": "功学楼 (G楼)", "abbr": "G楼", "x": -175, "y": 69, "z": 19, "color": 10},
        {"name": "明学楼 (M楼)", "abbr": "M楼", "x": -265, "y": 69, "z": 24, "color": 10},
        {"name": "宁学楼 (N楼)", "abbr": "N楼", "x": -351, "y": 85, "z": -603, "color": 10},
        {"name": "探海楼", "abbr": "探海", "x": -391, "y": 89, "z": -799, "color": 11},
        {"name": "安学楼 (A楼)", "abbr": "A楼", "x": 78, "y": 69, "z": -53, "color": 2},
        {"name": "博学楼 (B楼)", "abbr": "B楼", "x": -184, "y": 69, "z": -41, "color": 2},
        {"name": "崇学楼 (C楼)", "abbr": "C楼", "x": 165, "y": 71, "z": 95, "color": 2},
        {"name": "教学D楼", "abbr": "D楼", "x": 149, "y": 70, "z": 25, "color": 2},
        {"name": "怡学楼 (E楼)", "abbr": "E楼", "x": 166, "y": 71, "z": 144, "color": 2},
        {"name": "范学楼 (F楼)", "abbr": "F楼", "x": 228, "y": 71, "z": 124, "color": 2},
        {"name": "学子餐厅", "abbr": "学子", "x": -265, "y": 78, "z": -398, "color": 6},
        {"name": "学苑餐厅", "abbr": "学苑", "x": -177, "y": 79, "z": -240, "color": 6},
        {"name": "天雅轩餐厅", "abbr": "天雅", "x": 66, "y": 95, "z": -485, "color": 6},
        {"name": "创新创业园", "abbr": "双创", "x": -616, "y": 72, "z": -331, "color": 11},
        {"name": "十四公寓 (高区)", "abbr": "14寓", "x": 160, "y": 110, "z": -535, "color": 14},
        {"name": "东校门 (槐云路)", "abbr": "东门", "x": 248, "y": 72, "z": 40, "color": 12},
        {"name": "北校门 (通往海滨)", "abbr": "北门", "x": -514, "y": 78, "z": -565, "color": 12},
    ]
    (SCRATCH / "landmarks.json").write_text(json.dumps(landmarks, ensure_ascii=False, indent=2), "utf-8")
    print(f"[Landmarks] Saved {len(landmarks)} key HITWH landmarks")


if __name__ == "__main__":
    pack_materials()
    pack_instances()
