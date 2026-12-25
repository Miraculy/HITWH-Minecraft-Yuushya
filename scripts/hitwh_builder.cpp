// hitwh_builder.cpp - High-Fidelity 1:1 HITWH Campus -> Minecraft 1.21.1 (Yuushya 2.3.0) World Builder
// Compile: g++ -O3 -std=c++17 -fopenmp hitwh_builder.cpp -lz -o hitwh_builder
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <ctime>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <map>
#include <omp.h>
#include <string>
#include <unordered_map>
#include <vector>
#include <zlib.h>

namespace fs = std::filesystem;

// World Bounds (1:1 metric scale matching GLB X, Z)
static constexpr int X_MIN = -1376;
static constexpr int X_MAX = 448;
static constexpr int Z_MIN = -1120;
static constexpr int Z_MAX = 800;
static constexpr int W = X_MAX - X_MIN; // 1824 (114 chunks)
static constexpr int D = Z_MAX - Z_MIN; // 1920 (120 chunks)
static constexpr int Y_OFFSET = 68;     // GLB Y=0 -> MC Y=68, Sea(-5.4m) -> MC Y=63
static constexpr int SEA_Y = 63;
static constexpr int Y_BASE = 40;       // Stored voxel Y start
static constexpr int Y_TOP = 320;       // Stored voxel Y end (exclusive, max MC Y=319)
static constexpr int H = Y_TOP - Y_BASE; // 280
static constexpr int DATA_VERSION = 3955; // Minecraft 1.21.1

// Priority Levels (0..15, stored in top 4 bits of uint16_t)
static constexpr uint8_t PRIO_AIR      = 0;
static constexpr uint8_t PRIO_SUBSOIL  = 1;
static constexpr uint8_t PRIO_WATER    = 2;
static constexpr uint8_t PRIO_TERRAIN  = 3;
static constexpr uint8_t PRIO_OUTER    = 4;
static constexpr uint8_t PRIO_ROAD     = 5;
static constexpr uint8_t PRIO_MARKING  = 6;
static constexpr uint8_t PRIO_VEG      = 7;
static constexpr uint8_t PRIO_INTERIOR = 8;
static constexpr uint8_t PRIO_BUILDING = 9;
static constexpr uint8_t PRIO_GLASS    = 10;
static constexpr uint8_t PRIO_TRIM     = 11;
static constexpr uint8_t PRIO_PROP     = 12;
static constexpr uint8_t PRIO_PORTAL   = 13;

struct PaletteEntry {
    std::string key;
    std::string name;
    std::vector<std::pair<std::string, std::string>> props;
    uint8_t r, g, b;
    uint8_t category; // 0=special,1=road,2=glass,3=arch,4=metal
    int8_t bonus;
};

struct Texture {
    uint32_t w = 0, h = 0;
    std::vector<uint8_t> rgba;
};

struct Material {
    uint8_t cls;       // 0=arch,1=glass,2=asphalt,3=lawn,4=sand,5=water,6=gold,7=emissive,8=wood,9=iron,10=marble,11=redtile,12=foliage,13=skip
    uint8_t alphaMode; // 0=OPAQUE,1=MASK,2=BLEND
    int16_t imgIdx;
    uint8_t r, g, b, a;
    uint8_t cutoff;
    uint8_t isEmissive;
};

struct SignSpec {
    int x, y, z;
    bool faceSouth; // true -> rotation=0, false -> rotation=8 (north)
    std::string lines[4];
};

static std::vector<PaletteEntry> g_palette;
static std::unordered_map<std::string, uint16_t> g_key2id;
static std::vector<Texture> g_textures;
static std::vector<Material> g_materials;

// Global voxel grid: [ (z * W + x) * H + (y - Y_BASE) ] = (prio << 12) | bid
static std::vector<uint16_t> g_vox;
static std::vector<float> g_terrain_h;
static std::vector<uint8_t> g_terrain_type; // 0=unset,1=grass,2=sand,3=lake
static std::vector<float> g_lake_h;
static std::vector<SignSpec> g_signs;

// Color lookup tables (32x32x32)
static uint16_t g_lut_arch[32 * 32 * 32];
static uint16_t g_lut_glass[32 * 32 * 32];
static uint16_t g_lut_marble[32 * 32 * 32];
static uint16_t g_lut_red[32 * 32 * 32];
static uint16_t g_lut_wood[32 * 32 * 32];

// Fast named IDs
static uint16_t ID_AIR, ID_BEDROCK, ID_DEEPSLATE, ID_STONE, ID_DIRT, ID_GRASS, ID_COARSE_DIRT;
static uint16_t ID_SAND, ID_SANDSTONE, ID_GRAVEL, ID_WATER, ID_MOSS, ID_CLAY, ID_ANDESITE;
static uint16_t ID_OAK_LOG, ID_SPRUCE_LOG, ID_BIRCH_LOG, ID_DARK_OAK_LOG;
static uint16_t ID_OAK_LEAVES, ID_SPRUCE_LEAVES, ID_BIRCH_LEAVES, ID_DARK_OAK_LEAVES;
static uint16_t ID_AZALEA_LEAVES, ID_FLOWER_AZALEA, ID_CHERRY_LEAVES;
static uint16_t ID_LILY_PAD, ID_SHORT_GRASS, ID_DANDELION, ID_POPPY, ID_CORNFLOWER, ID_DAISY, ID_TULIP;
static uint16_t ID_TREE_BASE, ID_ASPHALT, ID_GOLD, ID_IRON_BARS, ID_SEA_LANTERN, ID_FROGLIGHT, ID_LIGHT15;
static uint16_t ID_SPRUCE_SLAB, ID_STONE_SLAB, ID_OAK_FENCE, ID_SPRUCE_FENCE, ID_SIGN_SOUTH, ID_SIGN_NORTH;
static uint16_t ID_GLASS_GREEN, ID_GLASS_CYAN, ID_GLASS_LBLUE, ID_GLASS_GRAY, ID_GLASS_CLEAR;
static uint16_t ID_CREAM_CONC, ID_SMOOTH_MARBLE, ID_WHITE_WORN, ID_SMOOTH_STONETILE, ID_SQUARE_BRICK, ID_DARK_SQUARE;
static uint16_t ID_SCARLET_TILE, ID_TERRA_COBBLE, ID_RED_TERRA, ID_WHITE_CONC;
static uint16_t ID_ROAD_DASH[4], ID_ROAD_YELLOW[4], ID_ROAD_EDGE[4];
static uint16_t ID_ROAD_LIGHT[4], ID_STREET_LIGHT[4], ID_AC[4], ID_CONE[4], ID_BENCH[4], ID_IRON_FENCE[4], ID_ROAD_FENCE[4];
static uint16_t ID_BIKE[5][4]; // [color][dir4]

inline uint16_t kid(const std::string &k) {
    auto it = g_key2id.find(k);
    if (it == g_key2id.end()) {
        std::cerr << "FATAL: missing palette key: " << k << "\n";
        std::exit(1);
    }
    return it->second;
}

inline size_t vox_idx(int ix, int iy, int iz) {
    return (static_cast<size_t>(iz) * W + ix) * H + iy;
}

inline void set_vox(int wx, int wy, int wz, uint16_t bid, uint8_t prio) {
    int ix = wx - X_MIN, iz = wz - Z_MIN, iy = wy - Y_BASE;
    if ((unsigned)ix >= (unsigned)W || (unsigned)iz >= (unsigned)D || (unsigned)iy >= (unsigned)H) return;
    size_t idx = vox_idx(ix, iy, iz);
    uint16_t cur = g_vox[idx];
    uint8_t cur_p = cur >> 12;
    if (prio >= cur_p) {
        g_vox[idx] = (static_cast<uint16_t>(prio) << 12) | (bid & 0x0FFF);
    }
}

inline void force_vox(int wx, int wy, int wz, uint16_t bid, uint8_t prio) {
    int ix = wx - X_MIN, iz = wz - Z_MIN, iy = wy - Y_BASE;
    if ((unsigned)ix >= (unsigned)W || (unsigned)iz >= (unsigned)D || (unsigned)iy >= (unsigned)H) return;
    g_vox[vox_idx(ix, iy, iz)] = (static_cast<uint16_t>(prio) << 12) | (bid & 0x0FFF);
}

inline uint16_t get_vox_bid(int wx, int wy, int wz) {
    int ix = wx - X_MIN, iz = wz - Z_MIN, iy = wy - Y_BASE;
    if ((unsigned)ix >= (unsigned)W || (unsigned)iz >= (unsigned)D || (unsigned)iy >= (unsigned)H) return 0;
    return g_vox[vox_idx(ix, iy, iz)] & 0x0FFF;
}

inline uint8_t get_vox_prio(int wx, int wy, int wz) {
    int ix = wx - X_MIN, iz = wz - Z_MIN, iy = wy - Y_BASE;
    if ((unsigned)ix >= (unsigned)W || (unsigned)iz >= (unsigned)D || (unsigned)iy >= (unsigned)H) return 0;
    return g_vox[vox_idx(ix, iy, iz)] >> 12;
}

static uint32_t hash32(uint32_t x, uint32_t z) {
    uint32_t h = x * 374761393u + z * 668265263u;
    h = (h ^ (h >> 13)) * 1274126177u;
    return h ^ (h >> 16);
}

