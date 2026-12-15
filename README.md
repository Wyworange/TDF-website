# TDF website

静态站点的首页入口为 `dist/index.html`，可直接在浏览器中打开。

首页提供 Week 2–12 的入口，对应 `dist/week-2.html` 至 `dist/week-12.html`。Week 5（Computer Vision）已完成，图片位于 `dist/assets/source/W5/`，专用样式在 `journal.css` 末尾的 `.week-five-page` 区块。Week 6（Virtual Environments）已完成 Tuesday 和 Thursday，图片位于 `dist/assets/source/W6/`（背景中的同学已模糊处理）；Week 5 与 Week 6 共用 `journal.css` 末尾的 `:is(.week-five-page, .week-six-page)` 版式规则。Week 7（DigiPhant，个人交互与整合测试，Tuesday 与 Thursday 合并）已完成，图片仍位于 `dist/assets/source/W6/`。Week 8（Presentation Day）记录了展示日的老师反馈。Week 9（Arduino & Rings）分 Tuesday（电阻色环、串口与 Blink、激光切割连接方式、戒指作业，以及 Rainbow Pak-Man 项目（图片与逻辑提炼自 Medium 文章，页面中不注明来源，也不放 Medium 或 GitHub 链接））和 Thursday（激光切割戒指：草图 → 矢量 → 切割文件（激光切割线间距不小于 2mm）→ 成品）。Figma 截图裁切图位于 `dist/assets/source/W9/figma/`，Medium 图片位于 `dist/assets/source/W9/medium/`（GIF 已缩小为 `*-web.gif`）；页面同时使用 `week-seven-page` 与 `week-nine-page` 类，专用样式在 `journal.css` 末尾的 Week 9 区块。Week 10（3D Printing）分 Tuesday（系统图解分析、TDF 线色规范、3D 打印技术/材料/切片设置）和 Thursday（3D 打印戒指与反思、舵机运动验证视频）。图片位于 `dist/assets/source/W10/figma/`；视频原件为 `assets/W10/motor validation.MOV`（HEVC），已用 macOS `avconvert` 转为 H.264 的 `dist/assets/source/W10/motor-validation.mp4` 以便浏览器播放；页面复用 Week 9 的样式类。Week 11（Mechanism：灵感、初始草图、纸模验证视频、激光切割参数与机构测试）和 Week 12（Assembly：分离翅膀的新机构、机构验证视频与原理图、3D 打印、组装验证视频、Final 与反思）的图片分别位于 `dist/assets/source/W11/figma/` 与 `dist/assets/source/W12/figma/`；视频原件均在 `assets/W10/`（HEVC），已用 `avconvert --preset Preset960x540` 转为 H.264 MP4 放在 `dist/assets/source/W11/`、`W12/`。两页都没有明确的分天标记，Tuesday/Thursday 按内容划分。Week 9–12 的每天标题都带日期（W9 Oct 20/22、W10 Oct 27/29、W11 Nov 3/5、W12 Nov 10/12）。`motor validation` 视频是组装好的舵机，放在 W12（`dist/assets/source/W12/motor-validation.mp4`）；W10 的 Motor validation 改用直流电机照片。W12 含手写 SVG 的系统图与电路图（舵机信号接 pin 9）；系统图按作品的 SYSTEM.md 分三层：数字层（摄像头 → hand_trigger.py/MediaPipe → 手势判断 → pySerial）、控制层（Arduino 收 G/Z、回 DONE，PWM 驱动 MG90S）、机械层（凸轮鼓 → 摇杆 → PTFE 套管里的鱼线 → Y 线 → 7 只蝴蝶波浪式合翅），W11 末尾有更换机构的反思。W12 的 Final 开头放了纯黑背景的成品照 `figma/final-studio.jpg`（原图 `assets/W10/final-studio.png`，最宽 480px，`.nine-studio`）。Final 视频使用 `assets/W10/final illustrate.mov`：原片 24.6 秒，9.35 秒后全是黑屏、音轨无声，所以只截取前 9.35 秒，转为 720×720 的 `dist/assets/source/W12/final-illustrate.mp4`（约 9MB，循环播放，封面为 `figma/final-illustrate-poster.jpg`），旁边并排放 `assets/W10/` 里的截图（Screenshot 2026-11-16…）转成的 `figma/final.jpg`（约 360px 宽，视频 240px，由 `.nine-final` 控制）。

