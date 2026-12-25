#!/usr/bin/env node
/**
 * Unpack HITWH-MilkFrog-v2.1.0.html lite+both GLB, run the exact built-in
 * satellite/hillside/survey calibration functions (alignHillside, alignSurvey,
 * registerInstitute, registerNorthStand), and export:
 *   - scratch/textures_raw/<idx>.(jpg|png)
 *   - scratch/materials.json
 *   - scratch/campus_instances.json (trees, shrubs, lamps, ACs, bikes, cones, roads, places)
 *   - scratch/campus_geometry.bin   (world-space calibrated triangles inside campus bounds)
 */
import fs from 'node:fs';
import path from 'node:path';
import zlib from 'node:zlib';
import vm from 'node:vm';

const SCRATCH = '/home/miraculy/.gemini/antigravity/brain/2a816640-bb15-46ef-a7e4-89cf6968b6fc/scratch';
const HTML_PATH = '/home/miraculy/下载/HITWH-MilkFrog-v2.1.0.html';
const GAME_HTML_PATH = path.join(SCRATCH, 'game_extracted.html');

// World bounds in GLB metric space (matches MC X, Z directly!)
const X_MIN = -1400, X_MAX = 460;
const Z_MIN = -1140, Z_MAX = 820;

console.log('[1/5] Parsing HTML shard manifest & unpacking lite+both GLB...');
const htmlBuf = fs.readFileSync(HTML_PATH);
const tailStr = htmlBuf.subarray(htmlBuf.length - 200000).toString('utf8');
const filesMatch = tailStr.match(/const files=(\[[\s\S]*?\]);/);
if (!filesMatch) throw new Error('Could not find files manifest in HTML');
const files = JSON.parse(filesMatch[1]);

const liteList = [];
let totalWorldSize = 0;
const neededUrls = new Set();
for (const [kind, url, z, n, stride] of files) {
  if (kind === 'both' || kind === 'lite') {
    liteList.push({ kind, url, z, n, stride, start: totalWorldSize });
    totalWorldSize += n;
    neededUrls.add(url);
  }
}
console.log(`  lite+both shards: ${liteList.length}, uncompressed GLB size: ${(totalWorldSize / 1048576).toFixed(1)} MiB`);

// Extract needed base64 shards by scanning for data-f="..."
const shardRaw = new Map();
const marker = Buffer.from('data-f="');
let pos = 0;
while (true) {
  const idx = htmlBuf.indexOf(marker, pos);
  if (idx < 0) break;
  const nameStart = idx + marker.length;
  const nameEnd = htmlBuf.indexOf(0x22, nameStart); // '"'
  const name = htmlBuf.subarray(nameStart, nameEnd).toString('utf8');
  const tagEnd = htmlBuf.indexOf(0x3e, nameEnd); // '>'
  const closeIdx = htmlBuf.indexOf(Buffer.from('</script>'), tagEnd + 1);
  if (neededUrls.has(name)) {
    shardRaw.set(name, htmlBuf.subarray(tagEnd + 1, closeIdx).toString('ascii').trim());
  }
  pos = closeIdx + 9;
}
console.log(`  Extracted ${shardRaw.size}/${neededUrls.size} shards`);

const glbBuf = Buffer.allocUnsafe(totalWorldSize);
for (const item of liteList) {
  const b64 = shardRaw.get(item.url);
  if (!b64) throw new Error('Missing shard: ' + item.url);
  const gz = Buffer.from(b64, 'base64');
  const raw = zlib.gunzipSync(gz);
  if (raw.length !== item.n) throw new Error(`Size mismatch for ${item.url}: ${raw.length} != ${item.n}`);
  if (item.stride) {
    const dest = glbBuf.subarray(item.start, item.start + item.n);
    const n = item.n, stride = item.stride;
    let j = 0;
    for (let lane = 0; lane < stride; lane++) {
      for (let k = lane; k < n; k += stride) dest[k] = raw[j++];
    }
  } else {
    raw.copy(glbBuf, item.start);
  }
}
shardRaw.clear();