void load_palette(const std::string &path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) { std::cerr << "Cannot open " << path << "\n"; std::exit(1); }
    uint32_t count = 0;
    in.read(reinterpret_cast<char*>(&count), 4);
    g_palette.resize(count);
    for (uint32_t i = 0; i < count; ++i) {
        uint16_t klen, nlen;
        in.read(reinterpret_cast<char*>(&klen), 2);
        in.read(reinterpret_cast<char*>(&nlen), 2);
        g_palette[i].key.resize(klen);
        g_palette[i].name.resize(nlen);
        in.read(&g_palette[i].key[0], klen);
        in.read(&g_palette[i].name[0], nlen);
        uint8_t nprops = 0;
        in.read(reinterpret_cast<char*>(&nprops), 1);
        for (int p = 0; p < nprops; ++p) {
            uint8_t pklen, pvlen;
            in.read(reinterpret_cast<char*>(&pklen), 1);
            in.read(reinterpret_cast<char*>(&pvlen), 1);
            std::string pk(pklen, '\0'), pv(pvlen, '\0');
            in.read(&pk[0], pklen);
            in.read(&pv[0], pvlen);
            g_palette[i].props.emplace_back(std::move(pk), std::move(pv));
        }
        in.read(reinterpret_cast<char*>(&g_palette[i].r), 1);
        in.read(reinterpret_cast<char*>(&g_palette[i].g), 1);
        in.read(reinterpret_cast<char*>(&g_palette[i].b), 1);
        in.read(reinterpret_cast<char*>(&g_palette[i].category), 1);
        in.read(reinterpret_cast<char*>(&g_palette[i].bonus), 1);
        g_key2id[g_palette[i].key] = static_cast<uint16_t>(i);
    }

    ID_AIR = kid("air"); ID_BEDROCK = kid("bedrock"); ID_DEEPSLATE = kid("deepslate");
    ID_STONE = kid("stone"); ID_DIRT = kid("dirt"); ID_GRASS = kid("grass_block");
    ID_COARSE_DIRT = kid("coarse_dirt"); ID_SAND = kid("sand"); ID_SANDSTONE = kid("sandstone");
    ID_GRAVEL = kid("gravel"); ID_WATER = kid("water"); ID_MOSS = kid("moss_block");
    ID_CLAY = kid("clay"); ID_ANDESITE = kid("andesite");
    ID_OAK_LOG = kid("oak_log"); ID_SPRUCE_LOG = kid("spruce_log"); ID_BIRCH_LOG = kid("birch_log"); ID_DARK_OAK_LOG = kid("dark_oak_log");
    ID_OAK_LEAVES = kid("oak_leaves"); ID_SPRUCE_LEAVES = kid("spruce_leaves"); ID_BIRCH_LEAVES = kid("birch_leaves"); ID_DARK_OAK_LEAVES = kid("dark_oak_leaves");
    ID_AZALEA_LEAVES = kid("azalea_leaves"); ID_FLOWER_AZALEA = kid("flowering_azalea_leaves"); ID_CHERRY_LEAVES = kid("cherry_leaves");
    ID_LILY_PAD = kid("lily_pad"); ID_SHORT_GRASS = kid("short_grass"); ID_DANDELION = kid("dandelion");
    ID_POPPY = kid("poppy"); ID_CORNFLOWER = kid("cornflower"); ID_DAISY = kid("oxeye_daisy"); ID_TULIP = kid("pink_tulip");
    ID_TREE_BASE = kid("tree_base"); ID_ASPHALT = kid("asphalt"); ID_GOLD = kid("gold_block");
    ID_IRON_BARS = kid("iron_bars"); ID_SEA_LANTERN = kid("sea_lantern"); ID_FROGLIGHT = kid("ochre_froglight"); ID_LIGHT15 = kid("light_15");
    ID_SPRUCE_SLAB = kid("spruce_slab"); ID_STONE_SLAB = kid("smooth_stone_slab");
    ID_OAK_FENCE = kid("oak_fence"); ID_SPRUCE_FENCE = kid("spruce_fence");
    ID_SIGN_SOUTH = kid("oak_sign_south"); ID_SIGN_NORTH = kid("oak_sign_north");
    ID_GLASS_GREEN = kid("glass_green"); ID_GLASS_CYAN = kid("glass_cyan"); ID_GLASS_LBLUE = kid("glass_light_blue");
    ID_GLASS_GRAY = kid("glass_gray"); ID_GLASS_CLEAR = kid("glass_clear");
    ID_CREAM_CONC = kid("y_cream_worn_concrete"); ID_SMOOTH_MARBLE = kid("y_smooth_marble");
    ID_WHITE_WORN = kid("y_white_worn_concrete"); ID_SMOOTH_STONETILE = kid("y_smooth_stonetile");
    ID_SQUARE_BRICK = kid("y_square_brick"); ID_DARK_SQUARE = kid("y_dark_square_bricks");
    ID_SCARLET_TILE = kid("y_scarlet_tile"); ID_TERRA_COBBLE = kid("y_terracotta_cobblestone");
    ID_RED_TERRA = kid("v_red_terracotta"); ID_WHITE_CONC = kid("v_white_concrete");

    const char *dirs[4] = {"north", "south", "east", "west"};
    const char *bcols[5] = {"blue", "gray", "red", "white", "yellow"};
    for (int d = 0; d < 4; ++d) {
        ID_ROAD_DASH[d]    = kid(std::string("road_dash_") + dirs[d]);
        ID_ROAD_YELLOW[d]  = kid(std::string("road_yellow_") + dirs[d]);
        ID_ROAD_EDGE[d]    = kid(std::string("road_edge_") + dirs[d]);
        ID_ROAD_LIGHT[d]   = kid(std::string("road_light_") + dirs[d]);
        ID_STREET_LIGHT[d] = kid(std::string("street_light_") + dirs[d]);
        ID_AC[d]           = kid(std::string("ac_") + dirs[d]);
        ID_CONE[d]         = kid(std::string("cone_") + dirs[d]);
        ID_BENCH[d]        = kid(std::string("bench_oak_") + dirs[d]);
        ID_IRON_FENCE[d]   = kid(std::string("iron_fence_") + dirs[d]);
        ID_ROAD_FENCE[d]   = kid(std::string("road_fence_") + dirs[d]);
        for (int c = 0; c < 5; ++c) {
            ID_BIKE[c][d] = kid(std::string("bike_") + bcols[c] + "_" + dirs[d]);
        }
    }

    // Build 32x32x32 color LUTs
    std::vector<uint16_t> arch_ids, glass_ids, marble_ids, red_ids, wood_ids;
    for (uint16_t i = 0; i < g_palette.size(); ++i) {
        const auto &e = g_palette[i];
        if (e.category == 3) arch_ids.push_back(i);
        if (e.category == 2) glass_ids.push_back(i);
        if (e.category == 3) {
            if (e.key.find("marble") != std::string::npos || e.key.find("stone") != std::string::npos ||
                e.key.find("worn_concrete") != std::string::npos || e.key.find("lime_wall") != std::string::npos ||
                e.key.find("square_brick") != std::string::npos || e.key.find("cut_tile") != std::string::npos ||
                e.key.find("quartz") != std::string::npos || e.key.find("sandtile") != std::string::npos ||
                e.key.find("andesite") != std::string::npos || e.key.find("diorite") != std::string::npos ||
                e.key.find("calcite") != std::string::npos || e.key.find("concrete_top") != std::string::npos) {
                marble_ids.push_back(i);
            }
            if (e.key.find("brick") != std::string::npos || e.key.find("terracotta") != std::string::npos ||
                e.key.find("scarlet") != std::string::npos || e.key.find("granite") != std::string::npos ||
                e.key.find("red_") != std::string::npos || e.key.find("orange_") != std::string::npos ||
                e.key.find("brown_") != std::string::npos || e.key.find("mud_") != std::string::npos) {
                red_ids.push_back(i);
            }
            if (e.key.find("plank") != std::string::npos || e.key.find("wood") != std::string::npos) {
                wood_ids.push_back(i);
            }
        }
    }

    auto fill_lut = [&](uint16_t *lut, const std::vector<uint16_t> &cands) {
        for (int r5 = 0; r5 < 32; ++r5) {
            int r = (r5 << 3) | 4;
            for (int g5 = 0; g5 < 32; ++g5) {
                int g = (g5 << 3) | 4;
                for (int b5 = 0; b5 < 32; ++b5) {
                    int b = (b5 << 3) | 4;
                    int best_d = 1e9;
                    uint16_t best_id = cands[0];
                    for (uint16_t id : cands) {
                        int dr = r - g_palette[id].r;
                        int dg = g - g_palette[id].g;
                        int db = b - g_palette[id].b;
                        int dist = 2 * dr * dr + 4 * dg * dg + 3 * db * db;
                        // Bonus for Yuushya architectural textures
                        if (g_palette[id].bonus < 0) dist = (dist * 82) / 100;
                        if (dist < best_d) { best_d = dist; best_id = id; }
                    }
                    lut[(r5 << 10) | (g5 << 5) | b5] = best_id;
                }
            }
        }
    };
    fill_lut(g_lut_arch, arch_ids);
    fill_lut(g_lut_glass, glass_ids);
    fill_lut(g_lut_marble, marble_ids);
    fill_lut(g_lut_red, red_ids);
    fill_lut(g_lut_wood, wood_ids);
    std::printf("[Palette] Loaded %zu blocks & built 5 color LUTs\n", g_palette.size());
}

void load_textures(const std::string &path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) { std::cerr << "Cannot open " << path << "\n"; std::exit(1); }
    uint32_t count = 0;
    in.read(reinterpret_cast<char*>(&count), 4);
    g_textures.resize(count);
    for (uint32_t i = 0; i < count; ++i) {
        in.read(reinterpret_cast<char*>(&g_textures[i].w), 4);
        in.read(reinterpret_cast<char*>(&g_textures[i].h), 4);
        size_t n = static_cast<size_t>(g_textures[i].w) * g_textures[i].h * 4;
        g_textures[i].rgba.resize(n);
        in.read(reinterpret_cast<char*>(g_textures[i].rgba.data()), n);
    }
    std::printf("[Textures] Loaded %u RGBA textures\n", count);
}

void load_materials(const std::string &path) {
    std::ifstream in(path, std::ios::binary);
    if (!in) { std::cerr << "Cannot open " << path << "\n"; std::exit(1); }
    uint32_t count = 0;
    in.read(reinterpret_cast<char*>(&count), 4);
    g_materials.resize(count);
    for (uint32_t i = 0; i < count; ++i) {
        Material &m = g_materials[i];
        in.read(reinterpret_cast<char*>(&m.cls), 1);
        in.read(reinterpret_cast<char*>(&m.alphaMode), 1);
        in.read(reinterpret_cast<char*>(&m.imgIdx), 2);
        in.read(reinterpret_cast<char*>(&m.r), 1);
        in.read(reinterpret_cast<char*>(&m.g), 1);
        in.read(reinterpret_cast<char*>(&m.b), 1);
        in.read(reinterpret_cast<char*>(&m.a), 1);
        in.read(reinterpret_cast<char*>(&m.cutoff), 1);
        in.read(reinterpret_cast<char*>(&m.isEmissive), 1);
    }
    std::printf("[Materials] Loaded %u materials\n", count);
}

