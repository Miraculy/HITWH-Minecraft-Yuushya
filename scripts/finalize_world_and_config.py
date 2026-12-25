#!/usr/bin/env python3
"""
Finalize the HITWH Minecraft 1.21.1 world & XMCL instance:
  1) Write Minecraft 1.21.1 (DataVersion=3955) level.dat with exact South Gate Plaza spawn,
     Creative/Fly enabled, Peaceful, clean morning lighting, and flat Yellow Sea outside campus.
  2) Create 64x64 saves/HITWH_Campus/icon.png from our aerial render.
  3) Write options.txt (zh_CN + Yuushya & Continuity CTM packs enabled).
  4) Write Xaero's Minimap waypoints for all 36 HITWH campus landmarks.
  5) Download any remaining missing 1.21.1 Mojang asset objects.
"""
import concurrent.futures
import gzip
import hashlib
import json
import struct
import time
from pathlib import Path
from PIL import Image
import requests
from requests.adapters import HTTPAdapter

MC_ROOT = Path("/home/miraculy/.minecraftx")
INST_DIR = MC_ROOT / "instances" / "HITWH-Campus-1.21.1"
SAVE_DIR = INST_DIR / "saves" / "HITWH_Campus"
SCRATCH = Path("/home/miraculy/.gemini/antigravity/brain/2a816640-bb15-46ef-a7e4-89cf6968b6fc/scratch")


# ---------------- Minimal Big-Endian NBT Writer ----------------
class Nbt:
    def __init__(self):
        self.buf = bytearray()

    def _u8(self, v): self.buf.append(v & 0xFF)
    def _i8(self, v): self.buf.extend(struct.pack(">b", v))
    def _i16(self, v): self.buf.extend(struct.pack(">h", v))
    def _i32(self, v): self.buf.extend(struct.pack(">i", v))
    def _i64(self, v): self.buf.extend(struct.pack(">q", v))
    def _f32(self, v): self.buf.extend(struct.pack(">f", v))
    def _f64(self, v): self.buf.extend(struct.pack(">d", v))

    def _str_raw(self, s: str):
        b = s.encode("utf-8")
        self.buf.extend(struct.pack(">H", len(b)))
        self.buf.extend(b)

    def _hdr(self, t, name):
        self._u8(t)
        self._str_raw(name)

    def byte(self, name, v): self._hdr(1, name); self._i8(v)
    def short(self, name, v): self._hdr(2, name); self._i16(v)
    def int(self, name, v): self._hdr(3, name); self._i32(v)
    def long(self, name, v): self._hdr(4, name); self._i64(v)
    def float(self, name, v): self._hdr(5, name); self._f32(v)
    def double(self, name, v): self._hdr(6, name); self._f64(v)
    def string(self, name, v): self._hdr(8, name); self._str_raw(v)

    def begin_compound(self, name): self._hdr(10, name)
    def end_compound(self): self._u8(0)

    def begin_list(self, name, elem_type, count):
        self._hdr(9, name)
        self._u8(elem_type)
        self._i32(count)


