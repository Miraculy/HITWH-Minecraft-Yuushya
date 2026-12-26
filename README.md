# 哈尔滨工业大学（威海）1.5:1 Minecraft 校园世界（Yuushya 方块小镇版）

[![License: CC BY-NC-SA 4.0](https://img.shields.io/badge/License-CC_BY--NC--SA_4.0-lightgrey.svg)](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.zh-hans)

本存档基于 [**山海之间 · 哈尔滨工业大学（威海） (`zimingz2004/hitwh-campus-film`)**](https://github.com/zimingz2004/hitwh-campus-film) 与 [**哈威奶蛙物语 (`Pakaqiu007/hitwh-milkfrog`)**](https://github.com/Pakaqiu007/hitwh-milkfrog) 的公制校园三维模型，参考公开校园资料 [**`Excapesx/hitwh-campus-materials`**](https://github.com/Excapesx/hitwh-campus-materials)，结合 **Yuushya 方块小镇（Yuushya Townscape 2.3.0）** 模组制作的 **Minecraft 1.21.1 (Fabric)** 哈尔滨工业大学（威海）校园地图存档。

自 **`v1.1.0`** 起，全图正式升级为 **1.5:1 等比例黄金建筑尺度**：室外轮廓比例 100% 精准不变形且细节更锐利，同时将室内标准层净高提升至 **4 ~ 6 格**，并完成 **外立面配色净化降噪与阳光广场/主楼前广场整平**（`v1.1.1`）。里程碑版本 **`v2.0.0` ~ `v2.0.2`** 正式完成 **全校全部 55 栋带室内建模建筑（100%）的深度精装收官**，并在 `v2.0.1` / `v2.0.2` 连续修正了全校 5,400+ 张桌椅/沙发/电脑朝向以及楼梯井护墙、2,638 扇木门门楣封口、78 处玻璃主入口齐平与 6,922 格斜墙转角缝：累计装配 **15,660 组 Yuushya 2.3.0 真 3D 语义家具与设施**（含 **453 张可实际右键入睡的学生/宾馆床铺**、**132 台公寓洗衣机/烘干机**、**32 张综合球类馆蓝面乒乓球台**、**快递驿站多规格包裹货架**与全校 **2,638 扇可开关房门**）、**7,224 处贴顶灯具与隐形补光**、**78 处玻璃正门与 267 段护墙顺滑楼梯**、**学子餐厅双排可走自动扶梯**，以及 **11 栋建筑 12 组共 500 个全暗藏式命令方块互动电梯**（原 1:1 初始版仍在 [`v1.0.0`](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/tag/v1.0.0) 保留）。

> **最新存档下载**：请前往 **[Releases (`v2.0.2`)](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/latest)** 下载 `HITWH_Campus_15x_v2.0.2_MC1.21.1_Yuushya.zip`（34 MB）及配套 1.5:1 地标包 `HITWH_Xaero_Waypoints_15x_36.zip`。

---

## 实机光影截图预览（v2.0.2 · 全校 55 栋 100% 室内精装 & 墙面完整度修复版）

> 以下均在 **Minecraft 1.21.1 + Fabric + Yuushya 2.3.0 + Sodium + Iris + Complementary Unbound r5.10.1（32 区块视距）** 环境下实机渲染拍摄。

### 阶段 3 收官新增：1–14 公寓（1F–12F 电梯与可睡觉寝室）、球类馆、快递驿站、创业园与实验室

| 十四公寓 A 栋 2F 双梯互动电梯厅（1F–12F 全暗藏） | 十四公寓 A 栋高层精装寝室（4 张可睡觉床铺 + 书桌台灯） |
| :---: | :---: |
| ![十四公寓互动电梯厅](previews/ingame_s3_dorm14a_elev.png) | ![十四公寓精装寝室](previews/ingame_s3_dorm14a_room.png) |

| 综合球类馆 1F（32 张蓝面乒乓球台 + 3D 球拍） | 快递驿站 1F（多规格纸箱包裹货架 + 三排荧光灯管） |
| :---: | :---: |
| ![综合球类馆乒乓球厅](previews/ingame_s3_ball_hall.png) | ![快递驿站包裹货架](previews/ingame_s3_express.png) |

| 创新创业园北楼 1F 路演创客厅（笔记本矩阵 + 咖啡杯） | 特种陶瓷实验室 1F（实验操作台 + 书架 + 工业吊扇） |
| :---: | :---: |
| ![创新创业园北楼创客厅](previews/ingame_s3_maker_north.png) | ![特种陶瓷实验室](previews/ingame_s3_ceramic_lab.png) |

| 拖曳水池与综合水池实验室（高棚照明 + 巨型水池倒影） |
| :---: |
| ![拖曳水池实验室](previews/ingame_s3_towing_lab.png) |

### 阶段 2 成果：教学楼群、三大食堂、蜗窝咖啡、校史馆与研学楼

| 宁学楼（N 楼）2F 东厅全暗藏互动电梯厅 | 明学楼（M 楼）2F 阶梯大教室（黑板 + 讲台 + 课桌矩阵） |
| :---: | :---: |
| ![宁学楼互动电梯厅](previews/ingame_s2_ningxue_elev.png) | ![明学楼阶梯教室](previews/ingame_s2_mingxue_class.png) |

| 功学楼（G 楼）2F 酒红大报告厅（324 软座 + 靛蓝帘） | 学子餐厅 1F 双排可走自动扶梯与主入口大厅 |
| :---: | :---: |
| ![功学楼大报告厅](previews/ingame_s2_gongxue_aud.png) | ![学子餐厅自动扶梯](previews/ingame_s2_xuezi_escalator.png) |

| 学子餐厅 1F 大理石热菜明档、叠盘与读卡器 | 蜗窝咖啡 1F 意式咖啡机吧台、咖啡席与吊灯 |
| :---: | :---: |
| ![学子餐厅热菜明档](previews/ingame_s2_xuezi_dining.png) | ![蜗窝咖啡吧台](previews/ingame_s2_wowo_cafe.png) |

| 校史馆 1F 百年展廊（玻璃文献柜 + 高清展板） | 研学楼（1 号楼）2F 北侧双梯互动电梯厅 |
| :---: | :---: |
| ![校史馆展廊](previews/ingame_s2_museum.png) | ![研学楼双梯大厅](previews/ingame_s2_yanxue_elev.png) |

### 阶段 1 旗舰室内精装（图书馆 & 主楼 H 楼）

| 图书馆 3F–5F 挑高中庭与 4 格宽中庭横梯 | 图书馆 2F 双部互动电梯厅（6 格层高） |
| :---: | :---: |
| ![1.5x 图书馆挑高中庭](previews/ingame_15x_lib_atrium.png) | ![1.5x 图书馆互动电梯厅](previews/ingame_15x_lib_elev.png) |

| 图书馆 3F 开架书库与阅览自习区（5 格净高） | 主楼 1F–2F 11 格通高大堂与暗藏电梯柱 |
| :---: | :---: |
| ![1.5x 图书馆阅览区](previews/ingame_15x_lib_reading.png) | ![1.5x 主楼通高大堂](previews/ingame_15x_main_lobby.png) |

| 主楼 4F 13 格挑高红色大礼堂（含两侧 5F 挑台） | 主楼东翼 2F 双部互动电梯厅 |
| :---: | :---: |
| ![1.5x 主楼大礼堂](previews/ingame_15x_main_auditorium.png) | ![1.5x 主楼东翼电梯厅](previews/ingame_15x_main_elev.png) |

### 室外校园全景（v1.1.1 外立面净化 + 广场整平）

| 阳光广场太阳光芒拼花地坪、圆弧柱廊与主楼全景 | 主楼（H 楼）正面、平齐横道、停车坪与弧形阶梯 |
| :---: | :---: |
| ![1.5x 阳光广场与主楼全景](previews/ingame_15x_plaza_fixed_overview.png) | ![1.5x 主楼正面与整平广场](previews/ingame_15x_plaza_fixed_closeup.png) |

| 图书馆西侧主入口正立面（净化后） | 探海楼东南 3/4 全景（净化后） |
| :---: | :---: |
| ![1.5x 图书馆西立面](previews/ingame_15x_clean_library.png) | ![1.5x 探海楼](previews/ingame_15x_clean_tanhai.png) |

| 南校门正面与研学楼穹顶（净化后） | 金海滩与小石岛湾落日 |
| :---: | :---: |
| ![1.5x 南校门正面](previews/ingame_15x_clean_south_gate.png) | ![威海海滨落日](previews/ingame_angle_coast.png) |

---

## 安装与游玩指南

### 1. 基础环境
- **Minecraft 版本**：`1.21.1`
- **加载器**：`Fabric Loader`（实测 `0.20.1`，`0.16+` 均可）
- **Java 版本**：`Java 21`（建议分配内存 `4G ~ 6G`，32 区块大视距建议 `6G`）

### 2. 安装存档与地标
1. 在 [Releases](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/latest) 下载 `HITWH_Campus_15x_v2.0.2_MC1.21.1_Yuushya.zip`。
2. 解压得到 `HITWH_Campus_15x` 文件夹，放入你的 Minecraft 实例 `saves/` 目录中。
3. 出生点位于 **南校门广场 `(0, 72, 549)`**，面朝正北中轴线直望校训石、阳光广场与主楼（H 楼）；默认创造模式、和平难度。
4. （可选）从 Release 下载 `HITWH_Xaero_Waypoints_15x_36.zip`，直接解压到实例根目录（`.minecraft/`），即可在 Xaero 小地图/大地图（按 `M` 键）里看到预置的 **36 个 1.5:1 威海校区地标传送点**。

### 3. 互动电梯与宿舍玩法（纯原版命令方块，无需额外 Mod）
- 全校 **11 栋高层与公共建筑（12 组电梯厅）** 均设有玻璃滑动门互动电梯：**图书馆（1F–5F）**、**主楼东翼（1F–5F + B1）**、**宁学楼东厅（1F–5F）**、**研学楼北/南双梯（1F–5F）**、**学子餐厅南侧客梯（1F–4F）**、**十三公寓 A/B 栋（1F–12F）**、**十四公寓 A/B/C 栋（1F–12F）** 与 **天雅苑宾馆（1F–2F）**，主楼 1F 通高大堂右侧立柱亦设有快捷选层按钮（所有命令方块完全隐藏在深石墙体内）：
  - **中间石质按钮**：弹出彩色聊天框选层菜单（高层 12 层自动 4 列排布，带铃声），点击任意楼层即可直达；
  - **两侧木质按钮**：直接一键 **▲ 上一层 / ▼ 下一层**（动作栏显示到达楼层）；
  - **宿舍/宾馆床铺**：全校 1–14 公寓、留学生公寓与天雅苑宾馆的 **453 张床铺均支持真正右键入睡跳过夜晚**。

### 4. Mod 清单

#### 必装 Mod（缺少会导致建筑/道路/室内家具方块缺失或无法进入）
| Mod | 实测版本 | 说明 |
| :--- | :--- | :--- |
| **Yuushya Townscape（方块小镇）** | `2.3.0` (`yuushya-1.21.0-fabric-2.3.0.jar`) | **核心必装**，全图 740 万+ 现代建筑幕墙、沥青道路、标线、路灯与室内家具方块 |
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

## 校园主要地标坐标（1.5:1 版 · 可直接 `/tp x y z`）

- **南校门（出生点）**：`0 72 549`
- **哈工大星雕塑（哈工大路南端）**：`8 72 1122`
- **校训石（规格严格 功夫到家）**：`0 72 340`
- **阳光广场**：`0 72 135`
- **主楼（H 楼）1F 通高大堂**：`0 82 2`（4F 大礼堂：`0 102 -50` · 东翼电梯：`68 87 -18`）
- **图书馆 2F 门厅与电梯厅**：`-415 108 -1090`（3F 挑高中庭：`-396 118 -1100`）
- **日湖 / 月湖与红顶小屋**：`98 72 195` / `-140 72 194`
- **田径体育场**：`-398 72 218`
- **探海楼**：`-586 102 -1198`
- **研学楼（1 号楼）与研究院**：`234 76 486` / `352 76 486`
- **功学楼（G 楼）/ 明学楼（M 楼）**：`-262 72 28` / `-398 72 36`
- **宁学楼（N 楼）**：`-526 96 -904`
- **学子餐厅 / 学苑餐厅 / 天雅轩餐厅**：`-398 86 -597` / `-266 88 -360` / `99 112 -728`
- **金海滩与小石岛防波堤**：`-1440 68 -240` / `-1350 74 -1290`
- **十四公寓 A 栋（2F 互动电梯厅 / 12F 精装寝室）**：`276 142 -800` / `254 191 -811`
- **综合球类馆（1F 乒乓球厅）**：`-268 108 -918`
- **快递驿站（1F 包裹货架区）**：`-291 90 -575`
- **创新创业园北楼（1F 路演创客厅）**：`-905 78 -616`
- **特种陶瓷实验室 / 拖曳水池实验室**：`-205 90 -385` / `240 77 312`

---

## 鸣谢（Acknowledgements）

本存档的校园地形、建筑还原与 Minecraft 实机渲染离不开以下上游项目与创作者的贡献，在此致以诚挚感谢：

### 上游校园模型与参考资料
- [**山海之间 · 哈尔滨工业大学（威海） — `zimingz2004/hitwh-campus-film`**](https://github.com/zimingz2004/hitwh-campus-film)：哈工大（威海）三维校园重建基础场景原项目（奶蛙物语的校园场景上游），为全校地形、建筑群与海岸地貌奠定了核心模型基础。
- [**哈威奶蛙物语 (HITWH MilkFrog) — `Pakaqiu007/hitwh-milkfrog`**](https://github.com/Pakaqiu007/hitwh-milkfrog)：基于 `hitwh-campus-film` 打造的哈工大（威海）3D 开放世界校园漫游游戏，提供直接用于本存档构建的校园模型、精确卫星配准参数、室内分区及陈设数据。
- [**`Excapesx/hitwh-campus-materials`**](https://github.com/Excapesx/hitwh-campus-materials)：提供校园平面参考图、卫星配准资料与实景照片，用于建筑外立面色彩、地标细节与校园布局核对。
- **地理与地形底图数据**：地图数据 © [OpenStreetMap 贡献者](https://www.openstreetmap.org/copyright)；地形数据包含经处理的 Copernicus DEM (2021) 数据（© DLR e.V. 2010–2014 & © Airbus Defence and Space GmbH 2014–2018，由欧盟与欧空局基于 COPERNICUS 提供）。

### Minecraft 模组与开源生态
- **Yuushya 方块小镇（Yuushya Townscape & Modelling）**：[官网](https://yuushya.com/townscape/) · [源码仓库](https://gitee.com/yuushyatownscape/yuushya-townscape) · [MCMOD 百科](https://www.mcmod.cn/class/4656.html) — 提供丰富的现代建筑、道路标线、路灯与室内外精细方块。
- **Fabric 与前置库**：[`FabricMC/fabric`](https://github.com/FabricMC/fabric)（Fabric API）、[`architectury/architectury-api`](https://github.com/architectury/architectury-api)（Architectury API）。
- **渲染、连接纹理与性能优化**：[`CaffeineMC/sodium`](https://github.com/CaffeineMC/sodium)（Sodium）、[`CaffeineMC/lithium-fabric`](https://github.com/CaffeineMC/lithium-fabric)（Lithium）、[`IrisShaders/Iris`](https://github.com/IrisShaders/Iris)（Iris Shaders）、[`PepperCode1/Continuity`](https://github.com/PepperCode1/Continuity)（Continuity）、[`malte0811/FerriteCore`](https://github.com/malte0811/FerriteCore)（FerriteCore）。
- **校园地图导航与光影展示**：[Xaero's Minimap](https://www.curseforge.com/minecraft/mc-mods/xaeros-minimap) & [Xaero's World Map](https://www.curseforge.com/minecraft/mc-mods/xaeros-world-map)，以及用于实机预览图渲染的 Complementary Unbound 光影包。

---

## 许可协议（License）

本仓库**仅包含 Minecraft 地图存档、路径点与实机预览图**，采用 [**知识共享 署名-非商业性使用-相同方式共享 4.0 国际许可协议（CC BY-NC-SA 4.0）**](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.zh-hans) 发布，完整协议条款见 [LICENSE](LICENSE)：

- **署名（BY）**：转载、分享或二次创作时请注明本仓库及上游项目出处；
- **非商业性使用（NC）**：严禁将本存档用于任何商业用途或付费倒卖；
- **相同方式共享（SA）**：基于本存档进行修改、扩建并重新发布时，须继续采用相同的 CC BY-NC-SA 4.0 协议共享。

> **第三方版权声明**：上述 CC BY-NC-SA 4.0 协议仅适用于本仓库发布的 Minecraft 地图存档与预览图；上游三维校园模型（`hitwh-campus-film`、`hitwh-milkfrog`）、校园参考资料（`hitwh-campus-materials`）、地形底图数据（OpenStreetMap、Copernicus DEM）以及 Yuushya 等第三方 Minecraft 模组/光影包的版权均归其各自原作者所有。