inline uint16_t pick_block_for_sample(const Material &mat, uint8_t layer, uint8_t flags, uint8_t r, uint8_t g, uint8_t b, uint8_t &out_prio) {
    int lidx = ((r >> 3) << 10) | ((g >> 3) << 5) | (b >> 3);

    // Portal opening override handled in caller; trim override:
    if (layer == 7) { // LANDMARK_TRIM (golden letters, motto stone, student pine)
        out_prio = PRIO_TRIM;
        if (mat.cls == 12) return ID_SPRUCE_LEAVES; // 学子松 needles
        if (mat.cls == 8 || (r > 70 && r < 140 && g < 90 && b < 60)) return ID_SPRUCE_LOG;
        if (r > 180 && g > 140 && b < 110) return ID_GOLD;
        if (r > 150 && g < 80 && b < 80) return ID_SCARLET_TILE;
        return g_lut_marble[lidx];
    }

    if (mat.cls == 1) { // GLASS
        out_prio = (layer == 5) ? PRIO_INTERIOR : PRIO_GLASS;
        if (flags & 1) { // Main Building H iconic dark-green windows!
            return (g > b + 5 || r < 90) ? ID_GLASS_GREEN : ID_GLASS_CYAN;
        }
        return g_lut_glass[lidx];
    }

    if (mat.cls == 2) { // ASPHALT
        out_prio = (layer == 4) ? PRIO_ROAD : PRIO_BUILDING;
        return ID_ASPHALT;
    }
    if (mat.cls == 3) { // LAWN (stadium pitch, east training pitches, plaza grass!)
        out_prio = (layer == 4) ? PRIO_MARKING : PRIO_TERRAIN;
        return ID_GRASS;
    }
    if (mat.cls == 4) { // SAND
        out_prio = PRIO_TERRAIN;
        return ID_SAND;
    }
    if (mat.cls == 5) { // WATER
        out_prio = PRIO_WATER;
        return ID_WATER;
    }
    if (mat.cls == 6) { // GOLD / BRASS
        out_prio = PRIO_TRIM;
        return ID_GOLD;
    }
    if (mat.cls == 7) { // EMISSIVE
        out_prio = (layer == 5) ? PRIO_INTERIOR : PRIO_TRIM;
        return (b > r + 20) ? ID_SEA_LANTERN : ID_FROGLIGHT;
    }
    if (mat.cls == 8) { // WOOD
        out_prio = (layer == 5) ? PRIO_INTERIOR : (layer == 4 ? PRIO_ROAD : PRIO_BUILDING);
        return g_lut_wood[lidx];
    }
    if (mat.cls == 9) { // IRON / METAL
        out_prio = (layer == 5) ? PRIO_INTERIOR : PRIO_BUILDING;
        if (flags & 4 && r < 90 && g < 90 && b < 90) return ID_IRON_BARS; // South gate wrought iron!
        return g_lut_arch[lidx];
    }
    if (mat.cls == 12) { // FOLIAGE
        out_prio = PRIO_VEG;
        return (g > 105) ? ID_AZALEA_LEAVES : ID_SPRUCE_LEAVES;
    }

    // Default priorities by layer
    if (layer == 3) out_prio = PRIO_OUTER;
    else if (layer == 4) {
        // White painted lines on stadium pitch / track / sports courts sit cleanly above grass & track!
        if (mat.cls == 0 && r > 220 && g > 220 && b > 220) {
            out_prio = PRIO_VEG;
            return ID_WHITE_CONC;
        }
        out_prio = PRIO_ROAD;
    }
    else if (layer == 5) out_prio = PRIO_INTERIOR;
    else out_prio = (flags & 16) ? PRIO_TRIM : PRIO_BUILDING;

    // Main Building H special cream/ivory aesthetic polish (matching real photo!)
    if ((flags & 1) && layer == 6) {
        int lum = (r * 3 + g * 6 + b) / 10;
        if (lum >= 180 && std::abs((int)r - (int)b) < 40) {
            return (lum >= 216) ? ID_SMOOTH_MARBLE : ID_CREAM_CONC;
        }
        if (!(flags & 16) && g > r + 8 && g > b + 8 && lum < 120) {
            out_prio = PRIO_GLASS;
            return ID_GLASS_GREEN;
        }
    }

    if (mat.cls == 10) return g_lut_marble[lidx];
    if (mat.cls == 11) return g_lut_red[lidx];
    return g_lut_arch[lidx];
}

struct Vert {
    float x, y, z, u, v;
    uint8_t r, g, b, a;
};

struct Batch {
    uint8_t layer;
    uint8_t flags;
    uint16_t matId;
    std::vector<Vert> verts;
    std::vector<uint32_t> idx;
};

void rasterize_terrain_2d(const Batch &b, bool isSand, bool isLake) {
    size_t ntris = b.idx.size() / 3;
    for (size_t t = 0; t < ntris; ++t) {
        const Vert &v0 = b.verts[b.idx[t * 3]];
        const Vert &v1 = b.verts[b.idx[t * 3 + 1]];
        const Vert &v2 = b.verts[b.idx[t * 3 + 2]];

        int minX = std::max(X_MIN, (int)std::floor(std::min({v0.x, v1.x, v2.x})));
        int maxX = std::min(X_MAX - 1, (int)std::ceil(std::max({v0.x, v1.x, v2.x})));
        int minZ = std::max(Z_MIN, (int)std::floor(std::min({v0.z, v1.z, v2.z})));
        int maxZ = std::min(Z_MAX - 1, (int)std::ceil(std::max({v0.z, v1.z, v2.z})));
        if (minX > maxX || minZ > maxZ) continue;

        float dx1 = v1.x - v0.x, dz1 = v1.z - v0.z;
        float dx2 = v2.x - v0.x, dz2 = v2.z - v0.z;
        float det = dx1 * dz2 - dx2 * dz1;
        if (std::fabs(det) < 1e-6f) continue;
        float invDet = 1.0f / det;

        for (int wz = minZ; wz <= maxZ; ++wz) {
            float pz = wz + 0.5f - v0.z;
            int iz = wz - Z_MIN;
            for (int wx = minX; wx <= maxX; ++wx) {
                float px = wx + 0.5f - v0.x;
                float u = (px * dz2 - dx2 * pz) * invDet;
                float v = (dx1 * pz - px * dz1) * invDet;
                if (u >= -1e-4f && v >= -1e-4f && u + v <= 1.0001f) {
                    float y = v0.y + u * (v1.y - v0.y) + v * (v2.y - v0.y);
                    float y_mc = y + Y_OFFSET;
                    size_t cell = static_cast<size_t>(iz) * W + (wx - X_MIN);
                    if (isLake) {
                        if (std::isnan(g_lake_h[cell]) || y_mc > g_lake_h[cell]) {
                            g_lake_h[cell] = y_mc;
                        }
                    } else if (isSand) {
                        if (std::isnan(g_terrain_h[cell]) || y_mc > g_terrain_h[cell] - 0.5f) {
                            g_terrain_h[cell] = std::isnan(g_terrain_h[cell]) ? y_mc : std::max(g_terrain_h[cell], y_mc);
                            g_terrain_type[cell] = 2; // SAND
                        }
                    } else {
                        if (std::isnan(g_terrain_h[cell]) || y_mc > g_terrain_h[cell]) {
                            g_terrain_h[cell] = y_mc;
                            if (g_terrain_type[cell] == 0) g_terrain_type[cell] = 1; // GRASS
                        }
                    }
                }
            }
        }
    }
}

void build_solid_terrain_and_water() {
    std::printf("[Pass 1] Sealing terrain heightmap & generating solid ground + Yellow Sea + campus lakes...\n");
    // 2-pass hole fill on terrain_h for any triangle edge gaps
    std::vector<float> tmp = g_terrain_h;
    for (int pass = 0; pass < 3; ++pass) {
        int filled = 0;
        for (int iz = 1; iz < D - 1; ++iz) {
            for (int ix = 1; ix < W - 1; ++ix) {
                size_t c = static_cast<size_t>(iz) * W + ix;
                if (!std::isnan(g_terrain_h[c])) continue;
                float sum = 0; int cnt = 0;
                const int offs[4] = {-1, 1, -W, W};
                for (int o : offs) {
                    if (!std::isnan(g_terrain_h[c + o])) { sum += g_terrain_h[c + o]; cnt++; }
                }
                if (cnt > 0) { tmp[c] = sum / cnt; filled++; }
            }
        }
        g_terrain_h.swap(tmp);
        tmp = g_terrain_h;
        if (filled == 0) break;
    }

    // Fill voxels in parallel by Z rows
    #pragma omp parallel for schedule(static)
    for (int iz = 0; iz < D; ++iz) {
        int wz = Z_MIN + iz;
        for (int ix = 0; ix < W; ++ix) {
            int wx = X_MIN + ix;
            size_t cell = static_cast<size_t>(iz) * W + ix;
            float fh = g_terrain_h[cell];
            if (std::isnan(fh)) fh = SEA_Y - 4.0f;
            int ty = std::clamp((int)std::lround(fh), Y_BASE + 2, Y_TOP - 2);
            uint8_t ttype = g_terrain_type[cell];

            // Compute local slope for cliff stone appearance
            int steep = 0;
            if (ix > 0 && ix < W - 1 && iz > 0 && iz < D - 1) {
                float hL = g_terrain_h[cell - 1], hR = g_terrain_h[cell + 1];
                float hU = g_terrain_h[cell - W], hD = g_terrain_h[cell + W];
                if (!std::isnan(hL) && !std::isnan(hR) && !std::isnan(hU) && !std::isnan(hD)) {
                    float dh = std::max(std::fabs(hR - hL), std::fabs(hD - hU)) * 0.5f;
                    if (dh >= 1.35f) steep = 1;
                }
            }

            // Check if this column is inside a campus lake (日湖, 月湖, 天鹅湖, 庭园池)
            float flh = g_lake_h[cell];
            if (!std::isnan(flh)) {
                int ly = std::clamp((int)std::lround(flh), SEA_Y, Y_TOP - 4);
                int bed = std::max(Y_BASE + 1, ly - 3);
                for (int y = Y_BASE; y < bed; ++y) set_vox(wx, y, wz, ID_STONE, PRIO_SUBSOIL);
                set_vox(wx, bed, wz, ((hash32(wx, wz) & 3) == 0 ? ID_CLAY : ID_SAND), PRIO_SUBSOIL);
                for (int y = bed + 1; y <= ly; ++y) set_vox(wx, y, wz, ID_WATER, PRIO_WATER);
                // Update terrain_h so nothing pokes through lake
                g_terrain_h[cell] = (float)ly;
                continue;
            }

            // Underwater / Yellow Sea (Xiaoshidao Bay)
            if (ty <= SEA_Y) {
                int seabed = std::min(ty, SEA_Y - 1);
                for (int y = Y_BASE; y < seabed - 2; ++y) set_vox(wx, y, wz, ID_STONE, PRIO_SUBSOIL);
                for (int y = std::max(Y_BASE, seabed - 2); y <= seabed; ++y) {
                    uint16_t sb = (ttype == 2 || wx < -700) ? ID_SAND : ID_GRAVEL;
                    set_vox(wx, y, wz, sb, PRIO_SUBSOIL);
                }
                for (int y = seabed + 1; y <= SEA_Y; ++y) set_vox(wx, y, wz, ID_WATER, PRIO_WATER);
            } else {
                // Land column
                for (int y = Y_BASE; y < ty - 3; ++y) set_vox(wx, y, wz, ID_STONE, PRIO_SUBSOIL);
                if (ttype == 2 && ty <= SEA_Y + 6) {
                    // Golden Beach sand!
                    for (int y = std::max(Y_BASE, ty - 3); y < ty; ++y) set_vox(wx, y, wz, ID_SANDSTONE, PRIO_SUBSOIL);
                    set_vox(wx, ty, wz, ID_SAND, PRIO_TERRAIN);
                } else if (steep) {
                    for (int y = std::max(Y_BASE, ty - 3); y <= ty; ++y) {
                        set_vox(wx, y, wz, ((hash32(wx + y, wz) & 3) == 0 ? ID_ANDESITE : ID_STONE), PRIO_TERRAIN);
                    }
                } else {
                    for (int y = std::max(Y_BASE, ty - 3); y < ty; ++y) set_vox(wx, y, wz, ID_DIRT, PRIO_SUBSOIL);
                    set_vox(wx, ty, wz, ID_GRASS, PRIO_TERRAIN);
                }
            }
        }
    }
}

