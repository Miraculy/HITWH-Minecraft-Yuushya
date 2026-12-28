<div align="center">

# 哈尔滨工业大学（威海）1.5:1 Minecraft 校园世界

**山海之间 · Yuushya 方块小镇实景复刻版**

<p align="center"><img src="https://img.shields.io/badge/Minecraft-1.21.1-52A535?style=flat-square&logo=minecraft&logoColor=white" style="display:inline-block;margin:2px;" /> <img src="https://img.shields.io/badge/Loader-Fabric_0.20.1-DBD0B4?style=flat-square" style="display:inline-block;margin:2px;" /> <img src="https://img.shields.io/badge/Mod-Yuushya_2.3.0-3B82F6?style=flat-square" style="display:inline-block;margin:2px;" /> <img src="https://img.shields.io/badge/Scale-1.5%3A1_Full_Campus-F59E0B?style=flat-square" style="display:inline-block;margin:2px;" /> <a href="https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/tag/v2.9.0" style="display:inline-block;margin:2px;"><img src="https://img.shields.io/badge/Release-v2.9.0-10B981?style=flat-square" style="display:inline-block;" /></a> <a href="https://creativecommons.org/licenses/by-nc-sa/4.0/deed.zh-hans" style="display:inline-block;margin:2px;"><img src="https://img.shields.io/badge/License-CC_BY--NC--SA_4.0-64748B?style=flat-square" style="display:inline-block;" /></a></p>