const jsonLen = glbBuf.readUInt32LE(12);
const binOff = 28 + jsonLen;
const doc = JSON.parse(glbBuf.subarray(20, 20 + jsonLen).toString('utf8'));
console.log(`  GLB parsed: ${doc.nodes.length} nodes, ${doc.meshes.length} meshes, ${doc.materials.length} materials, ${doc.images.length} images`);

console.log('[2/5] Running exact built-in campus calibration (alignHillside, alignSurvey, registerInstitute, registerNorthStand)...');
const gameHtml = fs.readFileSync(GAME_HTML_PATH, 'utf8');
const scriptMatches = [...gameHtml.matchAll(/<script[^>]*>([\s\S]*?)<\/script>/g)];
const threeCode = scriptMatches[1][1];
const gameCode = scriptMatches[2][1];

// Extract DATA JSON string
const idxDataStart = gameCode.indexOf('const DATA={');
const idxDataEnd = gameCode.indexOf('\n', idxDataStart);
// Find balanced brace end for DATA
let depth = 0, inStr = false, esc = false, dataEnd = -1;
for (let i = idxDataStart + 'const DATA='.length; i < gameCode.length; i++) {
  const ch = gameCode.charCodeAt(i);
  if (inStr) {
    if (esc) { esc = false; }
    else if (ch === 92) { esc = true; }
    else if (ch === 34) { inStr = false; }
  } else {
    if (ch === 34) { inStr = true; }
    else if (ch === 123) { depth++; }
    else if (ch === 125) { depth--; if (depth === 0) { dataEnd = i + 1; break; } }
  }
}
const dataSrc = 'globalThis.DATA=' + gameCode.slice(idxDataStart + 'const DATA='.length, dataEnd) + ';';

// Extract calibration section from registerInstitute through end of makeInteriors
const idxCalibStart = gameCode.indexOf('function registerInstitute');
const idxCalibEnd = gameCode.indexOf('function makeWayfinder');
const calibSrc = gameCode.slice(idxCalibStart, idxCalibEnd);

const sandbox = {
  console, Math, Array, Object, Map, Set, Number, String, Boolean, JSON, RegExp, Error,
  Int8Array, Uint8Array, Int16Array, Uint16Array, Int32Array, Uint32Array, Float32Array, Float64Array, DataView, ArrayBuffer,
  atob: (s) => Buffer.from(s, 'base64').toString('binary'),
  btoa: (s) => Buffer.from(s, 'binary').toString('base64'),
  window: {},
  self: {},
  performance: { now: () => Date.now() },
};
sandbox.globalThis = sandbox;
const ctx = vm.createContext(sandbox);
vm.runInContext(threeCode, ctx);
vm.runInContext(dataSrc, ctx);
vm.runInContext(calibSrc, ctx);

const THREE = ctx.THREE;
const DATA = ctx.DATA;
const ab = glbBuf.buffer.slice(glbBuf.byteOffset, glbBuf.byteOffset + glbBuf.byteLength);
// Wait - avoid copying 350MB! Use glbBuf.buffer directly with byteOffset!
const baseOffset = glbBuf.byteOffset + binOff;
const rawBuffer = glbBuf.buffer;

function getAttr(accIdx) {
  const a = doc.accessors[accIdx];
  const b = doc.bufferViews[a.bufferView];
  const size = { VEC4: 4, VEC3: 3, VEC2: 2, SCALAR: 1 }[a.type];
  const Enc = { 5123: Uint16Array, 5125: Uint32Array, 5126: Float32Array, 5121: Uint8Array }[a.componentType];
  const off = baseOffset + (b.byteOffset || 0) + (a.byteOffset || 0);
  return new THREE.BufferAttribute(new Enc(rawBuffer, off, a.count * size), size, !!a.normalized);
}

const groups = doc.meshes.map(() => []);
for (const n of doc.nodes) {
  if (n.mesh !== undefined) groups[n.mesh].push(n);
}
const angleViews = {
  '十四公寓与坡地': [[78, 462, 120.76], [161, 565, 39.76], 60.32, [180.23615, 504.78372, .12647, .12305]]
};