void rasterize_mesh_batch(const Batch &b) {
    if (b.matId >= g_materials.size()) return;
    const Material &mat = g_materials[b.matId];
    if (mat.cls == 13) return; // shadow

    const Texture *tex = (mat.imgIdx >= 0 && mat.imgIdx < (int)g_textures.size()) ? &g_textures[mat.imgIdx] : nullptr;
    const bool hasUV = (b.flags & 8) && tex && tex->w > 0 && tex->h > 0;
    const bool isPortal = (b.flags & 2) != 0;
    const bool isRoadLayer = (b.layer == 4);

    size_t ntris = b.idx.size() / 3;
    for (size_t t = 0; t < ntris; ++t) {
        const Vert &v0 = b.verts[b.idx[t * 3]];
        const Vert &v1 = b.verts[b.idx[t * 3 + 1]];
        const Vert &v2 = b.verts[b.idx[t * 3 + 2]];

        // Edge vectors
        float e1x = v1.x - v0.x, e1y = v1.y - v0.y, e1z = v1.z - v0.z;
        float e2x = v2.x - v0.x, e2y = v2.y - v0.y, e2z = v2.z - v0.z;
        // Normal for flat-road snap check
        float nx = e1y * e2z - e1z * e2y;
        float ny = e1z * e2x - e1x * e2z;
        float nz = e1x * e2y - e1y * e2x;
        float nlen = std::sqrt(nx * nx + ny * ny + nz * nz);
        if (nlen < 1e-6f) continue;
        bool isFlatRoad = isRoadLayer && (std::fabs(ny) / nlen > 0.72f);

        float len1 = std::sqrt(e1x * e1x + e1y * e1y + e1z * e1z);
        float len2 = std::sqrt(e2x * e2x + e2y * e2y + e2z * e2z);
        float e3x = v2.x - v1.x, e3y = v2.y - v1.y, e3z = v2.z - v1.z;
        float len3 = std::sqrt(e3x * e3x + e3y * e3y + e3z * e3z);

        // Adaptive step <= 0.42m so walls/roofs/roads are 100% solid with zero gaps
        int steps1 = std::max(1, (int)std::ceil(std::max(len1, len3) / 0.42f));
        int steps2 = std::max(1, (int)std::ceil(len2 / 0.42f));
        // Cap absurdly huge single outer-backdrop triangles to prevent runaway loops
        if (steps1 > 1200) steps1 = 1200;
        if (steps2 > 1200) steps2 = 1200;

        float inv1 = 1.0f / steps1;
        float inv2 = 1.0f / steps2;

        for (int i = 0; i <= steps1; ++i) {
            float su = i * inv1;
            int maxJ = (int)std::ceil((1.0f - su) * steps2);
            for (int j = 0; j <= maxJ; ++j) {
                float sv = j * inv2;
                if (su + sv > 1.001f) sv = std::max(0.0f, 1.0f - su);
                float sw = 1.0f - su - sv;

                float px = sw * v0.x + su * v1.x + sv * v2.x;
                float py = sw * v0.y + su * v1.y + sv * v2.y;
                float pz = sw * v0.z + su * v1.z + sv * v2.z;

                int wx = (int)std::floor(px);
                int wz = (int)std::floor(pz);
                if (wx < X_MIN || wx >= X_MAX || wz < Z_MIN || wz >= Z_MAX) continue;
                int wy = (int)std::floor(py + Y_OFFSET + 0.35f);
                if (wy < Y_BASE || wy >= Y_TOP) continue;

                // Interpolate vertex color
                int cr = (int)(sw * v0.r + su * v1.r + sv * v2.r);
                int cg = (int)(sw * v0.g + su * v1.g + sv * v2.g);
                int cb = (int)(sw * v0.b + su * v1.b + sv * v2.b);
                int ca = 255;

                // Sample texture if present
                if (hasUV) {
                    float tu = sw * v0.u + su * v1.u + sv * v2.u;
                    float tv = sw * v0.v + su * v1.v + sv * v2.v;
                    tu = tu - std::floor(tu);
                    tv = tv - std::floor(tv);
                    int tx = std::clamp((int)(tu * tex->w), 0, (int)tex->w - 1);
                    int ty_px = std::clamp((int)(tv * tex->h), 0, (int)tex->h - 1);
                    const uint8_t *pxp = &tex->rgba[(static_cast<size_t>(ty_px) * tex->w + tx) * 4];
                    ca = pxp[3];
                    if (mat.alphaMode == 1 && ca < mat.cutoff) continue; // Alpha-cutout skip!
                    if (ca < 40) continue;
                    cr = (cr * pxp[0]) >> 8;
                    cg = (cg * pxp[1]) >> 8;
                    cb = (cb * pxp[2]) >> 8;
                }
                cr = (cr * mat.r) >> 8;
                cg = (cg * mat.g) >> 8;
                cb = (cb * mat.b) >> 8;

                uint8_t prio = PRIO_BUILDING;
                uint16_t bid = pick_block_for_sample(mat, b.layer, b.flags, (uint8_t)cr, (uint8_t)cg, (uint8_t)cb, prio);

                // Portal doorway openings: keep lower 3-5 blocks walkable!
                if (isPortal) {
                    size_t cell = static_cast<size_t>(wz - Z_MIN) * W + (wx - X_MIN);
                    int ty = std::isnan(g_terrain_h[cell]) ? 68 : (int)std::lround(g_terrain_h[cell]);
                    int open_h = (b.flags & 4) ? 5 : 3; // South Gate tall arch vs building door!
                    if (wy >= ty + 1 && wy <= ty + open_h) {
                        set_vox(wx, wy, wz, ID_AIR, PRIO_PORTAL);
                        continue;
                    }
                }

                // Anti-Z-fighting road/plaza surface snap!
                if (isFlatRoad) {
                    size_t cell = static_cast<size_t>(wz - Z_MIN) * W + (wx - X_MIN);
                    int ty = std::isnan(g_terrain_h[cell]) ? 68 : (int)std::lround(g_terrain_h[cell]);
                    if (wy >= ty - 1 && wy <= ty + 1) {
                        wy = ty; // Flush with terrain surface!
                        // Clear stray grass/water above road
                        if (get_vox_prio(wx, wy + 1, wz) <= PRIO_TERRAIN) {
                            force_vox(wx, wy + 1, wz, ID_AIR, PRIO_AIR);
                        }
                    } else if (wy == ty + 2) {
                        // Raised plaza/step: fill solid step underneath
                        set_vox(wx, ty + 1, wz, ID_SMOOTH_STONETILE, PRIO_ROAD);
                    }
                    // Stadium & East Training soccer pitches: lush mowed grass/moss stripes!
                    if (bid == ID_GRASS && ((wx >= -305 && wx <= -225 && wz >= 90 && wz <= 202) ||
                                            (wx >= 75 && wx <= 288 && wz >= 490 && wz <= 675))) {
                        if (((wz / 6) & 1) == 0) bid = ID_MOSS;
                    }
                }

                set_vox(wx, wy, wz, bid, prio);
            }
        }
    }
}

void ground_building_foundations() {
    std::printf("[Pass 3b] Grounding hillside building foundations...\n");
    #pragma omp parallel for schedule(static)
    for (int iz = 0; iz < D; ++iz) {
        int wz = Z_MIN + iz;
        for (int ix = 0; ix < W; ++ix) {
            int wx = X_MIN + ix;
            size_t cell = static_cast<size_t>(iz) * W + ix;
            if (std::isnan(g_terrain_h[cell])) continue;
            int ty = std::clamp((int)std::lround(g_terrain_h[cell]), Y_BASE + 1, Y_TOP - 8);
            // Check if there's an exterior building block starting 1..6 blocks above ground with air below
            int lowest_bldg = -1;
            for (int y = ty + 1; y <= std::min(Y_TOP - 1, ty + 6); ++y) {
                uint8_t p = get_vox_prio(wx, y, wz);
                if (p == PRIO_BUILDING || p == PRIO_OUTER) {
                    lowest_bldg = y;
                    break;
                }
                if (p == PRIO_PORTAL) break; // Don't fill under open doorway!
            }
            if (lowest_bldg > ty + 1) {
                // Only fill if there's at least 2 blocks of building wall above (not a thin tree/overhang/bridge/portico canopy!)
                bool has_wall_above = (lowest_bldg + 2 < Y_TOP) &&
                    (get_vox_prio(wx, lowest_bldg + 1, wz) >= PRIO_BUILDING) &&
                    (get_vox_prio(wx, lowest_bldg + 2, wz) >= PRIO_BUILDING);
                if (has_wall_above) {
                    for (int y = ty; y < lowest_bldg; ++y) {
                        if (get_vox_prio(wx, y, wz) < PRIO_ROAD) {
                            set_vox(wx, y, wz, ID_SMOOTH_STONETILE, PRIO_ROAD);
                        }
                    }
                }
            }
        }
    }
}

