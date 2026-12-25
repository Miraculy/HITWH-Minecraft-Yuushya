#!/usr/bin/env python3
"""Download & install Minecraft 1.21.1 + Fabric 0.20.1 + JRE 21 + Modpack into XMCL."""
import concurrent.futures
import hashlib
import json
import os
import shutil
import tarfile
import time
from pathlib import Path
import requests
from requests.adapters import HTTPAdapter

SESSION = requests.Session()
_ADAPTER = HTTPAdapter(pool_connections=48, pool_maxsize=48)
SESSION.mount("https://", _ADAPTER)
SESSION.mount("http://", _ADAPTER)
SESSION.headers.update({"User-Agent": "HITWH-MC-Setup/1.0 (XMCL Fabric 1.21.1)"})

MC_ROOT = Path("/home/miraculy/.minecraftx")
XMCL_CFG = Path("/home/miraculy/.config/xmcl")
INST_ID = "HITWH-Campus-1.21.1"
INST_DIR = MC_ROOT / "instances" / INST_ID
WORKSPACE_MODS = Path("/home/miraculy/文档/mchitwh/mods")
SCRATCH = Path("/home/miraculy/.gemini/antigravity/brain/2a816640-bb15-46ef-a7e4-89cf6968b6fc/scratch")

MODS = [
    ("yuushya-1.21.0-fabric-2.3.0.jar", "https://cdn.modrinth.com/data/lfVtagkm/versions/dVVX3bpL/yuushya-1.21.0-fabric-2.3.0.jar"),
    ("yuushya-modelling-1.21.0-fabric-2.2.0.jar", "https://cdn.modrinth.com/data/RxVV6ldg/versions/tjRQ2XTt/yuushya-modelling-1.21.0-fabric-2.2.0.jar"),
    ("architectury-13.0.12-fabric.jar", "https://cdn.modrinth.com/data/lhGA9TYQ/versions/WklfM1A0/architectury-13.0.12-fabric.jar"),
    ("fabric-api-0.116.19+1.21.1.jar", "https://cdn.modrinth.com/data/P7dR8mSH/versions/xAFIszFy/fabric-api-0.116.19%2B1.21.1.jar"),
    ("continuity-3.0.0+1.21.jar", "https://cdn.modrinth.com/data/1IjD5062/versions/kSPJ4hQv/continuity-3.0.0%2B1.21.jar"),
    ("sodium-fabric-0.6.13+mc1.21.1.jar", "https://cdn.modrinth.com/data/AANobbMI/versions/u1OEbNKx/sodium-fabric-0.6.13%2Bmc1.21.1.jar"),
    ("iris-fabric-1.8.8+mc1.21.1.jar", "https://cdn.modrinth.com/data/YL57xq9U/versions/zsoi0dso/iris-fabric-1.8.8%2Bmc1.21.1.jar"),
    ("ferritecore-7.0.3-fabric.jar", "https://cdn.modrinth.com/data/uXXizFIs/versions/sOzRw3CG/ferritecore-7.0.3-fabric.jar"),
    ("lithium-fabric-0.15.4+mc1.21.1.jar", "https://cdn.modrinth.com/data/gvQqBUqZ/versions/N08Z8wog/lithium-fabric-0.15.4%2Bmc1.21.1.jar"),
    ("xaerominimap-fabric-1.21.1-26.6.0.jar", "https://cdn.modrinth.com/data/1bokaNcj/versions/W4dcLcUs/xaerominimap-fabric-1.21.1-26.6.0.jar"),
    ("xaeroworldmap-fabric-1.21.1-1.47.0.jar", "https://cdn.modrinth.com/data/NcUtCpym/versions/XIR7GzC3/xaeroworldmap-fabric-1.21.1-1.47.0.jar"),
]

HEADERS = {"User-Agent": "HITWH-MC-Setup/1.0 (XMCL Fabric 1.21.1)"}