ctx.alignHillside(THREE, DATA, doc, groups, getAttr, angleViews);
console.log('  alignHillside OK');
ctx.alignSurvey(DATA, doc, groups, getAttr);
console.log('  alignSurvey OK (including populateCampusStreetInstances)');
const nav = ctx.makeInteriors(DATA.sites);
ctx.registerInstitute(doc, groups, nav);
console.log('  registerInstitute OK');
ctx.registerNorthStand(doc, groups, DATA, getAttr);
console.log('  registerNorthStand OK');

// Count total nodes after calibration
let totalInst = 0;
for (const g of groups) totalInst += g.length;
console.log(`  Total calibrated mesh instances: ${totalInst}`);

console.log('[3/5] Extracting raw textures & materials metadata...');
const texDir = path.join(SCRATCH, 'textures_raw');
fs.mkdirSync(texDir, { recursive: true });
const matMeta = doc.materials.map((m, idx) => {
  const pbr = m.pbrMetallicRoughness || {};
  const texIdx = pbr.baseColorTexture ? pbr.baseColorTexture.index : -1;
  const imgIdx = texIdx >= 0 ? doc.textures[texIdx].source : -1;
  return {
    id: idx,
    name: m.name || '',
    alphaMode: m.alphaMode || 'OPAQUE',
    alphaCutoff: m.alphaCutoff ?? 0.5,
    baseColorFactor: pbr.baseColorFactor || [1, 1, 1, 1],
    emissiveFactor: m.emissiveFactor || [0, 0, 0],
    imgIndex: imgIdx,
  };
});
const imgMeta = [];
for (let i = 0; i < doc.images.length; i++) {
  const im = doc.images[i];
  const bv = doc.bufferViews[im.bufferView];
  const ext = im.mimeType === 'image/png' ? 'png' : im.mimeType === 'image/webp' ? 'webp' : 'jpg';
  const fname = `${String(i).padStart(3, '0')}.${ext}`;
  const slice = Buffer.from(rawBuffer, baseOffset + (bv.byteOffset || 0), bv.byteLength);
  fs.writeFileSync(path.join(texDir, fname), slice);
  imgMeta.push({ id: i, name: im.name || '', file: fname, mimeType: im.mimeType });
}
fs.writeFileSync(path.join(SCRATCH, 'materials.json'), JSON.stringify({ materials: matMeta, images: imgMeta }, null, 1));
console.log(`  Wrote ${imgMeta.length} raw textures & materials.json`);

console.log('[4/5] Classifying instances & exporting campus_instances.json...');
const instances = {
  trees: [],
  shrubs: [],
  lamps: [],
  ac_units: [],
  bikes: [],
  cones: [],
  benches: [],
  stands: DATA.stands || [],
  roads: DATA.roads || [],
  water: DATA.water || [],
  bridges: DATA.bridges || [],
  dusk_lamps: (DATA.dusk && DATA.dusk.lamps) || [],
  places: DATA.places || {},
  sites: (DATA.sites || []).map(s => ({ id: s.id, name: s.name, title: s.title, origin: s.origin, angle: s.angle })),
};

function quatToYaw(q) {
  if (!q) return 0;
  const [x, y, z, w] = q;
  return Math.atan2(2 * (w * y + x * z), 1 - 2 * (y * y + z * z));
}

function inBounds(x, z, pad = 16) {
  return x >= X_MIN - pad && x <= X_MAX + pad && z >= Z_MIN - pad && z <= Z_MAX + pad;
}

// Classify each mesh by name & extras into either INSTANCED_PROP (skip triangle export) or GEOM_LAYER
// Layer IDs:
//   0: TERRAIN
//   1: COAST_SAND (intertidal / beach sand)
//   2: LAKE (campus lakes: 日湖, 月湖, 天鹅湖, 庭园池)
//   3: OUTER_CITY (街区, 西侧街区, 校外 buildings outside campus)
//   4: ROAD_PLAZA (路网, 哈工大路, 中轴, 阳光广场, 步道, 园路, 北环海路, 北门外, 海滨, 停车区, 理工前庭, 体育场, 篮球场, 网球场, 赛车场)
//   5: INTERIOR (室内, 陈设)
//   6: BUILDING_EXT (01 主楼, 02 南校门, 03 校训石, 05 图书馆, 实景, 校区, 校门, 高区, 宿舍坡地, 安学楼, 探学楼, 十四公寓, 园桥, 海堤, 堤岸, 花钟, 望海园, 看台, etc.)
//   7: LANDMARK_TRIM (门额, 匾额, 校训石阴刻, 学子松)
const SKIP_MESH = -1;