// Natural multi-species tree & shrub generator
void place_tree(int wx, int wy, int wz, float scale, uint8_t kind) {
    // Check base isn't inside a building or on asphalt road!
    uint8_t p0 = get_vox_prio(wx, wy, wz);
    uint16_t b0 = get_vox_bid(wx, wy, wz);
    if (b0 == ID_ASPHALT || b0 == ID_WATER || p0 >= PRIO_INTERIOR) return;
    if (get_vox_prio(wx, wy + 1, wz) >= PRIO_INTERIOR || get_vox_prio(wx, wy + 2, wz) >= PRIO_INTERIOR) return;

    uint32_t h = hash32(wx * 3 + kind, wz * 7 + (int)(scale * 10));
    float sc = std::clamp(scale, 0.65f, 1.55f);

    // If tree is on paved stone/plaza (not grass/dirt/sand), add Yuushya tree_base planter!
    if (b0 != ID_GRASS && b0 != ID_DIRT && b0 != ID_SAND && b0 != ID_MOSS && p0 == PRIO_ROAD) {
        set_vox(wx, wy + 1, wz, ID_TREE_BASE, PRIO_VEG);
    }

    if (kind == 1) {
        // Weihai Coastal Black Pine (Spruce)
        int th = std::clamp((int)std::lround(7.0f * sc) + (int)(h % 3), 5, 13);
        for (int y = 1; y <= th - 1; ++y) set_vox(wx, wy + y, wz, ID_SPRUCE_LOG, PRIO_VEG);
        int crown_start = std::max(2, th / 3);
        for (int y = crown_start; y <= th + 1; ++y) {
            float frac = (float)(y - crown_start) / (float)(th + 1 - crown_start);
            int rad = std::max(0, (int)std::lround((1.0f - frac) * 2.6f * std::min(1.2f, sc)));
            if (y == th + 1) rad = 0;
            for (int dz = -rad; dz <= rad; ++dz) {
                for (int dx = -rad; dx <= rad; ++dx) {
                    if (dx == 0 && dz == 0 && y < th) continue;
                    if (dx * dx + dz * dz <= rad * rad + (rad > 1 ? 1 : 0)) {
                        if (rad >= 2 && std::abs(dx) == rad && std::abs(dz) == rad && ((h + y) & 1)) continue;
                        set_vox(wx + dx, wy + y, wz + dz, ID_SPRUCE_LEAVES, PRIO_VEG);
                    }
                }
            }
        }
    } else if (kind == 2) {
        // Campus Avenue Plane Tree (悬铃木) - tall trunk + wide lush canopy
        int th = std::clamp((int)std::lround(7.5f * sc) + (int)(h % 2), 6, 11);
        uint16_t log_id = (h % 5 == 0) ? ID_BIRCH_LOG : ID_OAK_LOG;
        uint16_t leaf_id = (h % 5 == 0) ? ID_BIRCH_LEAVES : ID_OAK_LEAVES;
        for (int y = 1; y <= th - 2; ++y) set_vox(wx, wy + y, wz, log_id, PRIO_VEG);
        int r_max = (sc > 1.1f) ? 3 : 2;
        for (int dy = -2; dy <= 2; ++dy) {
            int r = (std::abs(dy) == 2) ? std::max(1, r_max - 1) : r_max;
            for (int dz = -r; dz <= r; ++dz) {
                for (int dx = -r; dx <= r; ++dx) {
                    if (dx == 0 && dz == 0 && dy < 0) continue;
                    if (dx * dx + dz * dz + dy * dy <= r * r + 1) {
                        set_vox(wx + dx, wy + th - 1 + dy, wz + dz, leaf_id, PRIO_VEG);
                    }
                }
            }
        }
    } else if (kind == 3) {
        // Small ornamental courtyard tree
        int th = 3 + (h % 2);
        bool cherry = (h % 3 == 0);
        for (int y = 1; y <= th; ++y) set_vox(wx, wy + y, wz, ID_OAK_LOG, PRIO_VEG);
        uint16_t leaf_id = cherry ? ID_CHERRY_LEAVES : ID_FLOWER_AZALEA;
        for (int dy = 0; dy <= 1; ++dy) {
            int r = (dy == 0) ? 2 : 1;
            for (int dz = -r; dz <= r; ++dz)
                for (int dx = -r; dx <= r; ++dx)
                    if (std::abs(dx) + std::abs(dz) <= r + 1)
                        set_vox(wx + dx, wy + th + dy, wz + dz, leaf_id, PRIO_VEG);
        }
    } else {
        // Mixed Woodland / Campus Broadleaf (Oak, Birch, Dark Oak, Spruce, occasional Cherry)
        uint32_t sp = h % 12;
        if (sp <= 3) {
            // Pine on hills
            place_tree(wx, wy, wz, scale, 1);
            return;
        }
        int th = std::clamp((int)std::lround(5.5f * sc) + (int)(h % 3), 4, 10);
        uint16_t log_id = (sp <= 7) ? ID_OAK_LOG : (sp <= 9 ? ID_BIRCH_LOG : ID_DARK_OAK_LOG);
        uint16_t leaf_id = (sp == 11 && wz > -200 && wz < 450) ? ID_CHERRY_LEAVES :
                           (sp <= 7 ? ID_OAK_LEAVES : (sp <= 9 ? ID_BIRCH_LEAVES : ID_DARK_OAK_LEAVES));
        for (int y = 1; y <= th - 1; ++y) set_vox(wx, wy + y, wz, log_id, PRIO_VEG);
        int r_max = (th >= 7) ? 3 : 2;
        for (int dy = -1; dy <= 2; ++dy) {
            int r = (dy == 2) ? 1 : r_max;
            for (int dz = -r; dz <= r; ++dz) {
                for (int dx = -r; dx <= r; ++dx) {
                    if (dx == 0 && dz == 0 && dy < 0) continue;
                    if (dx * dx + dz * dz <= r * r + (dy <= 0 ? 1 : 0)) {
                        if (std::abs(dx) == r && std::abs(dz) == r && ((hash32(wx + dx, wz + dz) & 1) == 0)) continue;
                        set_vox(wx + dx, wy + th - 1 + dy, wz + dz, leaf_id, PRIO_VEG);
                    }
                }
            }
        }
    }
}