def sha1_file(path: Path) -> str:
    h = hashlib.sha1()
    with open(path, "rb") as f:
        while chunk := f.read(65536):
            h.update(chunk)
    return h.hexdigest()


def download(url: str, dest: Path, expected_sha1: str = None, retries: int = 3):
    dest.parent.mkdir(parents=True, exist_ok=True)
    if dest.exists() and dest.stat().st_size > 0:
        if not expected_sha1 or sha1_file(dest) == expected_sha1:
            return "cached"
    urls = [url]
    if "piston-data.mojang.com" in url or "libraries.minecraft.net" in url or "resources.download.minecraft.net" in url:
        bmcl = url.replace("https://piston-data.mojang.com", "https://bmclapi2.bangbang93.com") \
                  .replace("https://libraries.minecraft.net", "https://bmclapi2.bangbang93.com/maven") \
                  .replace("https://resources.download.minecraft.net", "https://bmclapi2.bangbang93.com/assets")
        urls.insert(0, bmcl)
    last_err = None
    for attempt in range(retries):
        for u in urls:
            try:
                tmp = dest.with_suffix(dest.suffix + ".part")
                with SESSION.get(u, timeout=(5, 15), stream=True) as resp:
                    resp.raise_for_status()
                    with open(tmp, "wb") as out:
                        for chunk in resp.iter_content(chunk_size=65536):
                            if chunk:
                                out.write(chunk)
                if expected_sha1 and sha1_file(tmp) != expected_sha1:
                    tmp.unlink(missing_ok=True)
                    raise ValueError(f"SHA1 mismatch for {dest.name}")
                tmp.replace(dest)
                return "downloaded"
            except Exception as e:
                last_err = e
        time.sleep(0.3 * (attempt + 1))
    raise RuntimeError(f"Failed to download {url}: {last_err}")


def install_jre21():
    jre_dir = MC_ROOT / "jre" / "java-runtime-delta"
    java_bin = jre_dir / "bin" / "java"
    if java_bin.exists():
        print("[JRE 21] Already installed:", java_bin)
        return str(java_bin)
    print("[JRE 21] Downloading Adoptium Temurin 21 JRE (linux x64)...")
    tar_path = SCRATCH / "temurin21-jre.tar.gz"
    url = "https://api.adoptium.net/v3/binary/latest/21/ga/linux/x64/jre/hotspot/normal/eclipse"
    download(url, tar_path)
    print("[JRE 21] Extracting to", jre_dir)
    tmp_extract = MC_ROOT / "jre" / "_tmp_jre21"
    if tmp_extract.exists():
        shutil.rmtree(tmp_extract)
    tmp_extract.mkdir(parents=True, exist_ok=True)
    with tarfile.open(tar_path, "r:gz") as tf:
        tf.extractall(tmp_extract, filter="tar")
    # Move inner directory (jdk-21.0.x+...-jre) to java-runtime-delta
    subdirs = [p for p in tmp_extract.iterdir() if p.is_dir()]
    if jre_dir.exists():
        shutil.rmtree(jre_dir)
    shutil.move(str(subdirs[0]), str(jre_dir))
    shutil.rmtree(tmp_extract, ignore_errors=True)
    tar_path.unlink(missing_ok=True)
    assert java_bin.exists(), f"Missing {java_bin}"
    print("[JRE 21] Installed successfully:", java_bin)
    return str(java_bin)


def register_java_xmcl(java_path: str):
    import subprocess
    out = subprocess.check_output([java_path, "-version"], stderr=subprocess.STDOUT).decode("utf-8", errors="replace")
    import re
    m = re.search(r'"([0-9._]+)"', out)
    ver = m.group(1) if m else "21.0.0"
    jf = XMCL_CFG / "java.json"
    data = json.loads(jf.read_text("utf-8")) if jf.exists() else {"all": []}
    if not any(item.get("path") == java_path for item in data.get("all", [])):
        data.setdefault("all", []).append({
            "path": java_path,
            "version": ver,
            "majorVersion": 21,
        })
        jf.write_text(json.dumps(data, indent=2), "utf-8")
        print(f"[XMCL] Registered Java {ver} in java.json")
    else:
        print(f"[XMCL] Java {ver} already in java.json")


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
            name_ok = os_req.get("name", "linux") == "linux"
            arch_ok = os_req.get("arch", "x86_64") in ("x86_64", "x64")
            if name_ok and arch_ok:
                allowed = action
    return allowed


