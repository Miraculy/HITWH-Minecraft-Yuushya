#!/usr/bin/env python3
"""
1) Decode all 217 raw campus textures into scratch/textures.bin (RGBA uint8).
2) Build & strictly validate the Yuushya 2.3.0 + Vanilla 1.21.1 block palette
   against yuushya-1.21.0-fabric-2.3.0.jar, exporting scratch/palette.json
   and scratch/palette.bin for the C++17 voxelizer & Anvil writer.
"""
import json
import struct
import zipfile
from pathlib import Path
from PIL import Image

SCRATCH = Path("/home/miraculy/.gemini/antigravity/brain/2a816640-bb15-46ef-a7e4-89cf6968b6fc/scratch")
YUUSHYA_JAR = Path("/home/miraculy/文档/mchitwh/mods/yuushya-1.21.0-fabric-2.3.0.jar")


def pack_textures():
    meta = json.loads((SCRATCH / "materials.json").read_text("utf-8"))
    images = meta["images"]
    tex_dir = SCRATCH / "textures_raw"
    out_path = SCRATCH / "textures.bin"
    total_px = 0
    with open(out_path, "wb") as out:
        out.write(struct.pack("<I", len(images)))
        for im_info in images:
            p = tex_dir / im_info["file"]
            im = Image.open(p).convert("RGBA")
            # Downscale huge textures (>512px) to max 512px for fast L2-cache sampling in C++
            if max(im.width, im.height) > 512:
                im.thumbnail((512, 512), Image.Resampling.LANCZOS)
            w, h = im.width, im.height
            out.write(struct.pack("<II", w, h))
            out.write(im.tobytes())
            total_px += w * h
    print(f"[Textures] Packed {len(images)} textures ({total_px/1e6:.1f}M pixels, {out_path.stat().st_size/1048576:.1f} MiB)")


def validate_yuushya_blocks(entries):
    with zipfile.ZipFile(YUUSHYA_JAR) as z:
        names = set(z.namelist())
        lt_ids = {n.split("/")[-1][:-5] for n in names if n.startswith("data/yuushya/loot_table/blocks/") and n.endswith(".json")}
        bs_cache = {}
        for idx, e in enumerate(entries):
            name = e["name"]
            props = e.get("props", {})
            if not name.startswith("yuushya:"):
                continue
            bid = name.split(":", 1)[1]
            assert bid in lt_ids, f"Yuushya block NOT registered (no loot table): {name}"
            bf = f"assets/yuushya/blockstates/{bid}.json"
            assert bf in names, f"Yuushya blockstate missing: {bf}"
            if bid not in bs_cache:
                bs_cache[bid] = json.loads(z.read(bf).decode("utf-8"))
            bs = bs_cache[bid]
            variants = bs.get("variants", {})
            if variants:
                # Parse allowed prop values across all variant keys
                allowed = {}
                for k in variants.keys():
                    if not k:
                        continue
                    for part in k.split(","):
                        if "=" in part:
                            pk, pv = part.split("=", 1)
                            allowed.setdefault(pk, set()).add(pv)
                # Ensure all provided props are valid & all required props are provided
                for pk, pv in props.items():
                    assert pk in allowed, f"{name}: invalid property '{pk}' (allowed: {sorted(allowed.keys())})"
                    assert pv in allowed[pk], f"{name}: invalid value {pk}={pv} (allowed: {sorted(allowed[pk])})"
                # Auto-fill missing required properties with deterministic valid default
                for pk, vals in allowed.items():
                    if pk not in props:
                        if "none" in vals:
                            props[pk] = "none"
                        elif "middle" in vals:
                            props[pk] = "middle"
                        elif "north" in vals:
                            props[pk] = "north"
                        elif "0" in vals:
                            props[pk] = "0"
                        elif "false" in vals:
                            props[pk] = "false"
                        else:
                            props[pk] = sorted(vals)[0]
                e["props"] = props
                # Verify exact combination matches at least one variant key (order-independent)
                if "" not in variants:
                    target_set = set(props.items())
                    matched = False
                    for k in variants.keys():
                        ks = set(tuple(p.split("=", 1)) for p in k.split(",") if "=" in p)
                        if ks == target_set:
                            matched = True
                            break
                    assert matched, f"{name}: props {props} did not match any variant in {list(variants.keys())[:5]}"
    print(f"[Validate] Verified ALL {sum(1 for e in entries if e['name'].startswith('yuushya:'))} Yuushya blockstates against JAR!")