void place_instances_and_props(const std::string &inst_path) {
    std::ifstream in(inst_path, std::ios::binary);
    if (!in) { std::cerr << "Cannot open " << inst_path << "\n"; std::exit(1); }

    auto ground_y = [&](int wx, int wz, float fallback_glb_y) -> int {
        int ix = wx - X_MIN, iz = wz - Z_MIN;
        if ((unsigned)ix < (unsigned)W && (unsigned)iz < (unsigned)D) {
            float fh = g_terrain_h[static_cast<size_t>(iz) * W + ix];
            if (!std::isnan(fh)) return std::clamp((int)std::lround(fh), Y_BASE + 1, Y_TOP - 20);
        }
        return std::clamp((int)std::lround(fallback_glb_y + Y_OFFSET), Y_BASE + 1, Y_TOP - 20);
    };

    // 1. Trees
    uint32_t ntrees = 0;
    in.read(reinterpret_cast<char*>(&ntrees), 4);
    for (uint32_t i = 0; i < ntrees; ++i) {
        float x, y, z, s; uint8_t k;
        in.read(reinterpret_cast<char*>(&x), 4);
        in.read(reinterpret_cast<char*>(&y), 4);
        in.read(reinterpret_cast<char*>(&z), 4);
        in.read(reinterpret_cast<char*>(&s), 4);
        in.read(reinterpret_cast<char*>(&k), 1);
        int wx = (int)std::lround(x), wz = (int)std::lround(z);
        if (wx < X_MIN + 2 || wx >= X_MAX - 2 || wz < Z_MIN + 2 || wz >= Z_MAX - 2) continue;
        int wy = ground_y(wx, wz, y);
        place_tree(wx, wy, wz, s, k);
    }

    // 2. Shrubs & Trimmed Boxwood Hedges
    uint32_t nshrubs = 0;
    in.read(reinterpret_cast<char*>(&nshrubs), 4);
    for (uint32_t i = 0; i < nshrubs; ++i) {
        float x, y, z, s; uint8_t k;
        in.read(reinterpret_cast<char*>(&x), 4);
        in.read(reinterpret_cast<char*>(&y), 4);
        in.read(reinterpret_cast<char*>(&z), 4);
        in.read(reinterpret_cast<char*>(&s), 4);
        in.read(reinterpret_cast<char*>(&k), 1);
        int wx = (int)std::lround(x), wz = (int)std::lround(z);
        if (wx < X_MIN + 1 || wx >= X_MAX - 1 || wz < Z_MIN + 1 || wz >= Z_MAX - 1) continue;
        int wy = ground_y(wx, wz, y);
        if (get_vox_bid(wx, wy, wz) == ID_ASPHALT || get_vox_bid(wx, wy, wz) == ID_WATER) continue;
        if (get_vox_prio(wx, wy + 1, wz) >= PRIO_INTERIOR) continue;
        uint16_t leaf = (k == 1) ? ID_AZALEA_LEAVES : (((hash32(wx, wz) % 4) == 0) ? ID_FLOWER_AZALEA : ID_AZALEA_LEAVES);
        set_vox(wx, wy + 1, wz, leaf, PRIO_VEG);
        if (s > 1.15f) set_vox(wx, wy + 2, wz, leaf, PRIO_VEG);
    }

    // 3. Yuushya Street Lamps & Park Lamps (with warm light blocks!)
    uint32_t nlamps = 0;
    in.read(reinterpret_cast<char*>(&nlamps), 4);
    int placed_lamps = 0;
    for (uint32_t i = 0; i < nlamps; ++i) {
        float x, y, z; uint8_t d, k;
        in.read(reinterpret_cast<char*>(&x), 4);
        in.read(reinterpret_cast<char*>(&y), 4);
        in.read(reinterpret_cast<char*>(&z), 4);
        in.read(reinterpret_cast<char*>(&d), 1);
        in.read(reinterpret_cast<char*>(&k), 1);
        int wx = (int)std::lround(x), wz = (int)std::lround(z);
        if (wx < X_MIN + 1 || wx >= X_MAX - 1 || wz < Z_MIN + 1 || wz >= Z_MAX - 1) continue;
        int wy = ground_y(wx, wz, y);
        if (get_vox_prio(wx, wy + 1, wz) >= PRIO_BUILDING) continue;
        int pole_h = (k == 1) ? 5 : 4;
        for (int dy = 1; dy < pole_h; ++dy) set_vox(wx, wy + dy, wz, ID_IRON_BARS, PRIO_PROP);
        set_vox(wx, wy + pole_h, wz, (k == 1) ? ID_ROAD_LIGHT[d & 3] : ID_STREET_LIGHT[d & 3], PRIO_PROP);
        // Add invisible light source right beside/above so streets illuminate beautifully at night!
        if (get_vox_bid(wx, wy + pole_h + 1, wz) == ID_AIR) {
            set_vox(wx, wy + pole_h + 1, wz, ID_LIGHT15, PRIO_PROP);
        }
        placed_lamps++;
    }

    // 4. Yuushya Air Conditioners (2,272 dorm & teaching building AC outdoor units!)
    uint32_t nacs = 0;
    in.read(reinterpret_cast<char*>(&nacs), 4);
    int placed_acs = 0;
    for (uint32_t i = 0; i < nacs; ++i) {
        float x, y, z; uint8_t d;
        in.read(reinterpret_cast<char*>(&x), 4);
        in.read(reinterpret_cast<char*>(&y), 4);
        in.read(reinterpret_cast<char*>(&z), 4);
        in.read(reinterpret_cast<char*>(&d), 1);
        int wx = (int)std::lround(x), wy = (int)std::lround(y + Y_OFFSET), wz = (int)std::lround(z);
        if (wx < X_MIN || wx >= X_MAX || wz < Z_MIN || wz >= Z_MAX || wy < Y_BASE || wy >= Y_TOP) continue;
        if (get_vox_prio(wx, wy, wz) < PRIO_BUILDING) {
            set_vox(wx, wy, wz, ID_AC[d & 3], PRIO_PROP);
            placed_acs++;
        }
    }

    // 5. Yuushya Parked Bicycles / E-Bikes
    uint32_t nbikes = 0;
    in.read(reinterpret_cast<char*>(&nbikes), 4);
    int placed_bikes = 0;
    for (uint32_t i = 0; i < nbikes; ++i) {
        float x, y, z; uint8_t d, c;
        in.read(reinterpret_cast<char*>(&x), 4);
        in.read(reinterpret_cast<char*>(&y), 4);
        in.read(reinterpret_cast<char*>(&z), 4);
        in.read(reinterpret_cast<char*>(&d), 1);
        in.read(reinterpret_cast<char*>(&c), 1);
        int wx = (int)std::lround(x), wz = (int)std::lround(z);
        if (wx < X_MIN || wx >= X_MAX || wz < Z_MIN || wz >= Z_MAX) continue;
        int wy = ground_y(wx, wz, y);
        if (get_vox_bid(wx, wy, wz) != ID_WATER && get_vox_prio(wx, wy + 1, wz) < PRIO_INTERIOR) {
            set_vox(wx, wy + 1, wz, ID_BIKE[c % 5][d & 3], PRIO_PROP);
            placed_bikes++;
        }
    }

    // 6. South Gate Yuushya Traffic Cones
    uint32_t ncones = 0;
    in.read(reinterpret_cast<char*>(&ncones), 4);
    for (uint32_t i = 0; i < ncones; ++i) {
        float x, y, z;
        in.read(reinterpret_cast<char*>(&x), 4);
        in.read(reinterpret_cast<char*>(&y), 4);
        in.read(reinterpret_cast<char*>(&z), 4);
        int wx = (int)std::lround(x), wz = (int)std::lround(z);
        int wy = ground_y(wx, wz, y);
        set_vox(wx, wy + 1, wz, ID_CONE[1], PRIO_PROP);
    }

    // 7. Yuushya Road Lane Markings along calibrated DATA.roads centerlines!
    uint32_t nsegs = 0;
    in.read(reinterpret_cast<char*>(&nsegs), 4);
    int marked_blocks = 0;
    for (uint32_t i = 0; i < nsegs; ++i) {
        float x0, z0, x1, z1;
        in.read(reinterpret_cast<char*>(&x0), 4);
        in.read(reinterpret_cast<char*>(&z0), 4);
        in.read(reinterpret_cast<char*>(&x1), 4);
        in.read(reinterpret_cast<char*>(&z1), 4);
        float dx = x1 - x0, dz = z1 - z0;
        float len = std::hypot(dx, dz);
        if (len < 1.0f) continue;
        bool ns = std::fabs(dz) >= std::fabs(dx);
        int dir = ns ? 0 : 2; // north (N-S) vs east (E-W)
        int steps = (int)std::ceil(len);
        for (int s = 0; s <= steps; ++s) {
            if ((s % 4) >= 2) continue; // Crisp dashed lane line (2 blocks marked, 2 blocks asphalt)
            float t = (float)s / std::max(1, steps);
            int wx = (int)std::lround(x0 + dx * t);
            int wz = (int)std::lround(z0 + dz * t);
            if (wx < X_MIN + 3 || wx >= X_MAX - 3 || wz < Z_MIN + 3 || wz >= Z_MAX - 3) continue;
            int wy = ground_y(wx, wz, 0);
            if (get_vox_bid(wx, wy, wz) != ID_ASPHALT) continue;
            // Verify multi-lane road (asphalt at least 2 blocks on both sides perpendicular!)
            int px = ns ? 1 : 0, pz = ns ? 0 : 1;
            bool wide = (get_vox_bid(wx + px * 2, wy, wz + pz * 2) == ID_ASPHALT) &&
                        (get_vox_bid(wx - px * 2, wy, wz - pz * 2) == ID_ASPHALT);
            if (!wide) continue;
            // Harbin Institute Rd (central south axis) gets iconic yellow double/centerline; campus roads get crisp white dashed line
            bool isMainAve = (std::abs(wx) < 20 && wz > 410 && wz < 760);
            set_vox(wx, wy, wz, isMainAve ? ID_ROAD_YELLOW[dir] : ID_ROAD_DASH[dir], PRIO_MARKING);
            marked_blocks++;
        }
    }

    // 8. Bridges (ensure crisp walkable deck)
    uint32_t nbridges = 0;
    in.read(reinterpret_cast<char*>(&nbridges), 4);
    for (uint32_t i = 0; i < nbridges; ++i) {
        float bx, bz, ang, blen, bw, bh;
        in.read(reinterpret_cast<char*>(&bx), 4);
        in.read(reinterpret_cast<char*>(&bz), 4);
        in.read(reinterpret_cast<char*>(&ang), 4);
        in.read(reinterpret_cast<char*>(&blen), 4);
        in.read(reinterpret_cast<char*>(&bw), 4);
        in.read(reinterpret_cast<char*>(&bh), 4);
        // GLB already contains bridge meshes; just skip overwriting
    }

    // 9. Campus Benches along Sunshine Plaza, Central Axis & Lakesides + Lily Pads on Lakes + Wildflowers
    const int bench_spots[][3] = {
        {-16, 68, 82}, {-16, 68, 96}, {16, 68, 82}, {16, 68, 96},
        {-18, 68, 175}, {18, 68, 175}, {-18, 68, 260}, {18, 68, 260},
        {-25, 68, 355}, {25, 68, 355}, {-88, 68, 134}, {55, 68, 120},
    };
    for (auto &bs : bench_spots) {
        int wy = ground_y(bs[0], bs[2], 0);
        if (get_vox_prio(bs[0], wy + 1, bs[2]) < PRIO_BUILDING) {
            set_vox(bs[0], wy + 1, bs[2], ID_BENCH[bs[0] < 0 ? 2 : 3], PRIO_PROP);
        }
    }

    // Scatter natural wildflowers on open lawns & lily pads on campus lakes
    #pragma omp parallel for schedule(static)
    for (int iz = 2; iz < D - 2; ++iz) {
        int wz = Z_MIN + iz;
        for (int ix = 2; ix < W - 2; ++ix) {
            int wx = X_MIN + ix;
            size_t cell = static_cast<size_t>(iz) * W + ix;
            uint32_t h = hash32(wx, wz);
            if (!std::isnan(g_lake_h[cell])) {
                int ly = (int)std::lround(g_lake_h[cell]);
                if ((h % 37) == 0 && get_vox_bid(wx, ly, wz) == ID_WATER && get_vox_bid(wx, ly + 1, wz) == ID_AIR) {
                    set_vox(wx, ly + 1, wz, ID_LILY_PAD, PRIO_VEG);
                }
            } else if (!std::isnan(g_terrain_h[cell])) {
                int ty = (int)std::lround(g_terrain_h[cell]);
                if (ty > SEA_Y + 1 && get_vox_bid(wx, ty, wz) == ID_GRASS && get_vox_bid(wx, ty + 1, wz) == ID_AIR) {
                    if ((h % 41) == 0) {
                        uint16_t pick = ID_SHORT_GRASS;
                        uint32_t r = (h >> 8) % 20;
                        if (r == 0) pick = ID_DANDELION;
                        else if (r == 1) pick = ID_POPPY;
                        else if (r == 2) pick = ID_CORNFLOWER;
                        else if (r == 3) pick = ID_DAISY;
                        else if (r == 4) pick = ID_TULIP;
                        set_vox(wx, ty + 1, wz, pick, PRIO_VEG);
                    }
                }
            }
        }
    }

    // 10. Place iconic HITWH Landmark Minecraft Signs!
    auto add_sign = [&](int wx, int wz, bool south, const char *l0, const char *l1, const char *l2, const char *l3) {
        int wy = ground_y(wx, wz, 0) + 1;
        set_vox(wx, wy, wz, south ? ID_SIGN_SOUTH : ID_SIGN_NORTH, PRIO_PROP);
        SignSpec sp;
        sp.x = wx; sp.y = wy; sp.z = wz; sp.faceSouth = south;
        sp.lines[0] = l0; sp.lines[1] = l1; sp.lines[2] = l2; sp.lines[3] = l3;
        g_signs.push_back(sp);
    };
    add_sign(0, 368, true,  "哈尔滨工业大学(威海)", "── 南校门欢迎您 ──", "正前方中轴线直通主楼", "按 M 键打开校园全图");
    add_sign(0, 226, true,  "哈尔滨工业大学校训", "规格严格", "功夫到家", "HIT · Weihai");
    add_sign(0, 90,  true,  "阳光广场", "Sunshine Plaza", "中轴线核心广场", "北望主楼 · 南望南门");
    add_sign(0, 16,  true,  "主楼 (H楼)", "哈尔滨工业大学", "威海校区地标建筑", "可步入大厅参观室内");
    add_sign(-265, -720, true, "图书馆", "HITWH Library", "椭圆幕墙与天窗中庭", "");
    add_sign(-265, 145, true,  "田径体育场", "400米标准跑道", "西侧白钢弧形看台", "");
    add_sign(-950, -160, false,"金海滩 · 小石岛湾", "黄海海滨风光", "木栈道与圆广场", "");
    add_sign(5, 745, true,  "哈工大星雕塑", "哈工大路南端地标", "向北直行即达南校门", "");
    add_sign(156, 320, true,"研学楼 (1号楼)", "科学与工业技术研究院", "东侧科研教学区", "");
    add_sign(-175, 28, true,"功学楼 (G楼)", "主楼西侧教学楼", "", "");
    add_sign(-265, 32, true,"明学楼 (M楼)", "主楼西侧教学楼", "", "");
    add_sign(-391, -790, true,"探海楼", "北校区教学科研楼", "", "");

    std::printf("[Instances] Placed trees=%u, shrubs=%u, lamps=%d, ACs=%d, bikes=%d, road_marks=%d, signs=%zu\n",
                ntrees, nshrubs, placed_lamps, placed_acs, placed_bikes, marked_blocks, g_signs.size());
}

// ======================= Minimal High-Speed NBT Writer =======================
struct NbtWriter {
    std::vector<uint8_t> buf;
    void u8(uint8_t v) { buf.push_back(v); }
    void i16(int16_t v) { buf.push_back((v >> 8) & 0xFF); buf.push_back(v & 0xFF); }
    void i32(int32_t v) {
        buf.push_back((v >> 24) & 0xFF); buf.push_back((v >> 16) & 0xFF);
        buf.push_back((v >> 8) & 0xFF);  buf.push_back(v & 0xFF);
    }
    void i64(int64_t v) {
        for (int s = 56; s >= 0; s -= 8) buf.push_back((v >> s) & 0xFF);
    }
    void str_raw(const std::string &s) {
        i16((int16_t)s.size());
        buf.insert(buf.end(), s.begin(), s.end());
    }
    void tag_hdr(uint8_t type, const std::string &name) { u8(type); str_raw(name); }
    void tag_byte(const std::string &name, int8_t v) { tag_hdr(1, name); u8((uint8_t)v); }
    void tag_int(const std::string &name, int32_t v) { tag_hdr(3, name); i32(v); }
    void tag_long(const std::string &name, int64_t v) { tag_hdr(4, name); i64(v); }
    void tag_string(const std::string &name, const std::string &v) { tag_hdr(8, name); str_raw(v); }
    void begin_compound(const std::string &name) { tag_hdr(10, name); }
    void end_compound() { u8(0); }
    void begin_list(const std::string &name, uint8_t elem_type, int32_t count) {
        tag_hdr(9, name); u8(elem_type); i32(count);
    }
    void tag_long_array(const std::string &name, const std::vector<int64_t> &arr) {
        tag_hdr(12, name); i32((int32_t)arr.size());
        for (int64_t v : arr) i64(v);
    }
};