def maven_to_path(name: str) -> str:
    parts = name.split(":")
    group, artifact, version = parts[0], parts[1], parts[2]
    classifier = f"-{parts[3]}" if len(parts) > 3 else ""
    return f"{group.replace('.', '/')}/{artifact}/{version}/{artifact}-{version}{classifier}.jar"


def install_mc_and_fabric():
    v1211_dir = MC_ROOT / "versions" / "1.21.1"
    v1211_json_path = v1211_dir / "1.21.1.json"
    download(
        "https://piston-meta.mojang.com/v1/packages/467f556e32880aa59b8eb2d209e83d96202cf94a/1.21.1.json",
        v1211_json_path,
        "467f556e32880aa59b8eb2d209e83d96202cf94a",
    )
    v1211 = json.loads(v1211_json_path.read_text("utf-8"))

    # Download client jar
    client_dl = v1211["downloads"]["client"]
    print("[MC 1.21.1] Downloading client jar...")
    st = download(client_dl["url"], v1211_dir / "1.21.1.jar", client_dl["sha1"])
    print("[MC 1.21.1] Client jar:", st)

    # Setup Fabric 0.20.1 version JSON (matching XMCL naming convention!)
    fab_id = "1.21.1-fabric0.20.1"
    fab_dir = MC_ROOT / "versions" / fab_id
    fab_dir.mkdir(parents=True, exist_ok=True)
    fab_profile = json.loads((SCRATCH / "fabric_1211_profile.json").read_text("utf-8"))
    fab_profile["id"] = fab_id
    (fab_dir / f"{fab_id}.json").write_text(json.dumps(fab_profile, indent=2), "utf-8")

    # Collect all libraries to download
    tasks = []
    lib_root = MC_ROOT / "libraries"
    for lib in v1211.get("libraries", []):
        if not rule_matches_linux(lib.get("rules")):
            continue
        art = (lib.get("downloads") or {}).get("artifact")
        if art:
            tasks.append((art["url"], lib_root / art["path"], art.get("sha1")))
    for lib in fab_profile.get("libraries", []):
        rel = maven_to_path(lib["name"])
        base = lib.get("url", "https://maven.fabricmc.net/").rstrip("/")
        tasks.append((f"{base}/{rel}", lib_root / rel, lib.get("sha1")))

    print(f"[Libraries] Checking/downloading {len(tasks)} libraries...")
    dl_cnt = cached_cnt = 0
    with concurrent.futures.ThreadPoolExecutor(max_workers=12) as ex:
        futs = [ex.submit(download, u, p, s) for u, p, s in tasks]
        for fut in concurrent.futures.as_completed(futs):
            res = fut.result()
            if res == "downloaded":
                dl_cnt += 1
            else:
                cached_cnt += 1
    print(f"[Libraries] Done: {dl_cnt} downloaded, {cached_cnt} cached.")

    # Download 1.21.1 asset index + missing asset objects
    ai = v1211["assetIndex"]
    idx_path = MC_ROOT / "assets" / "indexes" / f"{ai['id']}.json"
    download(ai["url"], idx_path, ai["sha1"])
    idx_data = json.loads(idx_path.read_text("utf-8"))
    objs = idx_data.get("objects", {})
    obj_root = MC_ROOT / "assets" / "objects"
    missing_assets = []
    seen = set()
    for _, info in objs.items():
        h = info["hash"]
        if h in seen:
            continue
        seen.add(h)
        p = obj_root / h[:2] / h
        if not p.exists() or p.stat().st_size != info["size"]:
            missing_assets.append((f"https://resources.download.minecraft.net/{h[:2]}/{h}", p, h))
    print(f"[Assets] Total unique objects: {len(seen)}, missing: {len(missing_assets)}")
    if missing_assets:
        with concurrent.futures.ThreadPoolExecutor(max_workers=24) as ex:
            futs = [ex.submit(download, u, p, h, 2) for u, p, h in missing_assets]
            done = failed = 0
            for fut in concurrent.futures.as_completed(futs):
                try:
                    fut.result()
                except Exception:
                    failed += 1
                done += 1
                if done % 100 == 0 or done == len(missing_assets):
                    print(f"  assets {done}/{len(missing_assets)} (failed={failed})")