def write_level_dat():
    SAVE_DIR.mkdir(parents=True, exist_ok=True)
    now_ms = int(time.time() * 1000)

    n = Nbt()
    n.begin_compound("")
    n.begin_compound("Data")

    n.int("DataVersion", 3955)
    n.int("version", 19133)
    n.begin_compound("Version")
    n.int("Id", 3955)
    n.string("Name", "1.21.1")
    n.string("Series", "main")
    n.byte("Snapshot", 0)
    n.end_compound()

    n.string("LevelName", "哈尔滨工业大学(威海) 1:1 校园 · 方块小镇")
    n.long("LastPlayed", now_ms)
    n.long("Time", 2000)
    n.long("DayTime", 2000)
    n.int("GameType", 1)           # Creative mode for campus exploration & building
    n.byte("allowCommands", 1)
    n.byte("Difficulty", 0)        # Peaceful
    n.byte("DifficultyLocked", 0)
    n.byte("hardcore", 0)
    n.byte("initialized", 1)
    n.byte("raining", 0)
    n.int("rainTime", 120000)
    n.byte("thundering", 0)
    n.int("thunderTime", 120000)
    n.int("clearWeatherTime", 120000)
    n.byte("WasModded", 1)

    # Spawn right inside South Gate Plaza looking due NORTH (yaw=180) straight at Motto Stone & Main Building H!
    n.int("SpawnX", 0)
    n.int("SpawnY", 69)
    n.int("SpawnZ", 366)
    n.float("SpawnAngle", 180.0)

    # Player tag for crisp initial camera pose & flying ready
    n.begin_compound("Player")
    n.int("playerGameType", 1)
    n.string("Dimension", "minecraft:overworld")
    n.begin_list("Pos", 6, 3)
    n._f64(0.5)
    n._f64(69.0)
    n._f64(366.5)
    n.begin_list("Rotation", 5, 2)
    n._f32(180.0)   # Due North (-Z) facing Main Building H!
    n._f32(-6.0)    # Slightly tilted up to admire South Gate & 79m Main Building spire!
    n.begin_list("Motion", 6, 3)
    n._f64(0.0); n._f64(0.0); n._f64(0.0)
    n.byte("OnGround", 1)
    n.float("Health", 20.0)
    n.int("foodLevel", 20)
    n.begin_compound("abilities")
    n.byte("mayfly", 1)
    n.byte("flying", 0)
    n.byte("instabuild", 1)
    n.byte("invulnerable", 1)
    n.byte("mayBuild", 1)
    n.float("flySpeed", 0.08)
    n.float("walkSpeed", 0.1)
    n.end_compound()
    n.end_compound()  # Player

    # GameRules (safe peaceful showcase campus)
    n.begin_compound("GameRules")
    for k, v in {
        "doMobSpawning": "false",
        "doFireTick": "false",
        "doWeatherCycle": "false",
        "doDaylightCycle": "true",
        "keepInventory": "true",
        "mobGriefing": "false",
        "doPatrolSpawning": "false",
        "doTraderSpawning": "false",
        "doInsomnia": "false",
        "spawnRadius": "0",
    }.items():
        n.string(k, v)
    n.end_compound()

    # WorldGenSettings: seamless flat Yellow Sea ocean (top Y=63) outside our 1824x1920 campus!
    n.begin_compound("WorldGenSettings")
    n.byte("bonus_chest", 0)
    n.byte("generate_features", 0)
    n.long("seed", 19852025)
    n.begin_compound("dimensions")

    # Overworld
    n.begin_compound("minecraft:overworld")
    n.string("type", "minecraft:overworld")
    n.begin_compound("generator")
    n.string("type", "minecraft:flat")
    n.begin_compound("settings")
    n.string("biome", "minecraft:ocean")
    n.byte("features", 0)
    n.byte("lakes", 0)
    n.begin_list("structure_overrides", 8, 0)
    # Layers from Y=-64 up to Y=63 (128 blocks total): 1 bedrock + 63 deepslate + 55 stone + 4 sand + 5 water
    layers = [
        ("minecraft:bedrock", 1),
        ("minecraft:deepslate", 63),
        ("minecraft:stone", 55),
        ("minecraft:sand", 4),
        ("minecraft:water", 5),
    ]
    n.begin_list("layers", 10, len(layers))
    for blk, h in layers:
        n.string("block", blk)
        n.int("height", h)
        n.end_compound()
    n.end_compound()  # settings
    n.end_compound()  # generator
    n.end_compound()  # overworld

    # Nether & End (standard so MC never complains)
    n.begin_compound("minecraft:the_nether")
    n.string("type", "minecraft:the_nether")
    n.begin_compound("generator")
    n.string("type", "minecraft:noise")
    n.string("settings", "minecraft:nether")
    n.begin_compound("biome_source")
    n.string("type", "minecraft:multi_noise")
    n.string("preset", "minecraft:nether")
    n.end_compound()
    n.end_compound()
    n.end_compound()

    n.begin_compound("minecraft:the_end")
    n.string("type", "minecraft:the_end")
    n.begin_compound("generator")
    n.string("type", "minecraft:noise")
    n.string("settings", "minecraft:end")
    n.begin_compound("biome_source")
    n.string("type", "minecraft:the_end")
    n.end_compound()
    n.end_compound()
    n.end_compound()

    n.end_compound()  # dimensions
    n.end_compound()  # WorldGenSettings

    n.begin_compound("DataPacks")
    n.begin_list("Enabled", 8, 1)
    n._str_raw("vanilla")
    n.begin_list("Disabled", 8, 0)
    n.end_compound()

    n.begin_list("ServerBrands", 8, 1)
    n._str_raw("fabric")

    n.begin_compound("DragonFight")
    n.byte("NeedsStateScanning", 0)
    n.byte("DragonKilled", 1)
    n.byte("PreviouslyKilled", 1)
    n.end_compound()

    n.end_compound()  # Data
    n.end_compound()  # root

    out_path = SAVE_DIR / "level.dat"
    with gzip.open(out_path, "wb") as gz:
        gz.write(n.buf)
    print(f"[level.dat] Wrote {out_path} ({out_path.stat().st_size} bytes)")


def write_world_icon():
    src = SCRATCH / "zoom_axis_main_v2.png"
    if not src.exists():
        return
    im = Image.open(src).convert("RGB")
    # Center square crop around Main Building H, Sunshine Plaza, Stadium, Lakes & South Gate
    side = min(im.width, im.height)
    left = (im.width - side) // 2
    top = (im.height - side) // 2
    icon = im.crop((left, top, left + side, top + side)).resize((64, 64), Image.Resampling.LANCZOS)
    icon.save(SAVE_DIR / "icon.png")
    # Also save as XMCL instance icon!
    icon_big = im.crop((left, top, left + side, top + side)).resize((256, 256), Image.Resampling.LANCZOS)
    icon_big.save(INST_DIR / "icon.png")
    print("[Icon] Wrote 64x64 world icon.png & 256x256 instance icon.png")