std::string json_escape_text(const std::string &s) {
    std::string out = "{\"text\":\"";
    for (char c : s) {
        if (c == '"' || c == '\\') out.push_back('\\');
        out.push_back(c);
    }
    out += "\"}";
    return out;
}

// Build single chunk compressed NBT bytes (MC 1.21.1 DataVersion=3955)
std::vector<uint8_t> serialize_chunk(int cx, int cz, const std::vector<SignSpec> &chunk_signs) {
    NbtWriter w;
    w.buf.reserve(32768);
    w.begin_compound("");
    w.tag_int("DataVersion", DATA_VERSION);
    w.tag_int("xPos", cx);
    w.tag_int("zPos", cz);
    w.tag_int("yPos", -4);
    w.tag_string("Status", "minecraft:full");
    w.tag_long("LastUpdate", 0);
    w.tag_long("InhabitedTime", 0);
    w.tag_byte("isLightOn", 0);

    // Choose representative biome for this chunk
    int mid_wx = cx * 16 + 8, mid_wz = cz * 16 + 8;
    int ix_m = std::clamp(mid_wx - X_MIN, 0, W - 1);
    int iz_m = std::clamp(mid_wz - Z_MIN, 0, D - 1);
    float fh_m = g_terrain_h[static_cast<size_t>(iz_m) * W + ix_m];
    uint8_t tt_m = g_terrain_type[static_cast<size_t>(iz_m) * W + ix_m];
    std::string biome = "minecraft:plains";
    if (std::isnan(fh_m) || fh_m <= SEA_Y - 0.5f) biome = "minecraft:ocean";
    else if (tt_m == 2 && fh_m <= SEA_Y + 6.0f) biome = "minecraft:beach";
    else if (fh_m >= Y_OFFSET + 45.0f) biome = "minecraft:forest";

    // Compute Heightmaps (WORLD_SURFACE & MOTION_BLOCKING)
    int highest[256];
    for (int lz = 0; lz < 16; ++lz) {
        int iz = cz * 16 + lz - Z_MIN;
        for (int lx = 0; lx < 16; ++lx) {
            int ix = cx * 16 + lx - X_MIN;
            int top_y = Y_BASE - 1;
            for (int iy = H - 1; iy >= 0; --iy) {
                if ((g_vox[vox_idx(ix, iy, iz)] & 0x0FFF) != ID_AIR) {
                    top_y = Y_BASE + iy;
                    break;
                }
            }
            highest[lz * 16 + lx] = top_y + 65; // offset from min_y=-64 (+1)
        }
    }
    std::vector<int64_t> hm_longs(37, 0);
    for (int i = 0; i < 256; ++i) {
        int li = i / 7;
        int bit = (i % 7) * 9;
        hm_longs[li] |= (static_cast<int64_t>(highest[i] & 0x1FF) << bit);
    }
    w.begin_compound("Heightmaps");
    w.tag_long_array("WORLD_SURFACE", hm_longs);
    w.tag_long_array("MOTION_BLOCKING", hm_longs);
    w.end_compound();

    // Write 24 sections: sy = -4 .. 19
    w.begin_list("sections", 10, 24);
    int local_map[4096];
    std::vector<uint16_t> sec_palette;
    sec_palette.reserve(64);
    uint16_t sec_blocks[4096];

    for (int sy = -4; sy <= 19; ++sy) {
        w.tag_byte("Y", (int8_t)sy);
        int y0 = sy * 16;

        // Collect 4096 block IDs for this section
        sec_palette.clear();
        auto add_pal = [&](uint16_t bid) -> int {
            for (size_t k = 0; k < sec_palette.size(); ++k) {
                if (sec_palette[k] == bid) return (int)k;
            }
            sec_palette.push_back(bid);
            return (int)sec_palette.size() - 1;
        };

        if (y0 + 16 <= Y_BASE) {
            // Deep underground: sy=-4 has bedrock at ly=0 + deepslate; sy=-3..-1 deepslate; sy=0..1 stone; sy=2 (32..47) mixes
            if (sy == -4) {
                add_pal(ID_BEDROCK);
                add_pal(ID_DEEPSLATE);
                for (int i = 0; i < 4096; ++i) local_map[i] = (i < 256) ? 0 : 1;
            } else if (sy < 0) {
                add_pal(ID_DEEPSLATE);
            } else {
                add_pal(ID_STONE);
            }
        } else {
            for (int ly = 0; ly < 16; ++ly) {
                int wy = y0 + ly;
                if (wy < Y_BASE) {
                    int idx_stone = add_pal(ID_STONE);
                    for (int lz = 0; lz < 16; ++lz)
                        for (int lx = 0; lx < 16; ++lx)
                            local_map[(ly << 8) | (lz << 4) | lx] = idx_stone;
                } else {
                    int iy = wy - Y_BASE;
                    for (int lz = 0; lz < 16; ++lz) {
                        int iz = cz * 16 + lz - Z_MIN;
                        for (int lx = 0; lx < 16; ++lx) {
                            int ix = cx * 16 + lx - X_MIN;
                            uint16_t bid = g_vox[vox_idx(ix, iy, iz)] & 0x0FFF;
                            sec_blocks[(ly << 8) | (lz << 4) | lx] = bid;
                        }
                    }
                    for (int k = 0; k < 256; ++k) {
                        local_map[(ly << 8) | k] = add_pal(sec_blocks[(ly << 8) | k]);
                    }
                }
            }
        }

        // Write block_states
        w.begin_compound("block_states");
        w.begin_list("palette", 10, (int32_t)sec_palette.size());
        for (uint16_t bid : sec_palette) {
            const auto &pe = g_palette[bid];
            w.tag_string("Name", pe.name);
            if (!pe.props.empty()) {
                w.begin_compound("Properties");
                for (const auto &kv : pe.props) w.tag_string(kv.first, kv.second);
                w.end_compound();
            }
            w.end_compound();
        }
        if (sec_palette.size() > 1) {
            int bits = 4;
            while ((1u << bits) < sec_palette.size()) bits++;
            int per_long = 64 / bits;
            int nlongs = (4096 + per_long - 1) / per_long;
            std::vector<int64_t> data(nlongs, 0);
            uint64_t mask = (1ULL << bits) - 1;
            for (int i = 0; i < 4096; ++i) {
                int li = i / per_long;
                int shift = (i % per_long) * bits;
                data[li] |= static_cast<int64_t>((static_cast<uint64_t>(local_map[i]) & mask) << shift);
            }
            w.tag_long_array("data", data);
        }
        w.end_compound(); // block_states

        // Write biomes (single entry -> no data needed!)
        w.begin_compound("biomes");
        w.begin_list("palette", 8, 1);
        w.str_raw(biome);
        w.end_compound();

        w.end_compound(); // section
    }

    // Write block_entities (Landmark Signs!)
    w.begin_list("block_entities", 10, (int32_t)chunk_signs.size());
    for (const auto &sp : chunk_signs) {
        w.tag_string("id", "minecraft:sign");
        w.tag_int("x", sp.x);
        w.tag_int("y", sp.y);
        w.tag_int("z", sp.z);
        w.tag_byte("keepPacked", 0);
        w.tag_byte("is_waxed", 1);
        for (const char *side : {"front_text", "back_text"}) {
            w.begin_compound(side);
            w.tag_byte("has_glowing_text", 1);
            w.tag_string("color", "black");
            w.begin_list("messages", 8, 4);
            for (int i = 0; i < 4; ++i) w.str_raw(json_escape_text(sp.lines[i]));
            w.end_compound();
        }
        w.end_compound();
    }

    w.begin_list("block_ticks", 10, 0);
    w.begin_list("fluid_ticks", 10, 0);
    w.begin_compound("structures");
    w.begin_compound("starts"); w.end_compound();
    w.begin_compound("References"); w.end_compound();
    w.end_compound();

    w.end_compound(); // root

    // Zlib compress
    uLongf comp_len = compressBound(w.buf.size());
    std::vector<uint8_t> comp(comp_len);
    int zret = compress2(comp.data(), &comp_len, w.buf.data(), w.buf.size(), 4);
    if (zret != Z_OK) { std::cerr << "zlib compress2 failed!\n"; std::exit(1); }
    comp.resize(comp_len);
    return comp;
}

inline int floor_div32(int c) { return (c >= 0) ? (c >> 5) : -(((-c) + 31) >> 5); }

void write_anvil_regions(const std::string &region_dir) {
    fs::create_directories(region_dir);
    int cx_min = X_MIN >> 4, cx_max = (X_MAX >> 4) - 1;
    int cz_min = Z_MIN >> 4, cz_max = (Z_MAX >> 4) - 1;
    int rx_min = floor_div32(cx_min), rx_max = floor_div32(cx_max);
    int rz_min = floor_div32(cz_min), rz_max = floor_div32(cz_max);

    // Group signs by (cx, cz)
    std::map<std::pair<int, int>, std::vector<SignSpec>> signs_by_chunk;
    for (const auto &sp : g_signs) {
        int scx = (sp.x >= 0) ? (sp.x >> 4) : -(((-sp.x) + 15) >> 4);
        int scz = (sp.z >= 0) ? (sp.z >> 4) : -(((-sp.z) + 15) >> 4);
        signs_by_chunk[{scx, scz}].push_back(sp);
    }

    std::vector<std::pair<int, int>> regions;
    for (int rz = rz_min; rz <= rz_max; ++rz)
        for (int rx = rx_min; rx <= rx_max; ++rx)
            regions.emplace_back(rx, rz);

    uint32_t now_ts = (uint32_t)std::time(nullptr);
    std::printf("[Anvil] Writing %zu region files (%d chunks total)...\n",
                regions.size(), (cx_max - cx_min + 1) * (cz_max - cz_min + 1));

    int total_chunks = 0;
    #pragma omp parallel for schedule(dynamic) reduction(+:total_chunks)
    for (size_t ri = 0; ri < regions.size(); ++ri) {
        int rx = regions[ri].first, rz = regions[ri].second;
        std::vector<uint8_t> chunks_comp[1024];
        bool has_chunk[1024] = {false};
        int reg_cnt = 0;

        for (int lz = 0; lz < 32; ++lz) {
            int cz = (rz << 5) + lz;
            if (cz < cz_min || cz > cz_max) continue;
            for (int lx = 0; lx < 32; ++lx) {
                int cx = (rx << 5) + lx;
                if (cx < cx_min || cx > cx_max) continue;
                int idx = lx + lz * 32;
                auto it = signs_by_chunk.find({cx, cz});
                static const std::vector<SignSpec> empty_signs;
                chunks_comp[idx] = serialize_chunk(cx, cz, it != signs_by_chunk.end() ? it->second : empty_signs);
                has_chunk[idx] = true;
                reg_cnt++;
            }
        }
        if (reg_cnt == 0) continue;

        std::vector<uint8_t> header(8192, 0);
        std::vector<uint8_t> body;
        body.reserve(reg_cnt * 8192);
        uint32_t cur_sector = 2;

        for (int idx = 0; idx < 1024; ++idx) {
            if (!has_chunk[idx]) continue;
            const auto &cd = chunks_comp[idx];
            uint32_t payload_len = 1 + (uint32_t)cd.size();
            uint32_t total_len = 4 + payload_len;
            uint32_t sectors = (total_len + 4095) / 4096;

            uint32_t loc = (cur_sector << 8) | (sectors & 0xFF);
            header[idx * 4 + 0] = (loc >> 24) & 0xFF;
            header[idx * 4 + 1] = (loc >> 16) & 0xFF;
            header[idx * 4 + 2] = (loc >> 8) & 0xFF;
            header[idx * 4 + 3] = loc & 0xFF;

            int ts_off = 4096 + idx * 4;
            header[ts_off + 0] = (now_ts >> 24) & 0xFF;
            header[ts_off + 1] = (now_ts >> 16) & 0xFF;
            header[ts_off + 2] = (now_ts >> 8) & 0xFF;
            header[ts_off + 3] = now_ts & 0xFF;

            size_t bstart = body.size();
            body.resize(bstart + sectors * 4096, 0);
            body[bstart + 0] = (payload_len >> 24) & 0xFF;
            body[bstart + 1] = (payload_len >> 16) & 0xFF;
            body[bstart + 2] = (payload_len >> 8) & 0xFF;
            body[bstart + 3] = payload_len & 0xFF;
            body[bstart + 4] = 2; // zlib
            std::memcpy(&body[bstart + 5], cd.data(), cd.size());
            cur_sector += sectors;
        }

        std::string fname = region_dir + "/r." + std::to_string(rx) + "." + std::to_string(rz) + ".mca";
        std::ofstream out(fname, std::ios::binary);
        out.write(reinterpret_cast<const char*>(header.data()), header.size());
        out.write(reinterpret_cast<const char*>(body.data()), body.size());
        total_chunks += reg_cnt;
    }
    std::printf("[Anvil] Wrote %d chunks across %zu region files!\n", total_chunks, regions.size());
}