周页面复用 `dist/journal.css`。补充每周内容时，编辑对应的 HTML 文件，并沿用现有样式。

## Ambient Display（Week 13–16）

首页新增 **AMBIENT DISPLAY** 栏目，对应 `dist/week-13.html` 至 `dist/week-16.html`，内容来自 `ambient display/tdf-journal/`（`JOURNAL.md`、`media.json`、`code/`）。项目实际集中在 Nov 24–Dec 8，按作者要求把探索过程平均分到四周（W13 Nov 17/19、W14 Nov 24/26、W15 Dec 1/3、W16 Dec 8/10），日期不是真实拍摄日期。

- 每周顶部有 “THIS WEEK” 目录，每个条目带 `FABRICATION` / `MICROELECTRONICS` 标签（对应评分标准：每周至少一个加工条目、一个电子条目，每周 2–3 张以上图片/视频，有反思和迭代记录）。
- W13：热熔螺母、Feather 焊接。W14：概念与系统图（手写 SVG）、MAX98357A 功放、步进电机与黎明经度算法、压接线。W15：面包板整机与电路图（手写 SVG，唱针灯按 v7 固件接 IN6/OUT6）、唱臂 v6→v6.4 迭代表、鸟鸣过滤测试（频谱图 + 处理前后音频）、自检程序与脱离面包板、鸟形前盒 v7→v9。W16：地图 v10→v11 激光切割、校园 Wi-Fi 注册、最后一夜时间轴、成品、四周迭代总结、反思与代码链接。
- 素材只用 `tdf-journal/web/` 里 `publish: true` 的文件，复制到 `dist/assets/source/W13`–`W16/`；音频样本和频谱图在 `W15/`；代码副本在 `dist/assets/source/ambient-code/`。**不要发布 `tdf-journal/originals/`**（含 MAC 地址、路人、GPS）。
- W16 成品照片路径为 `dist/assets/source/W16/final-product.jpg`（由 `assets/91720cb3aff96924578dc0e7a2d85145.jpg` 缩小到 2400px 宽）。
- 样式在 `journal.css` 末尾的 `.ambient-page` 区块，页面同时使用 `week-seven-page week-nine-page ambient-page`。
- 队友：Danlin Huang（W14 只写团队合作，不细写分工）。W13 的 Web API 条目写 BirdWeather GraphQL API。灯环（light ring）是最后组装时临时加的，项目网站和仓库固件里都没有；电路图画成 A0 数据线、虚线标注“后加”。
- 未写入页面、待作者补充的内容：Dec 8 评图反馈与照片、哪些部分不稳定。固件中鸟叫 CNN 模型尚未训练（`bird_model.h` 为占位），页面已如实说明；180° 零点偏差只写了“可以在代码里修正”，固件里还没有这一修正。
- 第二轮（Dec 14）：四个周页面按 Week 2–12 的写法重写（✦ 小标题、短句、笔记式列表、简短 Reflection），去掉了 “THIS WEEK” 目录框，FABRICATION / MICROELECTRONICS 标签改放在小标题后面。队友只写 “a team project with Danlin Huang”，不细写分工。
- 固件更新到 v7（作者提供）：`ambient-code/dawn_turntable/dawn_turntable.ino`；旧版保留为 `dawn_turntable_v6.ino`；另有 `keys.h`（按 1/0 换时区，网页 dawn.local / 串口，BLE 键盘默认关闭）。v7 已加入 `HOME_OFFSET_DEG = 180` 修正、WS2812 灯圈（A0，DI 前串 330–470 Ω），唱针灯改为 ULN2003 IN6/OUT6（第 11 脚）；Week 15 电路图已同步。
- 成品视频：`ambient display/Dawn Turntable .mp4`（1080p，47MB）用 `avconvert --preset Preset1280x720` 转为 `dist/assets/source/W16/dawn-turntable-final.mp4`（约 26MB），封面 `dawn-turntable-final-poster.jpg`。