def write_options_txt():
    opts = [
        "version:3955",
        "lang:zh_cn",
        "renderDistance:14",
        "simulationDistance:8",
        "maxFps:120",
        "enableVsync:true",
        "ao:true",
        "biomeBlendRadius:2",
        "entityDistanceScaling:1.0",
        "gamma:1.0",
        "guiScale:0",
        "mipmapLevels:4",
        "particles:0",
        'resourcePacks:["vanilla","fabric","continuity:default","continuity:glass_pane_culling_fix","yuushya:ctm_support","yuushya:mcpatcher_feature"]',
        'incompatibleResourcePacks:[]',
        "soundCategory_music:0.4",
    ]
    (INST_DIR / "options.txt").write_text("\n".join(opts) + "\n", "utf-8")
    print("[Options] Wrote options.txt (zh_cn + Yuushya CTM + Continuity packs pre-enabled)")


def write_xaero_waypoints():
    landmarks = json.loads((SCRATCH / "landmarks.json").read_text("utf-8"))
    lines = [
        "#",
        "#waypoint:name:initials:x:y:z:color:disabled:type:set:rotate_on_tp:tp_yaw:visibility_type:destination",
        "#",
        "sets:gui.xaero_default:false:0",
    ]
    for lm in landmarks:
        # Format: waypoint:<name>:<initials>:<x>:<y>:<z>:<color>:<disabled>:<type>:<set>:<rotate>:<yaw>:<vis>:<dest>
        nm = lm["name"].replace(":", "-")
        abbr = lm["abbr"].replace(":", "-")
        lines.append(f"waypoint:{nm}:{abbr}:{lm['x']}:{lm['y']}:{lm['z']}:{lm['color']}:false:0:gui.xaero_default:false:0:0:false")
    content = "\n".join(lines) + "\n"

    # Write in Xaero 26.x path (`xaero/minimap/HITWH_Campus/dim%0/mw$default_1.txt`)
    # AND legacy path (`XaeroWaypoints/HITWH_Campus/dim%0/mw$default_1.txt`) for maximum compatibility!
    for rel in [
        "xaero/minimap/HITWH_Campus/dim%0/mw$default_1.txt",
        "XaeroWaypoints/HITWH_Campus/dim%0/mw$default_1.txt",
    ]:
        p = INST_DIR / rel
        p.parent.mkdir(parents=True, exist_ok=True)
        p.write_text(content, "utf-8")
    print(f"[Xaero] Wrote {len(landmarks)} HITWH campus waypoints!")


def finish_missing_assets():
    idx_path = MC_ROOT / "assets" / "indexes" / "17.json"
    if not idx_path.exists():
        return
    objs = json.loads(idx_path.read_text("utf-8")).get("objects", {})
    obj_root = MC_ROOT / "assets" / "objects"
    missing = []
    seen = set()
    for _, info in objs.items():
        h = info["hash"]
        if h in seen:
            continue
        seen.add(h)
        p = obj_root / h[:2] / h
        if not p.exists() or p.stat().st_size != info["size"]:
            missing.append((h, info["size"], p))
    print(f"[Assets] Missing objects check: {len(missing)} / {len(seen)}")
    if not missing:
        return

    sess = requests.Session()
    adp = HTTPAdapter(pool_connections=32, pool_maxsize=32)
    sess.mount("https://", adp)
    sess.headers.update({"User-Agent": "HITWH-MC-Setup/1.0"})

    def fetch_one(item):
        h, sz, dest = item
        dest.parent.mkdir(parents=True, exist_ok=True)
        for base in ["https://resources.download.minecraft.net", "https://bmclapi2.bangbang93.com/assets"]:
            try:
                r = sess.get(f"{base}/{h[:2]}/{h}", timeout=(5, 12))
                r.raise_for_status()
                if len(r.content) == sz and hashlib.sha1(r.content).hexdigest() == h:
                    tmp = dest.with_suffix(".part")
                    tmp.write_bytes(r.content)
                    tmp.replace(dest)
                    return True
            except Exception:
                pass
        return False

    ok = fail = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=24) as ex:
        for res in ex.map(fetch_one, missing):
            if res: ok += 1
            else: fail += 1
    print(f"[Assets] Downloaded {ok} remaining objects (failed={fail})")


if __name__ == "__main__":
    write_level_dat()
    write_world_icon()
    write_options_txt()
    write_xaero_waypoints()
    finish_missing_assets()
    print("=== WORLD & INSTANCE FINALIZATION COMPLETE ===")