void render_topdown_ppm(const std::string &ppm_path) {
    std::printf("[Render] Generating %dx%d aerial overview map...\n", W, D);
    std::vector<uint8_t> img(static_cast<size_t>(W) * D * 3, 0);
    std::vector<int16_t> topY(static_cast<size_t>(W) * D, Y_BASE);

    #pragma omp parallel for schedule(static)
    for (int iz = 0; iz < D; ++iz) {
        for (int ix = 0; ix < W; ++ix) {
            int y_found = Y_BASE;
            uint16_t bid = ID_WATER;
            for (int iy = H - 1; iy >= 0; --iy) {
                uint16_t b = g_vox[vox_idx(ix, iy, iz)] & 0x0FFF;
                if (b != ID_AIR && b != ID_LIGHT15) {
                    y_found = Y_BASE + iy;
                    bid = b;
                    break;
                }
            }
            topY[static_cast<size_t>(iz) * W + ix] = (int16_t)y_found;
            const auto &pe = g_palette[bid];
            size_t p = (static_cast<size_t>(iz) * W + ix) * 3;
            img[p + 0] = pe.r;
            img[p + 1] = pe.g;
            img[p + 2] = pe.b;
        }
    }

    // Subtle NW hill-shading for gorgeous 3D aerial clarity!
    #pragma omp parallel for schedule(static)
    for (int iz = 1; iz < D; ++iz) {
        for (int ix = 1; ix < W; ++ix) {
            size_t c = static_cast<size_t>(iz) * W + ix;
            int dy = (topY[c] - topY[c - 1]) + (topY[c] - topY[c - W]);
            float shade = std::clamp(1.0f + dy * 0.045f, 0.68f, 1.24f);
            size_t p = c * 3;
            img[p + 0] = (uint8_t)std::clamp((int)(img[p + 0] * shade), 0, 255);
            img[p + 1] = (uint8_t)std::clamp((int)(img[p + 1] * shade), 0, 255);
            img[p + 2] = (uint8_t)std::clamp((int)(img[p + 2] * shade), 0, 255);
        }
    }

    std::ofstream out(ppm_path, std::ios::binary);
    out << "P6\n" << W << " " << D << "\n255\n";
    out.write(reinterpret_cast<const char*>(img.data()), img.size());
}

int main(int argc, char **argv) {
    if (argc < 3) {
        std::cerr << "Usage: hitwh_builder <scratch_dir> <world_save_dir>\n";
        return 1;
    }
    std::string scratch = argv[1];
    std::string save_dir = argv[2];

    double t0 = omp_get_wtime();
    load_palette(scratch + "/palette.bin");
    load_textures(scratch + "/textures.bin");
    load_materials(scratch + "/materials.bin");

    // Allocate voxel grid (~1.96 GB) + terrain heightmaps
    std::printf("[Alloc] Allocating %dx%dx%d voxel volume (%.2f GiB)...\n",
                W, H, D, (double)W * D * H * 2.0 / (1024.0 * 1024.0 * 1024.0));
    g_vox.assign(static_cast<size_t>(W) * D * H, 0);
    g_terrain_h.assign(static_cast<size_t>(W) * D, NAN);
    g_terrain_type.assign(static_cast<size_t>(W) * D, 0);
    g_lake_h.assign(static_cast<size_t>(W) * D, NAN);

    // Load campus_geometry.bin
    std::printf("[Load] Reading campus_geometry.bin...\n");
    std::ifstream gin(scratch + "/campus_geometry.bin", std::ios::binary);
    if (!gin) { std::cerr << "Cannot open campus_geometry.bin\n"; return 1; }
    uint32_t magic = 0, nbatches = 0;
    gin.read(reinterpret_cast<char*>(&magic), 4);
    gin.read(reinterpret_cast<char*>(&nbatches), 4);
    if (magic != 0x48495457) { std::cerr << "Invalid geometry magic!\n"; return 1; }

    std::vector<Batch> terrain_batches, road_batches, other_batches;
    for (uint32_t bi = 0; bi < nbatches; ++bi) {
        Batch b;
        uint32_t nv = 0, nt = 0;
        gin.read(reinterpret_cast<char*>(&b.layer), 1);
        gin.read(reinterpret_cast<char*>(&b.flags), 1);
        gin.read(reinterpret_cast<char*>(&b.matId), 2);
        gin.read(reinterpret_cast<char*>(&nv), 4);
        gin.read(reinterpret_cast<char*>(&nt), 4);
        b.verts.resize(nv);
        b.idx.resize(nt * 3);
        gin.read(reinterpret_cast<char*>(b.verts.data()), nv * sizeof(Vert));
        gin.read(reinterpret_cast<char*>(b.idx.data()), nt * 3 * sizeof(uint32_t));
        if (b.layer <= 2) terrain_batches.push_back(std::move(b));
        else if (b.layer == 4) road_batches.push_back(std::move(b));
        else other_batches.push_back(std::move(b));
    }
    gin.close();
    std::printf("[Load] Batches: terrain/water=%zu, road/plaza=%zu, bldg/interior/trim=%zu (%.1fs)\n",
                terrain_batches.size(), road_batches.size(), other_batches.size(), omp_get_wtime() - t0);

    // Pass 1: Terrain heightmap & water
    for (const auto &b : terrain_batches) {
        rasterize_terrain_2d(b, b.layer == 1, b.layer == 2);
    }
    terrain_batches.clear(); terrain_batches.shrink_to_fit();
    build_solid_terrain_and_water();
    std::printf("[Pass 1] Done (%.1fs)\n", omp_get_wtime() - t0);

    // Pass 2: Roads, plazas, courts, stadium track
    std::printf("[Pass 2] Rasterizing roads, plazas, courts, and stadium...\n");
    #pragma omp parallel for schedule(dynamic, 4)
    for (size_t i = 0; i < road_batches.size(); ++i) {
        rasterize_mesh_batch(road_batches[i]);
    }
    road_batches.clear(); road_batches.shrink_to_fit();
    std::printf("[Pass 2] Done (%.1fs)\n", omp_get_wtime() - t0);

    // Pass 3: Buildings, landmarks, interiors, outer backdrop
    std::printf("[Pass 3] Rasterizing buildings, landmarks, and walkable interiors...\n");
    #pragma omp parallel for schedule(dynamic, 16)
    for (size_t i = 0; i < other_batches.size(); ++i) {
        rasterize_mesh_batch(other_batches[i]);
    }
    other_batches.clear(); other_batches.shrink_to_fit();
    ground_building_foundations();
    std::printf("[Pass 3] Done (%.1fs)\n", omp_get_wtime() - t0);

    // Pass 4 & 5: Trees, shrubs, street lamps, ACs, bikes, cones, road markings, signs
    std::printf("[Pass 4] Placing trees, shrubs, Yuushya lamps/ACs/bikes/markings/signs...\n");
    place_instances_and_props(scratch + "/instances.bin");
    std::printf("[Pass 4] Done (%.1fs)\n", omp_get_wtime() - t0);

    // Render top-down aerial verification map
    render_topdown_ppm(scratch + "/campus_aerial.ppm");

    // Write Anvil 1.21.1 .mca region files
    write_anvil_regions(save_dir + "/region");

    // Print block usage statistics (verify Yuushya richness!)
    std::vector<uint64_t> counts(g_palette.size(), 0);
    #pragma omp parallel
    {
        std::vector<uint64_t> local(g_palette.size(), 0);
        #pragma omp for schedule(static)
        for (size_t i = 0; i < g_vox.size(); ++i) {
            local[g_vox[i] & 0x0FFF]++;
        }
        #pragma omp critical
        for (size_t k = 0; k < counts.size(); ++k) counts[k] += local[k];
    }
    uint64_t total_non_air = 0, total_yuushya = 0;
    std::vector<std::pair<uint64_t, size_t>> ranked;
    for (size_t k = 1; k < counts.size(); ++k) {
        if (counts[k] > 0) {
            total_non_air += counts[k];
            if (g_palette[k].name.rfind("yuushya:", 0) == 0) total_yuushya += counts[k];
            ranked.emplace_back(counts[k], k);
        }
    }
    std::sort(ranked.rbegin(), ranked.rend());
    std::printf("\n=== BLOCK STATS (total non-air=%llu, Yuushya blocks=%llu) ===\n",
                (unsigned long long)total_non_air, (unsigned long long)total_yuushya);
    for (size_t i = 0; i < std::min<size_t>(30, ranked.size()); ++i) {
        std::printf("  %10llu  %s\n", (unsigned long long)ranked[i].first, g_palette[ranked[i].second].name.c_str());
    }
    std::printf("=== ALL DONE in %.1fs ===\n", omp_get_wtime() - t0);
    return 0;
}