const meshLayer = new Int8Array(doc.meshes.length).fill(SKIP_MESH);

for (let mi = 0; mi < doc.meshes.length; mi++) {
  const m = doc.meshes[mi];
  const nm = m.name || '';
  const ex = m.extras || {};
  const grp = groups[mi];
  if (!grp.length) continue;

  // Skip temporary 40th anniversary event overlays
  if (ex.event || nm.startsWith('四秩')) {
    meshLayer[mi] = SKIP_MESH;
    continue;
  }

  // Skip infinite sea plane & low-poly flat lotus pads (we place real MC water & lily_pads!)
  if (nm === '海岸 · 黄海' || nm === '海岸 · 潮汐与浪线' || nm.startsWith('荷叶')) {
    meshLayer[mi] = SKIP_MESH;
    continue;
  }

  // Extract procedural vegetation instances
  if (nm.startsWith('林地') || nm.startsWith('近景树') || nm.includes('树池里的小乔木')) {
    let kind = 'broadleaf';
    if (nm.includes('松')) kind = 'pine';
    else if (nm.includes('悬铃木')) kind = 'plane';
    else if (nm.includes('乔木')) kind = 'small_tree';
    for (const n of grp) {
      const [x, y, z] = n.translation || [0, 0, 0];
      if (!inBounds(x, z, 20)) continue;
      const sc = n.scale ? (n.scale[0] + n.scale[1] + n.scale[2]) / 3 : 1;
      instances.trees.push({ x: +x.toFixed(2), y: +y.toFixed(2), z: +z.toFixed(2), s: +sc.toFixed(2), k: kind });
    }
    meshLayer[mi] = SKIP_MESH;
    continue;
  }

  if (nm.startsWith('灌木') || nm.startsWith('园艺')) {
    const kind = nm.startsWith('园艺') ? 'trimmed_hedge' : 'bush';
    for (const n of grp) {
      const [x, y, z] = n.translation || [0, 0, 0];
      if (!inBounds(x, z, 10)) continue;
      const sc = n.scale ? n.scale[0] : 1;
      instances.shrubs.push({ x: +x.toFixed(2), y: +y.toFixed(2), z: +z.toFixed(2), s: +sc.toFixed(2), k: kind });
    }
    meshLayer[mi] = SKIP_MESH;
    continue;
  }

  if (nm.startsWith('园灯') || nm.includes('蓝白路灯') || nm.includes('双节 LED 灯头')) {
    const kind = nm.startsWith('园灯') ? 'park_lamp' : 'road_lamp';
    for (const n of grp) {
      const [x, y, z] = n.translation || [0, 0, 0];
      if (!inBounds(x, z, 10)) continue;
      instances.lamps.push({ x: +x.toFixed(2), y: +y.toFixed(2), z: +z.toFixed(2), yaw: +quatToYaw(n.rotation).toFixed(2), k: kind });
    }
    meshLayer[mi] = SKIP_MESH;
    continue;
  }

  if (nm.startsWith('空调外机')) {
    for (const n of grp) {
      const [x, y, z] = n.translation || [0, 0, 0];
      if (!inBounds(x, z, 10)) continue;
      instances.ac_units.push({ x: +x.toFixed(2), y: +y.toFixed(2), z: +z.toFixed(2), yaw: +quatToYaw(n.rotation).toFixed(2) });
    }
    meshLayer[mi] = SKIP_MESH;
    continue;
  }

  if (nm.startsWith('车架与车轮') || nm.includes('电单车') || nm.includes('自行车')) {
    const hexMatch = nm.match(/\b([0-9a-f]{6})\b/i);
    const col = hexMatch ? hexMatch[1] : '3366aa';
    for (const n of grp) {
      const [x, y, z] = n.translation || [0, 0, 0];
      if (!inBounds(x, z, 10)) continue;
      instances.bikes.push({ x: +x.toFixed(2), y: +y.toFixed(2), z: +z.toFixed(2), yaw: +quatToYaw(n.rotation).toFixed(2), c: col });
    }
    meshLayer[mi] = SKIP_MESH;
    continue;
  }

  if (nm.includes('红白锥桶')) {
    for (const n of grp) {
      const [x, y, z] = n.translation || [0, 0, 0];
      if (!inBounds(x, z, 10)) continue;
      instances.cones.push({ x: +x.toFixed(2), y: +y.toFixed(2), z: +z.toFixed(2) });
    }
    meshLayer[mi] = SKIP_MESH;
    continue;
  }

  // Classify geometry layers
  if (nm.startsWith('地形')) {
    meshLayer[mi] = 0;
  } else if (nm.startsWith('海岸 · 潮间带') || nm.startsWith('沙滩')) {
    meshLayer[mi] = 1;
  } else if (nm.startsWith('湖面') || nm.startsWith('天鹅湖')) {
    meshLayer[mi] = 2;
  } else if (
    nm.startsWith('路网') || nm.startsWith('中轴') || nm.startsWith('04 阳光广场') ||
    nm.startsWith('步道') || nm.startsWith('园路') || nm.startsWith('北环海路') ||
    nm.startsWith('北门外') || nm.startsWith('停车区') || nm.startsWith('理工前庭') ||
    nm.startsWith('校外 / 哈工大路') || nm.startsWith('花田') ||
    nm === '实景 / 体育场' || nm.startsWith('体育场 · 田径场') || nm === '街区 / 路东运动场' ||
    nm.startsWith('篮球场') || nm.startsWith('网球场') ||
    nm.startsWith('赛车场') || nm === '实景 / 赛车场' ||
    nm.startsWith('海滨 / 金海滩') || nm.startsWith('海滨 / 木栈道')
  ) {
    meshLayer[mi] = 4;
  } else if (nm.startsWith('街区') || nm.startsWith('西侧街区')) {
    meshLayer[mi] = 3;
  } else if (nm.startsWith('室内') || nm.startsWith('陈设')) {
    meshLayer[mi] = 5;
  } else if (nm.includes('门额') || nm.includes('匾额') || nm.includes('阴刻') || nm.includes('学子松')) {
    meshLayer[mi] = 7;
  } else {
    meshLayer[mi] = 6;
  }
}