[快速下载](#download) · [校园生活游览指南](previews/campus-life/README.md) · [全校航拍](#aerial) · [校园风光](#exterior) · [室内精装](#interior) · [安装指南](#install) · [地标传送](#teleport) · [鸣谢](#acknowledgements)

<br/>

<img src="previews/aerial_dh_campus_hero.jpg" alt="哈尔滨工业大学（威海）1.5:1 东南中轴线实机航拍全景" width="100%" />

<sub>实机航拍（东南中轴线视角）：研究院穹顶 → 南校门 → 校训石 → 日月湖与阳光广场 → 主楼 H 塔尖 → 体育场与图书馆 → 金海滩与黄海</sub>

</div>

---

<a id="overview"></a>

## 项目简介

本存档基于 [**山海之间 · 哈尔滨工业大学（威海）(`zimingz2004/hitwh-campus-film`)**](https://github.com/zimingz2004/hitwh-campus-film) 与 [**哈威奶蛙物语 (`Pakaqiu007/hitwh-milkfrog`)**](https://github.com/Pakaqiu007/hitwh-milkfrog) 的公制校园三维模型，参考公开校园资料 [**`Excapesx/hitwh-campus-materials`**](https://github.com/Excapesx/hitwh-campus-materials)，结合 **Yuushya 方块小镇（Yuushya Townscape 2.3.0）** 模组制作的 **Minecraft 1.21.1 (Fabric)** 哈尔滨工业大学（威海）校园地图存档。

本地图以 **1.5:1** 比例还原整座校园与山海地貌：你可以从南校门出发，穿过校训石、日月湖与阳光广场直抵主楼，自由探索图书馆、教学楼、食堂、实验室与高层公寓，也可以沿海岸漫步金海滩与小石岛防波堤。原 1:1 版本保留在 [v1.0.0](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/tag/v1.0.0)。

| 地图规模 | 比例与真实地形 | 建筑与可玩交互 | 自动质检与版本 |
| :---: | :---: | :---: | :---: |
| **`2,736 × 2,880` 格**<br/>`30,780` 个预生成区块（`49` 个区域文件） | **`1.5:1` 空间尺度**<br/>海平面 `Y=63` → 十四公寓 `Y=145` → 远遥山雷达峰 `Y=241` | **`55` 栋全校室内精装 · `8` 座官方校门**<br/>`12` 组暗藏互动电梯 · `767` 张可睡床铺 | **`v2.9.0`（30.0 MiB）**<br/>[全图检查记录](previews/campus-life/checks.json) |

<a id="download"></a>

> [!TIP]
> **[下载 v2.9.0 · 老宿舍与天雅苑宾馆客房精装版](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/tag/v2.9.0)**　[室内游览指南与 17 张实拍](previews/campus-life/README.md)
>
> - **[地图存档](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/download/v2.9.0/HITWH_Campus_15x_v2.9.0_MC1.21.1_Yuushya.zip)**（30.0 MiB）解压至实例的 `saves/` 目录，保留 `HITWHCampusLife` 文件夹名。
> - **[Fabric 整合包](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/download/v2.9.0/HITWH_Campus_Modpack_MC1.21.1_Fabric_v2.9.0.mrpack)**（15 KiB）新玩家可用它安装模组和光影，地图需另行下载。
> - **[Xaero 的 36 个地标](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/download/v2.9.0/HITWH_Xaero_Waypoints_15x_v2.9.0.zip)**（可选）解压至实例根目录，与本版世界目录配套。
>
> **升级前请备份旧世界。** 本版继续使用 `HITWHCampusLife` 目录。请将旧目录移出 `saves/` 后再解压，避免新旧区块混用。

<details>
<summary>查看 v2.0.4 至 v2.9.0 更新亮点</summary>

- **v2.9.0 · 老宿舍与天雅苑宾馆客房精装版**　严格基于 `v2.8.2` 对全校 11 栋老宿舍（`45` 床）与天雅苑宾馆（`9` 床）实施房间级重做与动线修复（全图 `30,780` 区块中 `30,748` 区块二进制零改动，仅精准改 `32` 个室内区块、`3,868` 格方块，调用 `51` 种 Yuushya 模型、调优 `184` 处灯光，100% 完整保留围墙与主楼 26 辆 3D 车阵）：
  - **11 栋老宿舍（45 床）独立房间化**：新建 `40` 间带暖木护墙板、顶部高窗与单/双开橡木高门的独立寝室 + `5` 间尽头房，补装 `6` 扇门槛门与 `7` 处楼梯平台，调位九公寓 `B08` 内移 2 格保留外立面；彻底解决一公寓床位紧贴公桌、十二公寓 `9` 床与八/九/十公寓阻断不可达问题；
  - **天雅苑宾馆（9 床）精品客房化**：彻底消除原 1F–2F 电梯厅敞开摆床与露马桶问题，新建 `4` 间双床房 + `1` 间南窗单人套间（含落地窗电视沙发休闲角）+ `2` 间独立盥洗室，配分体空调、深胡桃木护墙、共享暖光床头灯与独立书桌，并修复楼梯转角（上下行各 `401` 步碰撞箱采样通过）；
  - **全量步行 + 实机睡眠 + 6/6 QA 验证**：`54/54` 床位与 `50/50` 书桌椅从同层楼梯平台可达（床侧可达由 `40/54` 提至 **`54/54`**，每床 ≥ `2` 起身格，原 32 层 `126` 床/`744` 门 `0` 回归）；独立 Minecraft 1.21.1 客户端实机入睡/醒来测试 **`54/54` 全部通过**；全部 **6/6 套全图 QA 全绿**（`chunks=30780`, `beds=767`, `floating=0`, `low_stairs=0`, `beach_route_438=0 blocked`）。

- **v2.8.2 · 主楼广场全 3D 车阵升级版**　全量清空并原位替换主楼正前及东西翼广场残留的全部 **11 辆方块拼装车**（上层草坪前 6 辆 + 中层白石平台 3 辆 + 东西两侧路边 2 辆，并将上层 6 处车位收齐为 5 格深规整方砖槽、零擦草坡，完整保留中央石雕基座），实现主楼前三排共 **26 辆** 100% Yuushya 3D 轿车覆盖；全部 **6/6 套 QA 校验通过**（`chunks=30780`, `floating=0`, `low_stairs=0`, `G1–G4=4/4`）。

- **v2.8.1 · 室外勘误热修复与全图质检同步版**　在 `v2.8.0` 上执行最小化精准室外勘误（仅变动 `10` 格方块与 `2` 处展示实体，零干扰室内结构）：精确撤回 `v2.7.0` 错位的 **7 处消防栓**（田径场跑道白线、南门立柱顶、主楼两侧车顶×2、主楼北挡土墙下半砖×2、研学楼平台）与主楼北压在排水篦子上的交通标志杆 `T03`（3 格），保留下方所有原有设施；彻底撤除悬空 13 格的学苑餐厅金字 `S09`（全图 UUID 归零）；将宁学楼铭牌 `S07` 跨区块清旧并居中贴墙移至 10 格宽实墙挑台中央；同步加固 `outdoor_real_details.py` 11 项防复发护栏并将 [checks.json](previews/campus-life/checks.json) 同步更新至 `v2.8.1` 实测数据（全部 **6/6 套 QA 通过**）。

- **v2.8.0 · 真实校园围墙体系、八座官方校门精修与通海步道保护版**　严格对照哈工大（威海）官方校园地图、实景门墙照片与路侧人行道数据，在纯净 `v2.7.0` 上新增/精修 **`+19,838` 格**方块（跨 `379` 区块、新增 `11` 块户外 3D 门牌，全部 **6/6 套 QA 校验 100% 通过**）：
  - **10 段零穿模真实校园围墙（`5,381` 唯一列 / `608` 座石柱 / `0` 重复 / `0` 占人行道）**：
    - **样式 I · 暖砂岩基座 + 米白方柱 + Yuushya 欧式尖顶铁艺（`tall_classical_fence`）**：完整围合南门东西双翼、全部桃苑（10–21 号）与柳苑（C/B/A/D 栋）、中西部（七公寓与校外高层零穿模穿行）、双创园西/北侧、科苑环路与福山路西沿（全段人行道外侧草地贴边收口，彻底无压路断口与 1–2 格残段）；
    - **样式 II · 轻量化山地/观海低护栏（`road_fence`）**：沿环海路东侧真实校界（`W3a/W3b`）与高区公寓东坡（`E2b`）顺坡贴地延伸，完整保留山海观感；北侧自然山林保持原生态不建人工墙；
  - **8 座官方校门实景精修与人行道 100% 保护**：
    - **① 南门（南校门）**：东西弧廊消除 4 色花砖杂色，升级暖砂岩/奶油灰/白石英檐口 + 欧式铁艺 + 外侧修剪杜鹃绿篱；
    - **② 小东门（福山路东南角 `⊘`）**：落位福山路真实东南界，配默认闭合、可右键推开的交互式双开小门与人行接入踏步；
    - **③ 东（南）门（槐云路）**：彻底修复原 `gateIron` 实心黑墙硬伤，换装单层齐整欧式铁艺并重建暖米石校名花台与 3D 红色「哈尔滨工业大学」立体校名及夜间洗墙照明；
    - **④ 西（南）门（德州中街 / 柳苑 C 栋口）**：新建 5 格宽暖米石主门翼、道闸与退离人行道的对称副柱，无缝接入 `S-W` 与 `W1a` 围墙；
    - **⑤ 小西（南）门（柳苑 A/D 栋口）**：退离斜街人行道草地建双端柱与门牌，无缝衔接 `W1a`；
    - **⑥ 双创小西门（通海口）**：双柱均退至人行道外草地并与 `W1b`/`W2` 无缝接墙，**100% 保护双侧人行道与 438 格直通金海滩的标志性通海路线**；
    - **⑦ （西）北门（宁学楼旁）**：清除门房 57 块黄色金块杂色与黑墙硬伤，3D 红字「哈尔滨工业大学 / HIT WEIHAI · NORTH GATE」0.08 格紧贴西侧实墙（严格区分更北侧的「西北门待建」不凭空建设）；
    - **⑧ 探海楼小门（环海路东 `⊘`）**：落位环海路东侧校界，补齐 3 格宽石板步道直连探海楼并配默认闭合可交互双开小门。
  - **专项 6/6 自动质检**：原有 5 套全图 QA（`chunks=30780`, `beds=767`, `furn=61272`, `floating=0`, `low_stairs=0`, `signs=612`）+ 新增第 6 套 `verify_v28` 专项校验（G1–G4 同侧人行道连通 4/4 通过、19 格人行道 0 占用、438 格通海路线 0 阻断、12 块户外门牌全宽 0.03–0.45 格贴墙且 0 重复 UUID）。

- **v2.7.0 · 室内收官 · 实景微改 · 初夏植被自然化与全校夜景版**　严格坚持「室内高辨识度收官 + 室外零臆造（完全忠于真实校园布局与原树位）」，在纯净 `v2.6.0` 上新增/精修 **`+51,659` 格**方块（跨 `920` 区块、新增 `50` 个展示实体、调用 `57` 种 Yuushya 模型）：
  - **室内最后 4 处高辨识度亮点**：拖曳水池 175m 槽道建成**黄色跨池工业移动桁架拖车**（双侧钢轨、每隔 10 格米制标尺、中央透视槽双人中控台与水面破浪 3D 船模）；校史馆南北无柱展厅新增「龙江二号卫星」与「长征火箭 + 天和空间站」3D 微缩展台；大活 3F 西南翼增设独立摄影社无影白幕棚与环形补光灯；主楼 4F 大礼堂后方新增独立灯光音响控制台；明学/博学/安学/教学 D 楼补齐 `182` 台吊扇/落地扇、`24` 处窗下暖气片与门牌；老宿舍补充 `109` 件游戏（PS4/Switch）/音乐（吉他/黑胶）/运动（滑板/哑铃）/新生行李人物化彩蛋；
  - **室外零臆造实景微改**：将主楼阳光广场前/中两排 **15 辆**与东南大道 **4 辆**老式方块拼装车原位清空并替换为 **Yuushya 3D 轿车**（全校共 **21 辆**），补齐 `18` 座路缘消防栓、`6` 座校园交通标志杆（人行横道/禁止鸣笛/减速让车/停车场）、老建筑外墙角 `42` 格竖向雨落水管，以及 `12` 座核心地标外墙居中铭牌（统一调整至室外 `view_range=3.5` 远距清晰可见，图书馆西正门门楣增设暖光洗亮）；
  - **初夏植被原位自然化**：严守全校原有树干点位不变，分区域重塑 **`509` 棵**多团簇初夏乔木/银杏/樱花/松柏树冠并补入 **`159` 丛**林下灌木（全程防穿墙护栏 **`0` 树叶侵屋**），主楼北环路与学苑餐厅石砌挡土墙垂挂 **`184` 处爬山虎**与墙脚灌木；
  - **全校夜景亮化体系**：主楼 H 塔尖/南柱廊、图书馆环形鼓筒、研学楼玻璃穹顶与探海楼顶冠柔和洗墙亮化（`220` 光点），高区公寓 `336` 处冷暖明暗交错窗景，田径场与篮网球场新建 **`11` 座高杆夜间照明塔**，月湖岸边低亮度水光倒影；全图 5 套自动化校验 100% 通过（`chunks=30780`, `beds=767`, `furn=61272`, `floating=0`, `low_stairs=0`, `signs=601`）。

- **v2.6.0 · 全校 55 栋建筑室内精装竣工版**　在零改动室外景观的前提下，新增 **`+16,638` 格**室内精装方块（跨 `529` 区块、调用 **`163` 种** Yuushya 2.3.0 模型）、**`+206` 张**可睡床铺（全图总计 **`767` 张**）与 **`+145` 个**展示实体（铭牌/导视牌/3D 模型，全图室内标牌 `572` 个），一次性补齐此前全部未细化空间：
  - **6 栋空壳建筑 + 3 处重点楼层**：月湖小屋茶歇吧台与打盹橘猫、西区咖啡茶双厅、十二公寓浴室（洗漱台/镜子/毛巾/浴帘淋浴间/齐平地面排水篦子）、十四公寓北裙房（惠民超市货架/饮料柜/图文快印/果茶吧）、创创园 1F 联合办公大堂与 2F 研讨室/孵化间、天雅苑宾馆 1F 总台与标准套房、图书馆 1F 24H 书吧与 5F 考研静音自习大厅、研学楼 4F 学术报告厅与 5F 院士工作站、健身房 1F 跑步机/前台与 2F 瑜伽操房、服务区 2F 校园书店商业廊；
  - **旗舰科研、文体与教学办公楼**：探海楼全 4 层主题改造（1F 4 层挑高海洋中庭巨型生态鱼缸 + 科考船 R/V HITWH 与深海潜器微缩模型 + 水文湿实验室、2F 深海珊瑚标本馆、3F 五联监测大屏海洋观测控制中心、4F 海景教授沙龙）、大活 2F 圆形玻璃中庭学生沙龙 / 3F 舞蹈排练厅 / 4F 黑匣子小剧场、主楼 2F/3F/5F 东西翼荣誉长廊与会议室、宁学楼 3 间专业特色教室（计算机实训室/语音室/制图室）、6 栋教学楼按年代区分窗帘百叶窗与教学 D 楼 3F 教师休息室、范学楼 1F 接待大堂与 2F 学院会议室；
  - **工科实验室、全校 18 栋宿舍与跨建筑公区 4 大细节**：轮机实验室船用柴油主机管线机组与中控台、拖曳水池 3D 船模维护工作台与观测台、高区 5 栋 1F 宿管值班大厅/信报箱/自习角、13 栋老宿舍 1F 宿管室/扩充学生寝室/62 处公共水房、**18/18 教学与公共建筑公共卫生间全覆盖**、**58 块楼层导视牌**、全校走廊灭火器（`101`）/安全出口牌（`106`）/墙挂与吸顶监控（`104`）/3D 自动售货机（修复 `pos=middle` 全量 3D 渲染）/公告栏海报与宿舍阳台 **108 根连杆晾衣架 + 104 组晾晒衣物**；全图 5 套自动化校验 100% 通过。

- **v2.5.0 · 专题室内精装与实验室实景**　在严格保持 `v2.4.0` 全部真实室外建筑与园路零改动的基础上，新增 `9,958` 格室内外精细升级：主楼 1F 行政大堂与 4F 大礼堂红绒舞台/钢琴/校训金字、功学楼《工大讲坛》、车辆实验室 3 辆 3D 汽车与举升架工位、轮机实验室铜质五叶螺旋桨展品、特种陶瓷实验室双发光烧结炉、拖曳水池实验室内地坪铺装、大活音乐排练室与绘画工作室、校史馆微缩沙盘、图书馆 2F 读者服务/自助借还/座位预约、蜗窝咖啡吧台、服务区便利店收银台、球类馆与健身房细节及创新创业路演厅；全校 66 组黑板配齐课程板书/挂钟/音箱、42 栋建筑桌面布置生活学习摆件、食堂 1,649 把餐椅分区换色、室内补光 525 处；室外严格仅在原有实景点位原位替换 155 台 3D 空调外机与 171 根混凝土路灯杆，全图 5 套自动校验全绿通过。

- **v2.4.0 · 校园幕墙、瓦顶与街景**　主楼、大学生活动中心、探海楼、校史馆和图书馆西入口换上分色窗框。校史馆、月湖小屋和大学生活动中心更新瓦顶，四处挡土墙改用分层石砌饰面。南校门与主楼桥下增加斑马线，沿路可见花簇、落叶和入口盆栽。
- **v2.3.0 · Yuushya 精装质感与透明球场**　利用 Yuushya 方块小镇 2.3.0 专属建筑与生活细节方块完成全校第一批室外视觉升级：主楼北连桥 `2×4` 巨柱与 5F–6F 壁柱升级为带柱础/凹槽/柱头的雕花大理石柱（`chiseled_vertical_marble`），丁香园望海亭 8 柱升级为细圆大理石柱（`column_smooth_marble`），5 处室外大台阶（562 格）换装现代花岗岩石阶（`stairs_smooth_stonetile/dark_stonetile/marble`）并为图书馆大台阶配备 4 道斜向金属扶手；全校室外复古铁灯（4 盏）、工大时刻草坪矮灯（64 盏）与蓝杆现代灯（9 盏）全面升级为 Yuushya 真实灯具模型；**15 片篮球场**全面换装 **30 副真 3D 透明篮板篮球架**（`basketball_hoop_head`），**15 片篮球场 + 13 片网球场**原有 `1,092` 列（`7,351` 格）实心锈蚀铁皮围墙全面替换为通透金属铁丝网 + 239 根墨绿钢管立柱与顶部横梁，**13 片网球场**实心白混凝土球网墙同步升级为齐腰高透明编织球网与 26 根深黑网柱；并在图书馆架空通廊、学苑广场、主楼北环路等 1:1 增添蓝色校园单车/停车架、双联分类垃圾桶、路锥、户外长椅与齐平嵌入路面的雨水篦子；同步修复 `mountain_and_bridge.py` 达到严格 0 差异幂等性，全图 4 套校验全绿通过。

- **v2.2.0 · 校园生活**　重新布置 171 间寝室和三处餐厅的 8 个楼层，增加洗衣区、靠窗卡座、分色档口和宴席桌。打通主楼三楼电梯通往北连桥的路线，保留 v2.1.1 的山地和园路。
- **v2.1.1 · 热修复**　修复 `v2.1.0` 中工大时刻花钟与望海园之间中央山坡地形异常——彻底还原 `25,477` 列原有弧形石砖园路与平整坡面（消除全部 739 处路面下陷沟槽与重复叠高的发光锯齿护栏），改为严格沿真实弧形园路外缘布置 64 盏幂等不叠高的低矮暖光草坪柱灯，并在 `mountain_and_bridge.py` 中全局加固 `find_ground_y` 防叠高机制与自动化回归断言。
- **v2.1.0**：依据 **37 张实地实景照片** 完成全校园 **9 大架构与山地高差重构**——主楼北侧 2 层通高 `2×4` 巨柱高架连桥（桥面 `Y=92` 平接 3F 双开北门、下穿 `Y=80` 沥青环路、双侧欧式石栏杆/灯柱/斜置纪念展碑 + 4F 牛腿挑台与 5F–6F 凹槽壁柱）、主楼北 12 格垂直毛石挡土墙与常春藤/崖顶绿柱铁链护栏、中轴石阶步道与校史馆东门玻璃雨棚/黑色铁艺卷草栏杆、学苑餐厅东广场两级垂直挡土墙与双跑大台阶、丁香园东北陡丘（`Y=103`）暖金透光白色八角圆顶望海亭、十二公寓东行三跑蓝灯大台阶、图书馆西侧方柱架空穿行大台阶与发光阶梯绿植花台、大活北广场/东南爬坡路垂直灰石挡土墙、远遥山 `Y=224` 锥峰与山顶白色球形雷达站。
- **v2.0.5**：全面修复全校 **284 盏路灯朝向**——中轴大道 18 盏路灯全部对称向内悬挑，主干道蓝白路灯消除 90° 偏转，园灯与广场灯按路面铺装精准定向，并将夜间补光移至灯罩正下方；全图 30,780 区块通过 13 维度零缺陷自动质检。
- **v2.0.4**：新增南校门 / 校训石 / 哈工大星 3D 文字匾额、田径场红白跑道与 15 片篮球场 / 13 片网球场真实涂装、主楼透光南窗与 B1 双创基地（清空 4,012 格土石 + 93 盏照明）、全校 453 张 100% 可入睡床铺，并修通安学楼与图书馆动线。

</details>

---

<a id="aerial"></a>

## 全校高空实机航拍（Distant Horizons 320 区块全图实景）

> 以下三张全尺寸航拍（含顶部封面主图）均在 **Minecraft 1.21.1 + Fabric + Yuushya 2.3.0 + Sodium + Iris + Distant Horizons 2.4.5-b（320 区块远视距）+ Complementary Unbound r5.10.1** 环境下，于无 HUD 旁观者无人机机位实机渲染拍摄，完整加载全图 `30,780` 个区块。

### 西南海面 45° 全图山海全景（`2560 × 1440`）

<div align="center">
  <img src="previews/aerial_dh_oblique_45.jpg" alt="西南海面 45° 全图山海全景" width="100%" />
  <sub>从西南黄海海面上空望向东北山脊：金海滩海岸线、小石岛防波堤、校园核心建筑群、田径体育场与东北部山地高区公寓尽收眼底</sub>
</div>

<br/>

### 超高空垂直光影全貌图（`1900 × 2000` · 上北下南）

<div align="center">
  <img src="previews/aerial_dh_topdown.jpg" alt="超高空垂直光影全貌图" width="72%" />
  <br/>
  <sub>全图几何中心 <code>(-696, 2195, -240)</code> 上空垂直俯拍，完整框选全部 2,736 × 2,880 格校园与海岸轮廓</sub>
</div>

---

<a id="exterior"></a>

## 校园地标与室外风光

> 以下近景与室内实机截图均在 **Minecraft 1.21.1 + Fabric + Yuushya 2.3.0 + Sodium + Iris + Complementary Unbound r5.10.1（32 区块视距）** 环境下拍摄。

| 南校门 3D 金色文字匾额《哈尔滨工业大学（威海）》 | 校训石《规格严格　功夫到家》与主楼南立面新玻璃窗 |
| :---: | :---: |
| ![南校门3D文字匾额](previews/ingame_p4_south_gate.png) | ![校训石与主楼南立面](previews/ingame_p4_motto_main.png) |

| 阳光广场太阳光芒拼花地坪、圆弧柱廊与主楼全景 | 田径场红白跑道、15 片篮球场与 13 片网球场全景 |
| :---: | :---: |
| ![阳光广场与主楼全景](previews/ingame_15x_plaza_fixed_overview.png) | ![田径场与篮网球场全景](previews/ingame_p4_athletics.png) |

| 图书馆西侧主入口正立面 | 金海滩与小石岛湾落日 |
| :---: | :---: |
| ![图书馆西立面](previews/ingame_15x_clean_library.png) | ![金海滩与小石岛湾落日](previews/ingame_angle_coast.png) |

| 主楼正前全景 · 三排共 26 辆 100% Yuushya 3D 车阵（v2.8.2） | 主楼上层草坪前 · 方砖车位与 3D 轿车特写（v2.8.2） |
| :---: | :---: |
| ![主楼正前全3D车阵全景](previews/v282_main_plaza_cars.jpg) | ![主楼上层方砖车位与3D轿车](previews/v282_main_top_cars.jpg) |

### 校园围墙体系、八座官方校门与通海廊道（v2.8.0 新增）

| ③ 东（南）门 · 透空欧式铁艺与 3D 红色校名花台 | ⑦ （西）北门 · 实墙贴面校名与 W2 顺接围墙 |
| :---: | :---: |
| ![东校门透空铁艺与3D校名花台](previews/v28_east_gate.jpg) | ![西北门实墙贴面校名与围墙](previews/v28_north_gate.jpg) |

| ④ 西（南）门 · 暖米石主门翼与 S-W 围墙衔接 | ⑥ 双创小西门 · 双侧人行道全畅通直达金海滩 |
| :---: | :---: |
| ![西南门暖米石主门翼](previews/v28_sw_gate.jpg) | ![双创小西门通海大道](previews/v28_west_beach.jpg) |

| ② 小东门 · 福山路东南界可交互双开小门 | ⑧ 探海楼小门 · 环海路东侧步道与双开小门 |
| :---: | :---: |
| ![福山路小东门](previews/v28_small_east.jpg) | ![环海路东侧探海楼小门](previews/v28_tanhai_gate.jpg) |

| 高区公寓东坡（E2b）· 轻量化山地护栏不挡山海 | 夜景 · ③ 东（南）门 3D 校名柔光洗墙 |
| :---: | :---: |
| ![高区东坡轻量化山地护栏](previews/v28_e2b_hill.jpg) | ![夜景东校门校名洗墙](previews/v28_night_east.jpg) |

### 全校夜景亮化、初夏植被与 3D 校园街景（v2.7.0 新增）

| 夜景 · 主楼 H 塔尖洗墙亮化与阳光广场 15 辆 3D 轿车 | 夜景 · 图书馆环形鼓筒亮化与门楣暖光金色招牌 |
| :---: | :---: |
| ![夜景主楼H塔尖与广场3D轿车](previews/v27_night_main.jpg) | ![夜景图书馆环形鼓筒与门楣招牌](previews/v27_night_library.jpg) |

| 夜景 · 高区公寓群冷暖明暗交错窗景 | 夜景 · 田径场与篮网球场 11 座高杆夜间照明塔 |
| :---: | :---: |
| ![夜景高区公寓明暗窗景](previews/v27_night_dorms.jpg) | ![夜景田径场高杆照明塔](previews/v27_night_stadium.jpg) |

| 夜景 · 研学楼环形大穹顶与柱廊亮化 | 日景 · 图书馆西正门门楣居中金色铭牌 |
| :---: | :---: |
| ![夜景研学楼大穹顶](previews/v27_night_yanxue.jpg) | ![图书馆西正门门楣铭牌](previews/v27_library_plaque.jpg) |

| 主楼北环路 · 3D 轿车与挡土墙垂挂爬山虎 | 东南大道 · 4 辆原位替换 Yuushya 3D 轿车 |
| :---: | :---: |
| ![主楼北环路3D轿车与爬山虎](previews/v27_cars_main_loop.jpg) | ![东南大道3D轿车](previews/v27_cars_se_ave.jpg) |

### 校园幕墙、瓦顶与街景（v2.4.0）

沿南校门中轴线向北走，先看新画的斑马线，再从主楼北连桥下穿过。到大学生活动中心后，可以进楼对照窗框内外两侧的视野。

| 南校门 · 中轴路口 | 主楼 · 北连桥下 |
| :---: | :---: |
| ![南校门斑马线](previews/ingame_b2_south_gate_cw_sakura.png) | ![主楼桥下的斑马线与石墙](previews/ingame_b2_main_bridge_wall_cw.png) |
| **大学生活动中心 · 黑框幕墙与红瓦** | **大学生活动中心 · 从室内看向窗外** |
| ![大学生活动中心外立面](previews/ingame_b2_dahu_curtain_roof.png) | ![大学生活动中心室内窗景](previews/ingame_b2_dahu_indoor_window.png) |
| **探海楼 · 青色窗框** | **校史馆 · 灰瓦与黑色窗框** |
| ![探海楼外立面](previews/ingame_b2_tanhai_curtain.png) | ![校史馆门廊和屋顶](previews/ingame_b2_museum_roof_win.png) |
| **月湖小屋 · 红瓦坡顶** | **学苑餐厅东侧 · 石砌挡土墙** |
| ![月湖小屋红瓦屋顶](previews/ingame_b2_moon_lake_roof.png) | ![学苑餐厅东侧挡土墙](previews/ingame_b2_xueyuan_retaining.png) |

### Yuushya 2.3.0 精装质感、透明球场与校园生活细节（v2.3.0 新增）

| 主楼北连桥桥下（雕花大理石巨柱 + 铁艺复古路灯 + 路面雨水篦子） | 丁香园山顶望海亭（细圆大理石柱 + 现代石砖阶梯 + 复古铁灯 & 蓝杆灯） |
| :---: | :---: |
| ![主楼北连桥雕花巨柱](previews/ingame_yu_bridge_columns.png) | ![丁香园望海亭升级](previews/ingame_yu_dingxiang_gazebo.png) |

| 15 片篮球场（30 副真 3D 透明篮板篮球架 + 透明铁丝网与墨绿钢管围网） | 13 片网球场（透明铁丝网围网 + 齐腰透明编织球网与深黑钢网柱） |
| :---: | :---: |
| ![15片篮球场3D篮架与透明围网](previews/ingame_yu_basketball_hoops.png) | ![13片网球场透明围网与透明球网](previews/ingame_yu_tennis_fence.png) |

| 图书馆西大台阶（现代花岗岩石阶 + 斜向金属扶手 + 分类垃圾桶 & 路锥） | 图书馆西架空穿行通廊（成排蓝色校园单车与停车架） |
| :---: | :---: |
| ![图书馆西大台阶扶手与垃圾桶](previews/ingame_yu_library_props.png) | ![图书馆架空通廊单车停放区](previews/ingame_yu_library_bikes.png) |

### 主楼北连桥与全校山地起伏实景（v2.1.0 / v2.1.1）

| 主楼北连桥桥下（2×4 通高巨柱 + 井字梁 + 下穿环路 + 常春藤挡土墙） | 主楼北连桥桥面（Y=92 平接 3F 北门 + 石栏杆灯柱 + 斜置展碑 + 绿柱铁链） |
| :---: | :---: |
| ![主楼北连桥桥下](previews/ingame_mb_under_bridge.png) | ![主楼北连桥桥面](previews/ingame_mb_bridge_deck.png) |

| 校史馆东门南望（黑色铁艺卷草栏杆 + 玻璃雨棚 + 中轴灯柱缓坡） | 学苑餐厅东广场（两级垂直毛石挡土墙 + 陡峭双跑大台阶） |
| :---: | :---: |
| ![校史馆东门与中轴步道](previews/ingame_mb_museum_axis.png) | ![学苑餐厅东大台阶](previews/ingame_mb_xueyuan_stairs.png) |

| 丁香园山顶望海亭（Y=103 陡丘 + 暖金透光白色八角圆顶亭） | 图书馆西大台阶（方柱架空穿行通廊 + 发光阶梯绿植花台） |
| :---: | :---: |
| ![丁香园山顶望海亭](previews/ingame_mb_dingxiang_gazebo.png) | ![图书馆西架空大台阶](previews/ingame_mb_library_hollow.png) |

<div align="center">
  <img src="previews/ingame_mb_gongda_shike.png" alt="工大时刻花钟与中央山坡夜间弧形园路与沿路暖光草坪灯" width="85%" />
  <br/>
  <sub>工大时刻花钟与中央山坡高空俯拍（v2.1.1）：原有弧形石砖园路平整顺接山坡，沿路点缀 64 盏低矮暖光草坪柱灯</sub>
</div>

<details>
<summary>展开查看更多室外建筑视角（3 张）</summary>

| 主楼（H 楼）正面与弧形阶梯 | 探海楼东南 3/4 全景 | 南校门正面与研学楼穹顶 |
| :---: | :---: | :---: |
| ![主楼正面与整平广场](previews/ingame_15x_plaza_fixed_closeup.png) | ![探海楼](previews/ingame_15x_clean_tanhai.png) | ![南校门正面与研学楼穹顶](previews/ingame_15x_clean_south_gate.png) |

</details>

---

<a id="interior"></a>

## 旗舰室内精装与校园生活

### 老宿舍 45 床与天雅苑宾馆 9 床房间级重做（v2.9.0 新增）

| 老宿舍（一公寓 3F · B31）· 独立暖木护墙寝室与电脑书桌 | 天雅苑宾馆（1F · B48/B49）· 独立双床客房与分体空调 |
| :---: | :---: |
| ![一公寓独立暖木护墙寝室](previews/v290_dorm_room_upgrade.jpg) | ![天雅苑宾馆独立双床客房](previews/v290_hotel_room_upgrade.jpg) |

### 室内最后 4 处高辨识度收官（v2.7.0）

| 拖曳水池 175m 槽道 · 黄色跨池移动桁架与破浪 3D 船模 | 拖曳水池 · 拖车中控操作台与中央水池观察槽 |
| :---: | :---: |
| ![拖曳水池黄色跨池桁架与3D船模](previews/v27_towing_gantry.jpg) | ![拖曳水池拖车中控台](previews/v27_towing_cab.jpg) |

| 校史馆北厅 · 哈工大航天龙江二号 3D 卫星展台 | 校史馆南厅 · 长征火箭与天和空间站 3D 模型 |
| :---: | :---: |
| ![校史馆龙江二号卫星展台](previews/v27_museum_sat.jpg) | ![校史馆火箭与空间站展台](previews/v27_museum_rkt.jpg) |

| 大活 3F · 摄影社无影白幕棚与环形补光灯 | 主楼 4F · 大礼堂后方独立灯光音响控制台 |
| :---: | :---: |
| ![大活3F摄影社白幕棚](previews/v27_dahu_photo.jpg) | ![主楼4F大礼堂灯光音响控制台](previews/v27_main_av_booth.jpg) |

### 全校 55 栋建筑室内精装竣工实景（v2.6.0）

| 探海楼 1F（4 层海洋中庭巨型鱼缸 + 科考船与深海潜器微缩模型） | 探海楼 3F（五联发光监测大屏 · 海洋观测控制中心） |
| :---: | :---: |
| ![探海楼1F海洋中庭巨型鱼缸](previews/v26_tanhai_aquarium.jpg) | ![探海楼3F海洋观测控制中心](previews/v26_tanhai_datacenter.jpg) |

| 月湖小屋 1F（湖畔茶歇吧台、暖色吊灯与打盹橘猫） | 创创园主楼 1F（联合办公接待大堂与创新创业主背墙） |
| :---: | :---: |
| ![月湖小屋茶歇吧台](previews/v26_moon_lake_tea.jpg) | ![创创园1F联合办公大堂](previews/v26_innovation_hub.jpg) |

| 天雅苑宾馆 1F（总台接待大堂、大理石拼花与休息区） | 十二公寓浴室 1F（整排洗手台镜子、淋浴浴帘与齐平排水篦子） |
| :---: | :---: |
| ![天雅苑宾馆1F大堂](previews/v26_hotel_lobby.jpg) | ![十二公寓浴室1F](previews/v26_apt12_bathhouse.jpg) |

| 大活 2F（圆形玻璃中庭学生休闲沙龙 · 樱花书岛） | 大活 4F（黑匣子小剧场 · 红绒幕布、钢琴与观众席） |
| :---: | :---: |
| ![大活2F圆形玻璃中庭](previews/v26_dahu_rotunda.jpg) | ![大活4F黑匣子小剧场](previews/v26_dahu_theater.jpg) |

### 专题场馆、工科实验室与校园细节升级（v2.5.0）

| 主楼 4F 大礼堂（红绒幕布 + 三角钢琴 + 校训金字舞台） | 车辆实验室（3 辆红/白/蓝 3D 汽车 + 蓝柱举升架工位） |
| :---: | :---: |
| ![主楼4F大礼堂升级](previews/v25_auditorium.jpg) | ![车辆实验室3D汽车与举升架](previews/v25_auto_lab.jpg) |

| 轮机实验室（铜质五叶螺旋桨模型 + 射灯展台） | 特种陶瓷实验室（双发光烧结炉 01/02 + 操作台） |
| :---: | :---: |
| ![轮机实验室五叶螺旋桨](previews/v25_marine_propeller.jpg) | ![特种陶瓷实验室双烧结炉](previews/v25_ceramics_kilns.jpg) |

| 图书馆 2F 读者服务大厅（自助借还 + 座位预约） | 学生公寓外墙（155 台原位升级 3D 空调外机） |
| :---: | :---: |
| ![图书馆2F读者服务台](previews/v25_library_desk.jpg) | ![宿舍外墙3D空调外机](previews/v25_dorm_ac_condensers.jpg) |

从十四公寓 A 栋的 1201 寝室出发，去学子餐厅找一个靠窗卡座，再到主楼三楼走一趟北连桥。[校园生活游览指南](previews/campus-life/README.md) 收录了 17 张游戏实拍、传送坐标和安装说明。

| 十四公寓 A 栋 1201 · 四人寝 | 五公寓 · 双床间 |
| :---: | :---: |
| ![十四公寓窗边书桌与上铺](previews/campus-life/02-room.jpg) | ![五公寓双床间](previews/campus-life/05-twin.jpg) |
| **学子餐厅 · 一层档口** | **天雅轩 · 宴会厅** |
| ![学子餐厅一层](previews/campus-life/10-dining.jpg) | ![天雅轩一层](previews/campus-life/15-banquet.jpg) |

本版布置了 104 间高区四人寝、57 间老公寓样板间和 10 间留学生公寓。学子餐厅、学苑餐厅和天雅轩共设 2,393 个餐位。室内陈设及菜单为游戏场景设计，餐食、洗衣机和收银机仅供观赏。部分门后仍有未建模的空间。

| 图书馆 3F–5F 挑高中庭与 4 格宽中庭横梯 | 主楼 4F 13 格挑高红色大礼堂（含两侧 5F 挑台） |
| :---: | :---: |
| ![图书馆挑高中庭](previews/ingame_15x_lib_atrium.png) | ![主楼大礼堂](previews/ingame_15x_main_auditorium.png) |

| 明学楼（M 楼）2F 阶梯大教室（黑板 + 讲台 + 课桌矩阵） | 学子餐厅 1F 双排可走自动扶梯与主入口大厅 |
| :---: | :---: |
| ![明学楼阶梯教室](previews/ingame_s2_mingxue_class.png) | ![学子餐厅自动扶梯](previews/ingame_s2_xuezi_escalator.png) |

| 学子餐厅一层靠窗卡座 | 蜗窝咖啡 1F 意式咖啡机吧台、咖啡席与吊灯 |
| :---: | :---: |
| ![学子餐厅靠窗卡座](previews/campus-life/12-booth.jpg) | ![蜗窝咖啡吧台](previews/ingame_s2_wowo_cafe.png) |

<details>
<summary>展开查看全部其余室内场景细节（16 张：电梯厅 · 礼堂 · 食堂 · 校史馆 · 球类馆 · 实验室等）</summary>

| 图书馆 3F 开架书库与阅览自习区（5 格净高） | 图书馆 2F 双部互动电梯厅（6 格层高） |
| :---: | :---: |
| ![图书馆阅览区](previews/ingame_15x_lib_reading.png) | ![图书馆互动电梯厅](previews/ingame_15x_lib_elev.png) |

| 主楼 1F–2F 11 格通高大堂与暗藏电梯柱 | 主楼东翼 2F 双部互动电梯厅 |
| :---: | :---: |
| ![主楼通高大堂](previews/ingame_15x_main_lobby.png) | ![主楼东翼电梯厅](previews/ingame_15x_main_elev.png) |

| 主楼 B1 双创基地（4,012 格土石清空 + 93 盏照明） | 功学楼（G 楼）2F 酒红大报告厅（324 软座 + 靛蓝帘） |
| :---: | :---: |
| ![主楼B1双创基地](previews/ingame_p4_main_b1.png) | ![功学楼大报告厅](previews/ingame_s2_gongxue_aud.png) |

| 宁学楼（N 楼）2F 东厅全暗藏互动电梯厅 | 研学楼（1 号楼）2F 北侧双梯互动电梯厅 |
| :---: | :---: |
| ![宁学楼互动电梯厅](previews/ingame_s2_ningxue_elev.png) | ![研学楼双梯大厅](previews/ingame_s2_yanxue_elev.png) |

| 十四公寓 A 栋 2F 双梯互动电梯厅（1F–12F 全暗藏） | 学子餐厅一层砂锅米线档口 |
| :---: | :---: |
| ![十四公寓互动电梯厅](previews/ingame_s3_dorm14a_elev.png) | ![学子餐厅热菜明档](previews/campus-life/11-kitchen.jpg) |

| 校史馆 1F 百年展廊（玻璃文献柜 + 高清展板） | 综合球类馆 1F（32 张蓝面乒乓球台 + 3D 球拍） |
| :---: | :---: |
| ![校史馆展廊](previews/ingame_s2_museum.png) | ![综合球类馆乒乓球厅](previews/ingame_s3_ball_hall.png) |

| 快递驿站 1F（多规格纸箱包裹货架 + 三排荧光灯管） | 创新创业园北楼 1F 路演创客厅（笔记本矩阵 + 咖啡杯） |
| :---: | :---: |
| ![快递驿站包裹货架](previews/ingame_s3_express.png) | ![创新创业园北楼创客厅](previews/ingame_s3_maker_north.png) |

| 特种陶瓷实验室 1F（实验操作台 + 书架 + 工业吊扇） | 拖曳水池与综合水池实验室（高棚照明 + 巨型水池倒影） |
| :---: | :---: |
| ![特种陶瓷实验室](previews/ingame_s3_ceramic_lab.png) | ![拖曳水池实验室](previews/ingame_s3_towing_lab.png) |

</details>

---

<a id="install"></a>

## 安装与游玩指南

### 1. 环境安装（推荐一键整合包，零手动配 Mod）

#### 方式 A：拖入 `.mrpack` 整合包一键安装（推荐）
1. 在最新 [Release](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/latest) 下载 `HITWH_Campus_Modpack_MC1.21.1_Fabric_v2.9.0.mrpack`（仅约 15 KB，**不含地图存档**）。
2. 将该 `.mrpack` 文件**直接拖入 PCL2 / HMCL / XMCL / Prism Launcher / Modrinth App 窗口**并确认安装（需保证电脑已安装 `Java 21`，建议分配 `4G ~ 6G` 内存）。
3. 启动器会自动联网安装 **Minecraft `1.21.1` + Fabric Loader `0.20.1`**、下方清单中的全部 12 个 Mod、**`Complementary Unbound r5.10.1` 光影**，并自动应用预设配置（简体中文、4 个必开内置连接材质资源包、默认开启光影、Distant Horizons `PRE_EXISTING_ONLY` 远视距防越界配置）。

#### 方式 B：自行配置环境（手动装 Mod）
- **Minecraft 版本**：`1.21.1`
- **加载器**：`Fabric Loader`（实测 `0.20.1`，`0.16+` 均可）
- **Java 版本**：`Java 21`（建议分配内存 `4G ~ 6G`，32 区块大视距或开启远视距建议 `6G`）
- 按下方 [Mod 清单与内置资源包](#mods) 自行安装对应模组与资源包。

### 2. 安装存档与 36 个校园地标
1. 前往最新 [Releases (v2.9.0)](https://github.com/Miraculy/HITWH-Minecraft-Yuushya/releases/tag/v2.9.0) 下载地图存档 `HITWH_Campus_15x_v2.9.0_MC1.21.1_Yuushya.zip`。
2. 将解压得到的 `HITWHCampusLife` 文件夹放入实例的 `saves/` 目录，确认 `saves/HITWHCampusLife/level.dat` 存在。进入单人游戏，选择名称末尾带有「寝室与天雅苑客房精装 v2.9.0」的世界。
3. 进入存档默认出生在 **南校门广场 `(0, 72, 549)`**，面朝正北中轴线直望校训石、阳光广场与主楼（H 楼）；默认创造模式、和平难度。
4. *（可选）* 下载 `HITWH_Xaero_Waypoints_15x_v2.9.0.zip` 并直接解压至实例根目录（`.minecraft/`），即可在 Xaero 小地图 / 大地图（按 `M` 键）中使用预置的 **36 个 1.5:1 校园传送路径点**。

### 3. 互动电梯与宿舍玩法（纯原版命令方块，无需额外 Mod）
- 全校 **11 栋高层与公共建筑（12 组电梯厅）** 配备玻璃滑动门互动电梯（所有命令方块完全隐藏在墙体内）：
  - **覆盖楼宇**：图书馆（1F–5F）、主楼东翼（B1 / 1F–5F，1F 通高大堂右侧立柱另设快捷选层按钮）、宁学楼东厅（1F–5F）、研学楼北/南双梯（1F–5F）、学子餐厅南侧客梯（1F–4F）、十三公寓 A/B 栋（1F–12F）、十四公寓 A/B/C 栋（1F–12F）、天雅苑宾馆（1F–2F）。
  - **操作方式**：点击 **中间石质按钮** 弹出彩色聊天框选层菜单（12 层自动 4 列排布，附带到达提示音）；点击 **两侧木质按钮** 一键 **▲ 上一层 / ▼ 下一层**。
- **寝室与床铺**　全校共有 **767 张**可睡床铺。夜间可右键床铺入睡。十三、十四公寓的高床房可以从两侧木梯登上上铺，净高有限的房间采用矮床。

<a id="mods"></a>

### 4. Mod 清单与内置资源包

#### 必装 Mod（缺少会导致建筑、道路与室内家具方块缺失或无法进入）
| Mod | 实测版本 | 说明 |
| :--- | :--- | :--- |
| **Yuushya Townscape（方块小镇）** | `2.3.0` (`yuushya-1.21.0-fabric-2.3.0.jar`) | **核心必装**，提供全图 740 万+ 现代幕墙、沥青道路、标线、路灯与室内家具方块 |
| **Architectury API** | `13.0.12` (`architectury-13.0.12-fabric.jar`) | Yuushya 必装前置 |
| **Fabric API** | `0.116.19+1.21.1` (`fabric-api-0.116.19+1.21.1.jar`) | Fabric 必装前置 |

#### 强烈推荐 Mod（连接材质 / 高帧率 / 光影 / 全图远视距 / 校园导航）
| Mod | 实测版本 | 说明 |
| :--- | :--- | :--- |
| **Yuushya Modelling** | `2.2.0` | 方块小镇配套微调建模模组 |
| **Continuity** | `3.0.0+1.21` | 连接纹理（CTM）与玻璃无缝拼接 |
| **Sodium** | `0.6.13+mc1.21.1` | 渲染引擎加速，大视距流畅游览全校区 |
| **Iris Shaders** | `1.8.8+mc1.21.1` | 光影加载器（推荐搭配 `Complementary Unbound`） |
| **Distant Horizons** | `2.4.5-b` | *（可选推荐）* 远视距 LOD 渲染，支持同款 320 区块全校山海航拍视野（建议生成模式设为 `PRE_EXISTING_ONLY`） |
| **Lithium** | `0.15.4+mc1.21.1` | 逻辑与区块加载优化 |
| **FerriteCore** | `7.0.3` | 显著降低大视距与多方块模型内存占用 |
| **Xaero's Minimap** | `26.6.0` | 小地图与 36 个预置校园地标路径点 |
| **Xaero's World Map** | `1.47.0` | 全屏航拍大地图（按 `M` 键浏览整座校区） |

#### 推荐开启的内置资源包
进入游戏「**选项 → 资源包**」，确认启用以下 4 个内置包以获得完整的连接材质与透明玻璃表现：
- `continuity:default`
- `continuity:glass_pane_culling_fix`
- `yuushya:ctm_support`
- `yuushya:mcpatcher_feature`

---

<a id="teleport"></a>

## 校园主要地标坐标（1.5:1 版）

> 可直接在游戏聊天框粘贴 `/tp` 命令瞬移至各核心打卡点，或配合 Xaero 地标包一键传送。

| 分区 | 地标名称 | 传送指令 | 亮点说明 |
| :--- | :--- | :--- | :--- |
| **中轴地标** | 南校门（出生点） | `/tp 0 72 549` | 3D 金色校名匾额、正北中轴大道起点 |
| **中轴地标** | 哈工大星雕塑 | `/tp 8 72 1122` | 哈工大路南端标志雕塑与 3D 匾额 |
| **中轴地标** | 校训石 | `/tp 0 70 340` | 《规格严格 功夫到家》校训石与中轴林荫道 |
| **中轴地标** | 阳光广场 | `/tp 0 72 134` | 太阳光芒拼花地坪、圆弧柱廊 |
| **中轴地标** | 日湖 / 月湖与红顶小屋 | `/tp 106 72 203` · `/tp -140 72 192` | 中轴两侧标志性景观湖 |
| **中轴地标** | 主楼（H 楼）1F 通高大堂 | `/tp 0 82 5` | B1 双创 `0 76 -12` · 4F 礼堂 `0 99 -50` · 东翼电梯 `68 87 -18` |
| **中轴地标** | 主楼北高架连桥 & 校史馆东门 | `/tp 0 93 -120` · `/tp -14 96 -219` | 桥下巨柱环路 `-24 81 -106` · 12 格常春藤挡土墙 · 铁艺卷草栏杆 |
| **教学科研** | 图书馆 2F 门厅与西架空大台阶 | `/tp -415 108 -1090` · `/tp -440 101 -1090` | 3F–5F 挑高中庭 `-398 114 -1103` · 阶下穿行通廊与发光花台 |
| **教学科研** | 研学楼（1 号楼）与研究院 | `/tp 234 77 486` · `/tp 352 77 486` | 标志性白色大穹顶与南北双梯 |
| **教学科研** | 安学楼（A 楼）1F 门厅 | `/tp 117 82 -83` | 东侧核心教学楼 |
| **教学科研** | 功学楼（G 楼）/ 明学楼（M 楼） | `/tp -262 75 27` · `/tp -398 73 37` | 324 座酒红大报告厅 · 阶梯大教室 |
| **教学科研** | 宁学楼（N 楼）/ 探海楼 | `/tp -526 91 -904` · `/tp -586 105 -1196` | 东厅互动电梯 · 海洋学院地标建筑 |
| **教学科研** | 特种陶瓷 / 拖曳水池实验室 | `/tp -205 90 -385` · `/tp 237 75 316` | 工业吊扇实验台 · 巨型试验水池 |
| **运动双创** | 田径体育场 | `/tp -398 72 217` | 红白跑道、邻接 15 片篮球场与 13 片网球场 |
| **运动双创** | 综合球类馆（1F 乒乓球厅） | `/tp -268 105 -919` | 32 张蓝面乒乓球台与 3D 球拍 |
| **运动双创** | 创新创业园北楼（1F 创客厅） | `/tp -905 77 -616` | 路演创客空间与共享工位 |
| **校园生活** | 学子 / 学苑 / 天雅轩餐厅 | `/tp @s -421.5 87 -601.5 -27 6` · `/tp @s -292.5 86 -340.5 90 8` · `/tp @s 77.5 112 -734.5 132 4` | 双排自动扶梯、学苑东双跑大台阶 `-217 85 -347` |
| **山海风光** | 丁香园山顶望海亭 & 远遥雷达峰 | `/tp -273 104 -768` · `/tp -130 225 -1480` | `Y=103` 陡丘暖金圆顶亭 · `Y=224` 远遥锥峰白色雷达站 |
| **校园生活** | 十四公寓 A 栋（2F 电梯 / 12F 寝室） | `/tp 276 142 -800` · `/tp @s 254.5 191 -805.5 180 5` | 1F–12F 互动电梯、可入睡的高层寝室 |
| **校园生活** | 快递驿站（1F 包裹货架区） | `/tp -291 90 -575` | 多规格包裹货架与三排荧光灯管 |
| **山海风光** | 金海滩与小石岛防波堤 | `/tp -1440 65 -240` · `/tp -1387 65 -1235` | 威海黄金海岸线、小石岛湾与落日视角 |

---

<a id="acknowledgements"></a>

## 鸣谢（Acknowledgements）

本存档的校园地形、建筑还原与 Minecraft 实机渲染离不开以下上游项目与开源创作者的贡献，在此致以诚挚感谢：

### 上游校园模型与参考资料
- [**山海之间 · 哈尔滨工业大学（威海） — `zimingz2004/hitwh-campus-film`**](https://github.com/zimingz2004/hitwh-campus-film)：哈工大（威海）三维校园重建基础场景原项目（奶蛙物语的校园场景上游），为全校地形、建筑群与海岸地貌奠定了核心模型基础。
- [**哈威奶蛙物语 (HITWH MilkFrog) — `Pakaqiu007/hitwh-milkfrog`**](https://github.com/Pakaqiu007/hitwh-milkfrog)：基于 `hitwh-campus-film` 打造的哈工大（威海）3D 开放世界校园漫游游戏，提供直接用于本存档构建的校园模型、精确卫星配准参数、室内分区及陈设数据。
- [**`Excapesx/hitwh-campus-materials`**](https://github.com/Excapesx/hitwh-campus-materials)：提供校园平面参考图、卫星配准资料与实景照片，用于建筑外立面色彩、地标细节与校园布局核对。
- **地理与地形底图数据**：地图数据 © [OpenStreetMap 贡献者](https://www.openstreetmap.org/copyright)；地形数据包含经处理的 Copernicus DEM (2021) 数据（© DLR e.V. 2010–2014 & © Airbus Defence and Space GmbH 2014–2018，由欧盟与欧空局基于 COPERNICUS 提供）。

### Minecraft 模组与开源生态
- **Yuushya 方块小镇（Yuushya Townscape & Modelling）**：[官网](https://yuushya.com/townscape/) · [源码仓库](https://gitee.com/yuushyatownscape/yuushya-townscape) · [MCMOD 百科](https://www.mcmod.cn/class/4656.html) — 提供丰富的现代建筑、道路标线、路灯与室内外精细方块。
- **Fabric 与前置库**：[`FabricMC/fabric`](https://github.com/FabricMC/fabric)（Fabric API）、[`architectury/architectury-api`](https://github.com/architectury/architectury-api)（Architectury API）。
- **渲染、远视距与性能优化**：[`CaffeineMC/sodium`](https://github.com/CaffeineMC/sodium)（Sodium）、[`CaffeineMC/lithium-fabric`](https://github.com/CaffeineMC/lithium-fabric)（Lithium）、[`IrisShaders/Iris`](https://github.com/IrisShaders/Iris)（Iris Shaders）、[Distant Horizons](https://gitlab.com/jeseibel/distant-horizons)（全图 320 区块远视距航拍渲染）、[`PepperCode1/Continuity`](https://github.com/PepperCode1/Continuity)（Continuity）、[`malte0811/FerriteCore`](https://github.com/malte0811/FerriteCore)（FerriteCore）。
- **校园地图导航与光影展示**：[Xaero's Minimap](https://www.curseforge.com/minecraft/mc-mods/xaeros-minimap) & [Xaero's World Map](https://www.curseforge.com/minecraft/mc-mods/xaeros-world-map)，以及用于实机预览图渲染的 Complementary Unbound 光影包。

---

## 许可协议（License）

本仓库**仅包含 Minecraft 地图存档、路径点、不含第三方 Mod 本体的 `.mrpack` 整合包索引与实机预览图**，采用 [**知识共享 署名-非商业性使用-相同方式共享 4.0 国际许可协议（CC BY-NC-SA 4.0）**](https://creativecommons.org/licenses/by-nc-sa/4.0/deed.zh-hans) 发布，完整协议条款见 [LICENSE](LICENSE)：

- **署名（BY）**：转载、分享或二次创作时请注明本仓库及上游项目出处；
- **非商业性使用（NC）**：严禁将本存档用于任何商业用途或付费倒卖；
- **相同方式共享（SA）**：基于本存档进行修改、扩建并重新发布时，须继续采用相同的 CC BY-NC-SA 4.0 协议共享。

> **第三方版权声明**：上述 CC BY-NC-SA 4.0 协议仅适用于本仓库发布的 Minecraft 地图存档与预览图；上游三维校园模型（`hitwh-campus-film`、`hitwh-milkfrog`）、校园参考资料（`hitwh-campus-materials`）、地形底图数据（OpenStreetMap、Copernicus DEM）以及 Yuushya 等第三方 Minecraft 模组/光影包的版权均归其各自原作者所有。
