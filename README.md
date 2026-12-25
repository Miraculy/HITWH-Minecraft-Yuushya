# 哈尔滨工业大学（威海）1:1 Minecraft 校园世界（Yuushya 方块小镇版）

基于 [**哈威奶蛙物语 (`Pakaqiu007/hitwh-milkfrog`)**](https://github.com/Pakaqiu007/hitwh-milkfrog) 提供的 1:1 公制校园 3D 模型与卫星配准参数，参考公开校园资料 [**`Excapesx/hitwh-campus-materials`**](https://github.com/Excapesx/hitwh-campus-materials)，结合 **Yuushya 方块小镇（Yuushya Townscape 2.3.0）** 模组构建的 **Minecraft 1.21.1 (Fabric)** 哈尔滨工业大学（威海）1:1 校园存档与生成工具链。

> **地图存档下载**：请直接前往本仓库右侧 **[Releases (`v1.0.0`)](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/latest)** 下载 `HITWH_Campus_MC1.21.1_Yuushya.zip`（29.0 MB）。

---

## 实机光影截图预览

> 以下均在 **Minecraft 1.21.1 + Fabric + Yuushya 2.3.0 + Sodium + Iris + Complementary Unbound r5.10.1（32 区块视距）** 环境下实机渲染拍摄。

| 主楼（H 楼）与阳光广场全景 | 南校门正面与研学楼穹顶 |
| :---: | :---: |
| ![主楼与阳光广场](previews/ingame_complementary_32c.png) | ![南校门正面](previews/ingame_angle_south_gate.png) |

| 田径体育场与明学楼俯瞰 | 图书馆西侧主入口正立面 |
| :---: | :---: |
| ![田径体育场](previews/ingame_angle_stadium.png) | ![图书馆西侧](previews/ingame_lib_west.png) |

| 探海楼（北校区） | 金海滩与小石岛湾落日 |
| :---: | :---: |
| ![探海楼](previews/ingame_tanhai.png) | ![威海海滨落日](previews/ingame_angle_coast.png) |

---

## 安装与游玩指南

### 1. 基础环境
- **Minecraft 版本**：`1.21.1`
- **加载器**：`Fabric Loader`（实测 `0.20.1`，`0.16+` 均可）
- **Java 版本**：`Java 21`（建议分配内存 `4G ~ 6G`，32 区块大视距建议 `6G`）

### 2. 安装存档
1. 在 [Releases](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/latest) 下载 `HITWH_Campus_MC1.21.1_Yuushya.zip`。
2. 解压得到 `HITWH_Campus` 文件夹，放入你的 Minecraft 实例 `saves/` 目录中。
3. 出生点位于 **南校门广场 `(0, 69, 366)`**，面朝正北中轴线直望校训石、阳光广场与主楼（H 楼）；默认创造模式、和平难度。
4. （可选）从 Release 下载 `mw$default_1.txt`，放到实例的 `xaero/minimap/HITWH_Campus/dim%0/` 目录中，即可在 Xaero 小地图/大地图里看到预置的 **36 个威海校区地标传送点**。

### 3. Mod 清单

#### 必装 Mod（缺少会导致建筑/道路方块缺失或无法进入）
| Mod | 实测版本 | 说明 |
| :--- | :--- | :--- |
| **Yuushya Townscape（方块小镇）** | `2.3.0` (`yuushya-1.21.0-fabric-2.3.0.jar`) | **核心必装**，全图 300 万+ 现代建筑幕墙、沥青道路、标线、校门、路灯、装饰方块 |
| **Architectury API** | `13.0.12` (`architectury-13.0.12-fabric.jar`) | Yuushya 必装前置 |
| **Fabric API** | `0.116.19+1.21.1` (`fabric-api-0.116.19+1.21.1.jar`) | Fabric 必装前置 |

#### 强烈推荐 Mod（连接材质 / 高帧率 / 光影 / 校园导航）
| Mod | 实测版本 | 说明 |
| :--- | :--- | :--- |
| **Yuushya Modelling** | `2.2.0` | 方块小镇配套微调建模模组 |
| **Continuity** | `3.0.0+1.21` | 连接纹理（CTM）与玻璃无缝拼接 |
| **Sodium** | `0.6.13+mc1.21.1` | 渲染引擎加速，大视距流畅游览全校区 |
| **Iris Shaders** | `1.8.8+mc1.21.1` | 光影加载器（推荐搭配 `Complementary Unbound`） |
| **Lithium** | `0.15.4+mc1.21.1` | 逻辑与区块加载优化 |
| **FerriteCore** | `7.0.3` | 降低大视距与多方块模型内存占用 |
| **Xaero's Minimap** | `26.6.0` | 小地图与 36 个校园地标路径点 |
| **Xaero's World Map** | `1.47.0` | 全屏航拍大地图（按 `M` 键查看整座校区） |

#### 推荐开启的内置资源包
进入游戏「选项 → 资源包」，确保启用以下内置包以获得完整的连接材质效果：
- `continuity:default`
- `continuity:glass_pane_culling_fix`
- `yuushya:ctm_support`
- `yuushya:mcpatcher_feature`

---

## 校园主要地标坐标（可直接 `/tp x y z`）

- **南校门（出生点）**：`0 69 366`
- **哈工大星雕塑（哈工大路南端）**：`5 69 748`
- **校训石（规格严格 功夫到家）**：`0 69 227`
- **阳光广场**：`0 69 90`
- **主楼（H 楼）**：`0 69 16`
- **日湖 / 月湖与红顶小屋**：`65 69 130` / `-93 69 129`
- **田径体育场**：`-265 69 145`
- **图书馆**：`-265 93 -727`
- **探海楼**：`-391 89 -799`
- **研学楼（1 号楼）与研究院**：`156 71 324` / `235 71 324`
- **功学楼（G 楼）/ 明学楼（M 楼）**：`-175 69 19` / `-265 69 24`
- **宁学楼（N 楼）**：`-351 85 -603`
- **学子餐厅 / 学苑餐厅 / 天雅轩餐厅**：`-265 78 -398` / `-177 79 -240` / `66 95 -485`
- **金海滩与小石岛防波堤**：`-960 66 -160` / `-900 70 -860`
- **十四公寓（高区坡地）**：`160 110 -535`

---

## 生成脚本说明

- `scripts/extract_calibrated_campus.mjs`：解包离线 1:1 校园 glTF 并执行卫星配准与坡地校准
- `scripts/prepare_palette_and_textures.py`：解析 Yuushya 2.3.0 已注册方块状态与贴图色彩，构建合法校验的方块色板
- `scripts/pack_instances_and_materials.py`：打包树木、灌木、路灯、空调外机、单车、锥桶、路网中心线与 36 处地标
- `scripts/hitwh_builder.cpp`：C++17 OpenMP 多线程体素化、建筑精修与 Minecraft 1.21.1 Anvil `.mca` 世界生成器
- `scripts/finalize_world_and_config.py`：生成 `level.dat`、存档图标、`options.txt` 与 Xaero 地标配置
- `scripts/install_xmcl_modpack.py`：XMCL 的 Java 21、Minecraft 1.21.1 + Fabric 整合包自动配置脚本

---

## 鸣谢（Acknowledgements）

本项目的校园地形、建筑还原与 Minecraft 实机渲染离不开以下开源项目与创作者的贡献，在此致以诚挚感谢：

### 校园模型与参考资料
- [**哈威奶蛙物语 (HITWH MilkFrog) — `Pakaqiu007/hitwh-milkfrog`**](https://github.com/Pakaqiu007/hitwh-milkfrog)：提供哈工大（威海）1:1 3D 开放世界校园模型、精确卫星配准参数、建筑/道路/景观实例及室内空间数据，是本世界生成的核心数据来源。
- [**`Excapesx/hitwh-campus-materials`**](https://github.com/Excapesx/hitwh-campus-materials)：提供校园平面参考图、卫星配准资料与实景照片，用于建筑外立面色彩、地标细节与校园布局核对。

### Minecraft 模组与开源生态
- **Yuushya 方块小镇（Yuushya Townscape & Modelling）**：[官网](https://yuushya.com/townscape/) · [源码仓库](https://gitee.com/yuushyatownscape/yuushya-townscape) · [MCMOD 百科](https://www.mcmod.cn/class/4656.html) — 提供丰富的现代建筑、道路标线、路灯与室内外精细方块。
- **Fabric 与前置库**：[`FabricMC/fabric`](https://github.com/FabricMC/fabric)（Fabric API）、[`architectury/architectury-api`](https://github.com/architectury/architectury-api)（Architectury API）。
- **渲染、连接纹理与性能优化**：[`CaffeineMC/sodium`](https://github.com/CaffeineMC/sodium)（Sodium）、[`CaffeineMC/lithium-fabric`](https://github.com/CaffeineMC/lithium-fabric)（Lithium）、[`IrisShaders/Iris`](https://github.com/IrisShaders/Iris)（Iris Shaders）、[`PepperCode1/Continuity`](https://github.com/PepperCode1/Continuity)（Continuity）、[`malte0811/FerriteCore`](https://github.com/malte0811/FerriteCore)（FerriteCore）。
- **校园地图导航与光影展示**：[Xaero's Minimap](https://www.curseforge.com/minecraft/mc-mods/xaeros-minimap) & [Xaero's World Map](https://www.curseforge.com/minecraft/mc-mods/xaeros-world-map)，以及用于实机预览图渲染的 Complementary Unbound 光影包。