fs.writeFileSync(path.join(SCRATCH, 'campus_instances.json'), JSON.stringify(instances));
console.log(`  Instances: trees=${instances.trees.length}, shrubs=${instances.shrubs.length}, lamps=${instances.lamps.length} (+${instances.dusk_lamps.length} dusk), ACs=${instances.ac_units.length}, bikes=${instances.bikes.length}, cones=${instances.cones.length}`);

console.log('[5/5] Writing calibrated geometry binary campus_geometry.bin...');
// First compute bounding box check helper using THREE.Matrix4
const mat4 = new THREE.Matrix4();
const posV = new THREE.Vector3();
const quatV = new THREE.Quaternion();
const scaleV = new THREE.Vector3();

// Stream write batches to campus_geometry.bin
// Format:
//   Header (8 bytes): uint32 magic 0x48495457, uint32 batch_count (patched at end)
//   Each batch:
//     uint8 layer_id
//     uint8 flags (bit 0: is_main_building, bit 1: is_portal, bit 2: is_south_gate, bit 3: has_uv)
//     uint16 mat_id
//     uint32 num_verts
//     uint32 num_tris
//     verts[num_verts]: float32 x, y, z, u, v; uint8 r, g, b, a  (24 bytes each)
//     tris[num_tris]:   uint32 i0, i1, i2                       (12 bytes each)