def build_palette():
    full_cubes = json.loads((SCRATCH / "yuushya_full_cubes.json").read_text("utf-8"))

    entries = []
    name_to_id = {}

    def add(key, mc_name, props=None, rgb=None, category="special", yuushya_bonus=0):
        idx = len(entries)
        entries.append({
            "id": idx,
            "key": key,
            "name": mc_name,
            "props": dict(props or {}),
            "rgb": list(rgb) if rgb else [128, 128, 128],
            "category": category,
            "bonus": yuushya_bonus,
        })
        name_to_id[key] = idx
        return idx

    # --- Fixed Base Terrain & Nature (IDs 0..29) ---
    add("air", "minecraft:air")
    add("bedrock", "minecraft:bedrock", rgb=[60, 60, 60])
    add("deepslate", "minecraft:deepslate", rgb=[80, 80, 84])
    add("stone", "minecraft:stone", rgb=[126, 126, 126])
    add("dirt", "minecraft:dirt", rgb=[134, 96, 67])
    add("grass_block", "minecraft:grass_block", {"snowy": "false"}, rgb=[108, 152, 74])
    add("coarse_dirt", "minecraft:coarse_dirt", rgb=[119, 85, 59])
    add("sand", "minecraft:sand", rgb=[219, 207, 163])
    add("sandstone", "minecraft:sandstone", rgb=[216, 203, 155])
    add("gravel", "minecraft:gravel", rgb=[131, 127, 126])
    add("water", "minecraft:water", {"level": "0"}, rgb=[45, 95, 165])
    add("moss_block", "minecraft:moss_block", rgb=[89, 118, 45])
    add("clay", "minecraft:clay", rgb=[160, 166, 179])
    add("andesite", "minecraft:andesite", rgb=[136, 136, 136])
    add("cobblestone", "minecraft:cobblestone", rgb=[127, 127, 127])

    # Vegetation
    add("oak_log", "minecraft:oak_log", {"axis": "y"}, rgb=[109, 85, 50])
    add("spruce_log", "minecraft:spruce_log", {"axis": "y"}, rgb=[58, 37, 16])
    add("birch_log", "minecraft:birch_log", {"axis": "y"}, rgb=[216, 215, 210])
    add("dark_oak_log", "minecraft:dark_oak_log", {"axis": "y"}, rgb=[60, 46, 26])
    add("oak_leaves", "minecraft:oak_leaves", {"persistent": "true", "distance": "1"}, rgb=[72, 118, 42])
    add("spruce_leaves", "minecraft:spruce_leaves", {"persistent": "true", "distance": "1"}, rgb=[54, 86, 56])
    add("birch_leaves", "minecraft:birch_leaves", {"persistent": "true", "distance": "1"}, rgb=[88, 132, 58])
    add("dark_oak_leaves", "minecraft:dark_oak_leaves", {"persistent": "true", "distance": "1"}, rgb=[58, 96, 36])
    add("azalea_leaves", "minecraft:azalea_leaves", {"persistent": "true", "distance": "1"}, rgb=[90, 125, 48])
    add("flowering_azalea_leaves", "minecraft:flowering_azalea_leaves", {"persistent": "true", "distance": "1"}, rgb=[118, 126, 78])
    add("cherry_leaves", "minecraft:cherry_leaves", {"persistent": "true", "distance": "1"}, rgb=[225, 168, 190])
    add("lily_pad", "minecraft:lily_pad", rgb=[48, 112, 42])
    add("short_grass", "minecraft:short_grass", rgb=[90, 140, 60])
    add("dandelion", "minecraft:dandelion", rgb=[240, 220, 60])
    add("poppy", "minecraft:poppy", rgb=[210, 50, 45])
    add("cornflower", "minecraft:cornflower", rgb=[75, 115, 210])
    add("oxeye_daisy", "minecraft:oxeye_daisy", rgb=[230, 230, 220])
    add("pink_tulip", "minecraft:pink_tulip", rgb=[225, 150, 185])
    add("tree_base", "yuushya:tree_base", {"facing": "north"}, rgb=[150, 145, 140])

    # --- Yuushya Roads & Markings ---
    add("asphalt", "yuushya:asphalt", rgb=[66, 68, 72], category="road")
    for d in ["north", "south", "east", "west"]:
        add(f"road_edge_{d}", "yuushya:road_marking_0", {"facing": d}, rgb=[95, 97, 100])
        add(f"road_dash_{d}", "yuushya:road_marking_1", {"facing": d, "form": "0"}, rgb=[95, 97, 100])
        add(f"road_yellow_{d}", "yuushya:road_marking_7", {"facing": d, "form": "0"}, rgb=[140, 128, 82])
        add(f"road_light_{d}", "yuushya:road_light", {"facing": d}, rgb=[210, 210, 215])
        add(f"street_light_{d}", "yuushya:street_light", {"facing": d, "form": "0"}, rgb=[210, 210, 215])
        add(f"ac_{d}", "yuushya:air_conditioner", {"facing": d}, rgb=[210, 210, 210])
        add(f"cone_{d}", "yuushya:cone", {"facing": d}, rgb=[210, 70, 40])
        add(f"bench_oak_{d}", "yuushya:bench_raw_oak_wood", {"facing": d, "pos": "none"}, rgb=[150, 115, 78])
        add(f"iron_fence_{d}", "yuushya:black_iron_fence", {"facing": d, "pos": "middle"}, rgb=[45, 48, 52])
        add(f"road_fence_{d}", "yuushya:road_fence", {"facing": d, "pos": "middle"}, rgb=[200, 200, 205])
        add(f"bike_blue_{d}", "yuushya:bicycle_blue_concrete", {"facing": d}, rgb=[60, 100, 165])
        add(f"bike_gray_{d}", "yuushya:bicycle_gray_concrete", {"facing": d}, rgb=[100, 102, 106])
        add(f"bike_red_{d}", "yuushya:bicycle_red_concrete", {"facing": d}, rgb=[165, 55, 50])
        add(f"bike_white_{d}", "yuushya:bicycle_white_concrete", {"facing": d}, rgb=[215, 215, 218])
        add(f"bike_yellow_{d}", "yuushya:bicycle_yellow_concrete", {"facing": d}, rgb=[215, 175, 65])
        add(f"tactile_{d}", "yuushya:tactile_paving", {"facing": d}, rgb=[190, 154, 103])

    # Lights / Signs / Slabs / Bridges / Railings
    add("iron_bars", "minecraft:iron_bars", rgb=[90, 92, 95])
    add("sea_lantern", "minecraft:sea_lantern", rgb=[185, 215, 210])
    add("ochre_froglight", "minecraft:ochre_froglight", rgb=[245, 232, 180])
    add("glowstone", "minecraft:glowstone", rgb=[205, 165, 95])
    add("lantern", "minecraft:lantern", {"hanging": "false"}, rgb=[210, 175, 95])
    add("light_15", "minecraft:light", {"level": "15"}, rgb=[255, 255, 220])
    add("spruce_slab", "minecraft:spruce_slab", {"type": "bottom"}, rgb=[114, 84, 48])
    add("smooth_stone_slab", "minecraft:smooth_stone_slab", {"type": "bottom"}, rgb=[160, 160, 160])
    add("oak_fence", "minecraft:oak_fence", rgb=[162, 130, 78])
    add("spruce_fence", "minecraft:spruce_fence", rgb=[114, 84, 48])
    add("oak_sign_south", "minecraft:oak_sign", {"rotation": "0"}, rgb=[162, 130, 78])
    add("oak_sign_north", "minecraft:oak_sign", {"rotation": "8"}, rgb=[162, 130, 78])
    add("gold_block", "minecraft:gold_block", rgb=[246, 208, 61], category="metal")
    add("iron_block", "minecraft:iron_block", rgb=[220, 220, 220], category="metal")
    add("copper_block", "minecraft:waxed_copper_block", rgb=[192, 107, 79], category="metal")

    # --- Glass Palette (category="glass") ---
    glass_defs = [
        ("glass_green", "minecraft:green_stained_glass", [62, 98, 66]),
        ("glass_cyan", "minecraft:cyan_stained_glass", [76, 127, 153]),
        ("glass_light_blue", "minecraft:light_blue_stained_glass", [102, 153, 216]),
        ("glass_blue", "minecraft:blue_stained_glass", [51, 76, 178]),
        ("glass_gray", "minecraft:gray_stained_glass", [76, 76, 76]),
        ("glass_light_gray", "minecraft:light_gray_stained_glass", [153, 153, 153]),
        ("glass_black", "minecraft:black_stained_glass", [25, 25, 25]),
        ("glass_white", "minecraft:white_stained_glass", [235, 238, 240]),
        ("glass_clear", "minecraft:glass", [195, 220, 232]),
        ("glass_brown", "minecraft:brown_stained_glass", [102, 76, 51]),
        ("glass_tinted", "minecraft:tinted_glass", [45, 38, 52]),
    ]
    for k, n, rgb in glass_defs:
        add(k, n, rgb=rgb, category="glass")

    # --- Curated Yuushya Architectural Full Cubes (category="arch", bonus=-10!) ---
    yuushya_arch_ids = [
        "cream_worn_concrete", "white_worn_concrete", "yellow_worn_concrete",
        "smooth_marble", "chiseled_marble", "chiseled_vertical_marble",
        "smooth_stonetile", "smooth_sandtile", "smooth_dark_stonetile",
        "square_brick", "dark_square_bricks", "cut_tile", "scarlet_tile",
        "terracotta_cobblestone", "smoke_bricks", "black_bricks",
        "wore_lime_wall", "wore_stone", "wore_metal", "stone_with_dot",
        "columned_sandstone_a", "sandstone_acrylic", "top_reinforced_concrete",
        "white_concrete_top", "light_gray_concrete_top", "gray_concrete_top",
        "black_concrete_top", "brown_concrete_top", "orange_concrete_top",
        "red_concrete_top", "yellow_concrete_top", "blue_concrete_top",
        "cyan_concrete_top", "light_blue_concrete_top", "green_concrete_top",
        "lime_concrete_top", "pink_concrete_top", "purple_concrete_top",
        "white_acrylic", "black_acrylic", "blue_acrylic", "cyan_acrylic",
        "brown_acrylic", "yellow_acrylic", "blue_metal",
        "birch_framed_planks", "dark_oak_framed_planks", "acacia_framed_planks",
    ]
    # Also dynamically add any brick/marble/tile/plaster/stone/wood full cubes from yuushya_full_cubes.json
    extra_keywords = ("marble", "brick", "tile", "concrete", "plaster", "stone", "planks", "raw_wood", "terracotta")
    for bid, info in sorted(full_cubes.items()):
        if bid in yuushya_arch_ids:
            continue
        if any(bad in bid for bad in ("audio_", "blindwall", "compact", "road_marking", "tactile", "warning", "tatami", "straw", "wool", "asphalt", "framed_acrylic", "vertical_chiseled")):
            continue
        if any(kw in bid for kw in extra_keywords):
            yuushya_arch_ids.append(bid)

    for bid in yuushya_arch_ids:
        if bid not in full_cubes:
            continue
        info = full_cubes[bid]
        props = {}
        if "facing" in info["props"]:
            props["facing"] = "north"
        if "pos" in info["props"]:
            props["pos"] = "middle" if "middle" in info["props"]["pos"] else info["props"]["pos"][0]
        # Slightly adjust cream_worn_concrete & smooth_marble bonus so HITWH buildings showcase Yuushya!
        add(f"y_{bid}", f"yuushya:{bid}", props=props, rgb=info["rgb"], category="arch", yuushya_bonus=-10)

    # --- Curated Vanilla 1.21.1 Architectural Full Cubes (category="arch", bonus=0) ---
    vanilla_arch = [
        ("v_smooth_quartz", "minecraft:smooth_quartz", [236, 230, 223]),
        ("v_quartz_bricks", "minecraft:quartz_bricks", [234, 229, 221]),
        ("v_white_concrete", "minecraft:white_concrete", [207, 213, 214]),
        ("v_light_gray_concrete", "minecraft:light_gray_concrete", [125, 125, 115]),
        ("v_gray_concrete", "minecraft:gray_concrete", [54, 57, 61]),
        ("v_black_concrete", "minecraft:black_concrete", [8, 10, 15]),
        ("v_red_concrete", "minecraft:red_concrete", [142, 33, 33]),
        ("v_orange_concrete", "minecraft:orange_concrete", [224, 97, 1]),
        ("v_yellow_concrete", "minecraft:yellow_concrete", [241, 175, 21]),
        ("v_lime_concrete", "minecraft:lime_concrete", [94, 168, 24]),
        ("v_green_concrete", "minecraft:green_concrete", [73, 91, 36]),
        ("v_cyan_concrete", "minecraft:cyan_concrete", [21, 119, 136]),
        ("v_light_blue_concrete", "minecraft:light_blue_concrete", [36, 137, 199]),
        ("v_blue_concrete", "minecraft:blue_concrete", [45, 47, 143]),
        ("v_brown_concrete", "minecraft:brown_concrete", [96, 60, 32]),
        ("v_pink_concrete", "minecraft:pink_concrete", [213, 101, 143]),
        ("v_white_terracotta", "minecraft:white_terracotta", [209, 178, 161]),
        ("v_light_gray_terracotta", "minecraft:light_gray_terracotta", [135, 107, 98]),
        ("v_gray_terracotta", "minecraft:gray_terracotta", [58, 42, 36]),
        ("v_cyan_terracotta", "minecraft:cyan_terracotta", [86, 91, 91]),
        ("v_brown_terracotta", "minecraft:brown_terracotta", [77, 51, 36]),
        ("v_red_terracotta", "minecraft:red_terracotta", [143, 61, 47]),
        ("v_orange_terracotta", "minecraft:orange_terracotta", [161, 83, 37]),
        ("v_yellow_terracotta", "minecraft:yellow_terracotta", [186, 133, 35]),
        ("v_terracotta", "minecraft:terracotta", [152, 94, 68]),
        ("v_green_terracotta", "minecraft:green_terracotta", [76, 83, 42]),
        ("v_blue_terracotta", "minecraft:blue_terracotta", [74, 60, 91]),
        ("v_pink_terracotta", "minecraft:pink_terracotta", [162, 78, 79]),
        ("v_bricks", "minecraft:bricks", [150, 97, 83]),
        ("v_stone_bricks", "minecraft:stone_bricks", [122, 121, 122]),
        ("v_smooth_stone", "minecraft:smooth_stone", [158, 158, 158]),
        ("v_smooth_sandstone", "minecraft:smooth_sandstone", [224, 214, 170]),
        ("v_smooth_red_sandstone", "minecraft:smooth_red_sandstone", [181, 98, 32]),
        ("v_polished_andesite", "minecraft:polished_andesite", [132, 135, 134]),
        ("v_polished_diorite", "minecraft:polished_diorite", [192, 193, 194]),
        ("v_polished_granite", "minecraft:polished_granite", [154, 106, 89]),
        ("v_polished_deepslate", "minecraft:polished_deepslate", [72, 72, 73]),
        ("v_deepslate_tiles", "minecraft:deepslate_tiles", [54, 54, 55]),
        ("v_deepslate_bricks", "minecraft:deepslate_bricks", [70, 70, 71]),
        ("v_mud_bricks", "minecraft:mud_bricks", [137, 103, 79]),
        ("v_oak_planks", "minecraft:oak_planks", [162, 130, 78]),
        ("v_spruce_planks", "minecraft:spruce_planks", [114, 84, 48]),
        ("v_birch_planks", "minecraft:birch_planks", [192, 175, 121]),
        ("v_dark_oak_planks", "minecraft:dark_oak_planks", [66, 43, 20]),
        ("v_mangrove_planks", "minecraft:mangrove_planks", [117, 54, 48]),
        ("v_cherry_planks", "minecraft:cherry_planks", [226, 178, 172]),
        ("v_bamboo_planks", "minecraft:bamboo_planks", [193, 173, 80]),
        ("v_calcite", "minecraft:calcite", [223, 224, 220]),
        ("v_bone_block", "minecraft:bone_block", [229, 226, 208]),
        ("v_tuff_bricks", "minecraft:tuff_bricks", [98, 103, 95]),
        ("v_copper_oxidized", "minecraft:waxed_oxidized_copper", [82, 162, 132]),
        ("v_copper_weathered", "minecraft:waxed_weathered_copper", [108, 153, 110]),
        ("v_prismarine_bricks", "minecraft:prismarine_bricks", [99, 171, 158]),
        ("v_dark_prismarine", "minecraft:dark_prismarine", [51, 91, 75]),
        ("v_green_wool", "minecraft:green_wool", [84, 109, 27]),
        ("v_lime_wool", "minecraft:lime_wool", [112, 185, 25]),
        ("v_red_wool", "minecraft:red_wool", [160, 39, 34]),
        ("v_blue_wool", "minecraft:blue_wool", [53, 57, 157]),
    ]
    for k, n, rgb in vanilla_arch:
        add(k, n, rgb=rgb, category="arch", yuushya_bonus=0)

    validate_yuushya_blocks(entries)

    (SCRATCH / "palette.json").write_text(json.dumps({"entries": entries, "by_key": name_to_id}, ensure_ascii=False, indent=1), "utf-8")

    # Write compact binary palette for C++17 (exact block names, props, rgb, category, bonus)
    # Cat IDs: 0=special, 1=road, 2=glass, 3=arch, 4=metal
    cat_map = {"special": 0, "road": 1, "glass": 2, "arch": 3, "metal": 4}
    with open(SCRATCH / "palette.bin", "wb") as out:
        out.write(struct.pack("<I", len(entries)))
        for e in entries:
            kb = e["key"].encode("utf-8")
            nb = e["name"].encode("utf-8")
            out.write(struct.pack("<HH", len(kb), len(nb)))
            out.write(kb)
            out.write(nb)
            props = e["props"]
            out.write(struct.pack("<B", len(props)))
            for pk, pv in sorted(props.items()):
                pkb, pvb = pk.encode("utf-8"), str(pv).encode("utf-8")
                out.write(struct.pack("<BB", len(pkb), len(pvb)))
                out.write(pkb)
                out.write(pvb)
            r, g, b = e["rgb"]
            out.write(struct.pack("<BBBBb", r, g, b, cat_map.get(e["category"], 0), e["bonus"]))

    print(f"[Palette] Built {len(entries)} total blockstate entries ({sum(1 for e in entries if e['category']=='arch')} arch, {sum(1 for e in entries if e['name'].startswith('yuushya:'))} Yuushya)")


if __name__ == "__main__":
    pack_textures()
    build_palette()