def install_mods_and_instance(java_path: str):
    WORKSPACE_MODS.mkdir(parents=True, exist_ok=True)
    mods_dir = INST_DIR / "mods"
    for d in ["mods", "saves", "resourcepacks", "shaderpacks", "config", "downloads"]:
        (INST_DIR / d).mkdir(parents=True, exist_ok=True)

    # Create libraries/versions symlinks matching XMCL instance layout
    for sym_name in ["libraries", "versions"]:
        link = INST_DIR / sym_name
        target = MC_ROOT / sym_name
        if not link.exists() and not link.is_symlink():
            link.symlink_to(target)

    print(f"[Mods] Downloading {len(MODS)} mods...")
    with concurrent.futures.ThreadPoolExecutor(max_workers=6) as ex:
        futs = {}
        for fn, url in MODS:
            ws_jar = WORKSPACE_MODS / fn
            futs[ex.submit(download, url, ws_jar)] = (fn, ws_jar)
        for fut in concurrent.futures.as_completed(futs):
            fn, ws_jar = futs[fut]
            st = fut.result()
            shutil.copy2(ws_jar, mods_dir / fn)
            print(f"  {fn}: {st} ({ws_jar.stat().st_size // 1024} KB)")

    now_ms = int(time.time() * 1000)
    inst_json = {
        "name": "哈工大(威海) · 方块小镇 (1.21.1 Fabric)",
        "author": "Miraculy",
        "description": "哈尔滨工业大学（威海）1:1 校园世界 + Yuushya 方块小镇 2.3.0 (Fabric 1.21.1)",
        "version": "1.21.1-fabric0.20.1",
        "edition": "java",
        "runtime": {
            "minecraft": "1.21.1",
            "forge": "",
            "neoForged": "",
            "fabricLoader": "0.20.1",
            "quiltLoader": "",
            "optifine": "",
            "labyMod": ""
        },
        "java": java_path,
        "minMemory": 2048,
        "maxMemory": 4096,
        "url": "",
        "icon": "",
        "fileApi": "",
        "server": None,
        "lastAccessDate": now_ms,
        "lastPlayedDate": 0,
        "playtime": 0,
        "creationDate": now_ms,
        "path": str(INST_DIR),
    }
    (INST_DIR / "instance.json").write_text(json.dumps(inst_json, ensure_ascii=False, indent=2), "utf-8")

    # Register in XMCL instances.json
    insts_file = XMCL_CFG / "instances.json"
    insts = json.loads(insts_file.read_text("utf-8"))
    if INST_ID not in insts.get("instances", []):
        insts.setdefault("instances", []).append(INST_ID)
    if INST_ID not in insts.get("groups", []):
        insts.setdefault("groups", []).append(INST_ID)
    insts["selectedInstance"] = INST_ID
    insts_file.write_text(json.dumps(insts, ensure_ascii=False, indent=2), "utf-8")
    print("[XMCL] Registered instance:", INST_ID)


if __name__ == "__main__":
    java_path = install_jre21()
    register_java_xmcl(java_path)
    install_mods_and_instance(java_path)
    install_mc_and_fabric()
    print("=== XMCL 1.21.1 FABRIC MODPACK INSTALL COMPLETE ===")