const outPath = path.join(SCRATCH, 'campus_geometry.bin');
const fd = fs.openSync(outPath, 'w');
const hdr = Buffer.alloc(8);
hdr.writeUInt32LE(0x48495457, 0);
hdr.writeUInt32LE(0, 4);
fs.writeSync(fd, hdr);

let batchCount = 0;
let totalVerts = 0;
let totalTris = 0;
const layerTris = new Int32Array(8);

function readAccessorArray(accIdx) {
  const a = doc.accessors[accIdx];
  const b = doc.bufferViews[a.bufferView];
  const size = { VEC4: 4, VEC3: 3, VEC2: 2, SCALAR: 1 }[a.type];
  const Enc = { 5123: Uint16Array, 5125: Uint32Array, 5126: Float32Array, 5121: Uint8Array }[a.componentType];
  const off = baseOffset + (b.byteOffset || 0) + (a.byteOffset || 0);
  return { arr: new Enc(rawBuffer, off, a.count * size), count: a.count, size, normalized: !!a.normalized, componentType: a.componentType };
}

for (let mi = 0; mi < doc.meshes.length; mi++) {
  const layer = meshLayer[mi];
  if (layer < 0) continue;
  const m = doc.meshes[mi];
  const nm = m.name || '';
  const ex = m.extras || {};
  const grp = groups[mi];

  // Skip small interior clutter furniture (chairs/fans) to keep interiors crisp and walkable!
  if (nm.startsWith('陈设') && (nm.includes('壁扇') || nm.includes('折叠座椅') || nm.includes('软座') || nm.includes('连排座') || nm.includes('桌椅'))) {
    // Keep major structural furniture (desks/doors/tables/shelves) or thin out? Actually doors & desks look cool; skip tiny fans!
    if (nm.includes('壁扇')) continue;
  }

  let flags = 0;
  if (nm.startsWith('01 主楼')) flags |= 1;
  if (ex.portal || nm.includes('入门左扇') || nm.includes('入门右扇') ||
      nm.startsWith('02 南校门 · 主门') || nm.startsWith('02 南校门 · 西侧门') || nm.startsWith('02 南校门 · 东侧门')) flags |= 2;
  if (nm.startsWith('02 南校门')) flags |= 4;
  if (nm.startsWith('01 主楼 · 拱窗') || nm.startsWith('01 主楼 · 正门') ||
      nm.startsWith('01 主楼 · 上层柱廊') || nm.startsWith('01 主楼 · 阶梯塔冠')) flags |= 16;

  // Pre-read primitive data for this mesh
  const prims = [];
  for (const p of m.primitives) {
    const matId = p.material ?? 0;
    const matName = matMeta[matId]?.name || '';
    if (matName === 'shadow') continue; // Skip baked shadow decals!
    const posA = readAccessorArray(p.attributes.POSITION);
    const uvA = p.attributes.TEXCOORD_0 !== undefined ? readAccessorArray(p.attributes.TEXCOORD_0) : null;
    const colA = p.attributes.COLOR_0 !== undefined ? readAccessorArray(p.attributes.COLOR_0) : null;
    const idxA = p.indices !== undefined ? readAccessorArray(p.indices) : null;
    const pa = doc.accessors[p.attributes.POSITION];
    prims.push({ matId, posA, uvA, colA, idxA, min: pa.min, max: pa.max });
  }
  if (!prims.length) continue;

  for (const node of grp) {
    const t = node.translation || [0, 0, 0];
    const r = node.rotation || [0, 0, 0, 1];
    const s = node.scale || [1, 1, 1];
    posV.set(t[0], t[1], t[2]);
    quatV.set(r[0], r[1], r[2], r[3]);
    scaleV.set(s[0], s[1], s[2]);
    mat4.compose(posV, quatV, scaleV);
    const e = mat4.elements;

    for (const pr of prims) {
      // Quick conservative AABB test against world bounds
      if (pr.min && pr.max) {
        let wminX = 1e9, wmaxX = -1e9, wminZ = 1e9, wmaxZ = -1e9;
        for (let ix = 0; ix < 2; ix++) {
          const lx = ix ? pr.max[0] : pr.min[0];
          for (let iy = 0; iy < 2; iy++) {
            const ly = iy ? pr.max[1] : pr.min[1];
            for (let iz = 0; iz < 2; iz++) {
              const lz = iz ? pr.max[2] : pr.min[2];
              const wx = e[0]*lx + e[4]*ly + e[8]*lz + e[12];
              const wz = e[2]*lx + e[6]*ly + e[10]*lz + e[14];
              if (wx < wminX) wminX = wx; if (wx > wmaxX) wmaxX = wx;
              if (wz < wminZ) wminZ = wz; if (wz > wmaxZ) wmaxZ = wz;
            }
          }
        }
        if (wmaxX < X_MIN || wminX > X_MAX || wmaxZ < Z_MIN || wminZ > Z_MAX) continue;
      }

      const vCount = pr.posA.count;
      const tCount = pr.idxA ? Math.floor(pr.idxA.count / 3) : Math.floor(vCount / 3);
      if (tCount <= 0) continue;

      // Filter triangles to those overlapping [X_MIN..X_MAX, Z_MIN..Z_MAX] for giant meshes (terrain/roads!)
      const pArr = pr.posA.arr;
      const uArr = pr.uvA ? pr.uvA.arr : null;
      const cArr = pr.colA ? pr.colA.arr : null;
      const cSize = pr.colA ? pr.colA.size : 0;
      const cIsFloat = pr.colA ? pr.colA.componentType === 5126 : false;
      const cIsU16 = pr.colA ? pr.colA.componentType === 5123 : false;
      const iArr = pr.idxA ? pr.idxA.arr : null;

      // Transform all vertices once
      const wxArr = new Float32Array(vCount);
      const wyArr = new Float32Array(vCount);
      const wzArr = new Float32Array(vCount);
      for (let v = 0; v < vCount; v++) {
        const lx = pArr[v*3], ly = pArr[v*3+1], lz = pArr[v*3+2];
        wxArr[v] = e[0]*lx + e[4]*ly + e[8]*lz + e[12];
        wyArr[v] = e[1]*lx + e[5]*ly + e[9]*lz + e[13];
        wzArr[v] = e[2]*lx + e[6]*ly + e[10]*lz + e[14];
      }

      // Keep only triangles overlapping world bounds
      const keptIdx = [];
      for (let ti = 0; ti < tCount; ti++) {
        const i0 = iArr ? iArr[ti*3] : ti*3;
        const i1 = iArr ? iArr[ti*3+1] : ti*3+1;
        const i2 = iArr ? iArr[ti*3+2] : ti*3+2;
        const maxX = Math.max(wxArr[i0], wxArr[i1], wxArr[i2]);
        const minX = Math.min(wxArr[i0], wxArr[i1], wxArr[i2]);
        const maxZ = Math.max(wzArr[i0], wzArr[i1], wzArr[i2]);
        const minZ = Math.min(wzArr[i0], wzArr[i1], wzArr[i2]);
        if (maxX < X_MIN || minX > X_MAX || maxZ < Z_MIN || minZ > Z_MAX) continue;
        keptIdx.push(i0, i1, i2);
      }
      if (!keptIdx.length) continue;

      // Remap referenced vertices if filtered significantly
      let outVCount = vCount;
      let vMap = null;
      let outIndices = keptIdx;
      const keptTris = keptIdx.length / 3;
      if (keptTris < tCount * 0.6) {
        const remap = new Int32Array(vCount).fill(-1);
        vMap = [];
        outIndices = new Array(keptIdx.length);
        for (let k = 0; k < keptIdx.length; k++) {
          const ov = keptIdx[k];
          let nv = remap[ov];
          if (nv < 0) {
            nv = vMap.length;
            remap[ov] = nv;
            vMap.push(ov);
          }
          outIndices[k] = nv;
        }
        outVCount = vMap.length;
      }

      const bFlags = flags | (uArr ? 8 : 0);
      const batchBuf = Buffer.allocUnsafe(12 + outVCount * 24 + keptTris * 12);
      batchBuf.writeUInt8(layer, 0);
      batchBuf.writeUInt8(bFlags, 1);
      batchBuf.writeUInt16LE(pr.matId, 2);
      batchBuf.writeUInt32LE(outVCount, 4);
      batchBuf.writeUInt32LE(keptTris, 8);

      let off = 12;
      for (let vi = 0; vi < outVCount; vi++) {
        const sv = vMap ? vMap[vi] : vi;
        batchBuf.writeFloatLE(wxArr[sv], off);
        batchBuf.writeFloatLE(wyArr[sv], off + 4);
        batchBuf.writeFloatLE(wzArr[sv], off + 8);
        if (uArr) {
          batchBuf.writeFloatLE(uArr[sv*2], off + 12);
          batchBuf.writeFloatLE(uArr[sv*2+1], off + 16);
        } else {
          batchBuf.writeFloatLE(0, off + 12);
          batchBuf.writeFloatLE(0, off + 16);
        }
        let cr = 255, cg = 255, cb = 255, ca = 255;
        if (cArr) {
          const base = sv * cSize;
          if (cIsFloat) {
            // GLTF COLOR_0 is linear RGB! Convert to sRGB uint8!
            const lin2srgb = (v) => v <= 0.0031308 ? Math.round(Math.max(0, v) * 12.92 * 255) : Math.round(Math.min(1, 1.055 * Math.pow(Math.max(0, v), 1 / 2.4) - 0.055) * 255);
            cr = lin2srgb(cArr[base]);
            cg = lin2srgb(cArr[base + 1]);
            cb = lin2srgb(cArr[base + 2]);
            ca = cSize >= 4 ? Math.round(Math.max(0, Math.min(1, cArr[base + 3])) * 255) : 255;
          } else if (cIsU16) {
            const lin2srgb = (v) => {
              const f = v / 65535;
              return f <= 0.0031308 ? Math.round(f * 12.92 * 255) : Math.round(Math.min(1, 1.055 * Math.pow(f, 1 / 2.4) - 0.055) * 255);
            };
            cr = lin2srgb(cArr[base]);
            cg = lin2srgb(cArr[base + 1]);
            cb = lin2srgb(cArr[base + 2]);
            ca = cSize >= 4 ? (cArr[base + 3] >> 8) : 255;
          } else {
            // U8 normalized linear -> sRGB
            const lin2srgb = (v) => {
              const f = v / 255;
              return f <= 0.0031308 ? Math.round(f * 12.92 * 255) : Math.round(Math.min(1, 1.055 * Math.pow(f, 1 / 2.4) - 0.055) * 255);
            };
            cr = lin2srgb(cArr[base]);
            cg = lin2srgb(cArr[base + 1]);
            cb = lin2srgb(cArr[base + 2]);
            ca = cSize >= 4 ? cArr[base + 3] : 255;
          }
        }
        batchBuf[off + 20] = cr;
        batchBuf[off + 21] = cg;
        batchBuf[off + 22] = cb;
        batchBuf[off + 23] = ca;
        off += 24;
      }

      for (let k = 0; k < keptIdx.length; k++) {
        batchBuf.writeUInt32LE(outIndices[k], off);
        off += 4;
      }
      fs.writeSync(fd, batchBuf);
      batchCount++;
      totalVerts += outVCount;
      totalTris += keptTris;
      layerTris[layer] += keptTris;
    }
  }
}

// Patch batchCount in header
const cntBuf = Buffer.alloc(4);
cntBuf.writeUInt32LE(batchCount, 0);
fs.writeSync(fd, cntBuf, 0, 4, 4);
fs.closeSync(fd);

const stat = fs.statSync(outPath);
console.log(`=== DONE ===`);
console.log(`  Batches: ${batchCount}, Verts: ${totalVerts}, Tris: ${totalTris}`);
console.log(`  Layer tris: TERRAIN=${layerTris[0]}, SAND=${layerTris[1]}, LAKE=${layerTris[2]}, OUTER=${layerTris[3]}, ROAD=${layerTris[4]}, INTERIOR=${layerTris[5]}, BLDG=${layerTris[6]}, TRIM=${layerTris[7]}`);
console.log(`  campus_geometry.bin size: ${(stat.size / 1048576).toFixed(1)} MiB`);
