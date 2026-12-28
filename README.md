# MyTurboWarpGames

使用 **TurboWarp / Scratch 3** 复刻经典游戏并开发新游戏的个人项目仓库。

仓库里的项目多基于原版游戏资源进行还原：尽量使用原始图集、音频、关卡数据和反编译逻辑作为事实来源，再用 Python 工具链批量生成 `.sb3`（TurboWarp 可直接打开）工程。

## ⚙️ 开发前第一步（新机器 / 新克隆必看）

拿到仓库后，**先在仓库根目录跑一次一键安装脚本**，再开始开发。它会自动装齐两件套（幂等，装过的会跳过）：

1. **Toolbox 内置 Python 3.12 环境**（numpy / Pillow / playwright / chromium，约 1.6GB，不进 Git）；
2. **逆向工具集 zip**（AssetRipper / Cpp2IL / Ghidra 等，走 Git LFS，约 1.5GB）。

| 平台 | 命令（在仓库根目录） |
| --- | --- |
| **Windows 10/11** | `install_dev_env.bat`（或直接双击） |
| **macOS**（Apple Silicon / Intel） | `./install_dev_env.command` |

前置：需要本机已有系统 Python 3.8+（仅作引导用）与 `git` + `git-lfs`。脚本缺这些会给出明确提示。之后所有脚本统一用 `Toolbox\py.bat`（Win）或 `./Toolbox/py.command`（Mac）运行，不用再管系统 Python。

详见 [Toolbox/使用说明.txt](Toolbox/使用说明.txt) 与 [ReverseEngineeringTools/README.md](ReverseEngineeringTools/README.md)。

> **分发包架构**：给学员的免安装站点包用 `SiteRuntime/`（全局共享的免安装 Python，走 LFS）+ 各项目自己的 `tools/pack_*.py` 打包，产物落 `dist/` 不入库、手动传 GitHub Release。详见 [AGENTS.md](AGENTS.md) 第 6 条。

## 项目一览

| 项目 | 类型 | 说明 | 入口文件 |
| --- | --- | --- | --- |
| [CutTheRope](CutTheRope/) | 复刻 | 《割绳子》1-1 至 1-10 关，高 / 中 / 低三档画质 | `CutTheRope/build/high/ctr_high.sb3`<br>`CutTheRope/build/medium/ctr_medium.sb3`<br>`CutTheRope/build/low/ctr_low.sb3` |
| [Monument Valley](Monument%20Valley/) | 复刻 | 《纪念碑谷》Prelude 章节复刻与渲染 / 几何验证 | `Monument Valley/build/prelude/prelude.sb3` |
| [Flappy](Flappy/) | 复刻 | Flappy Bird 风格小游戏，含原版 SWF 拆包素材 | `Flappy/Flappy.sb3` |
| [ZombiegalKawaii](ZombiegalKawaii/) | 复刻 | 《崩坏学园 1》（原版英文名 **Zombiegal Kawaii**）复刻与资源 | `ZombiegalKawaii/ZombiegalKawaii.sb3` |

## 目录结构

```text
MyTurboWarpGames/
├── CutTheRope/
│   ├── assets/          # 原版图集、音频、关卡等资源
│   ├── build/           # 三档 sb3 构建产物、预览图、测试截图
│   ├── ext/             # 高档 Canvas2D 渲染扩展 cr2d.js
│   ├── iOS/             # iOS 原始包与解包资源
│   ├── reverse/         # 反编译代码、符号、声音/图集/关卡映射
│   └── tools/           # 资源导出、三档构建与 Playwright 回归测试
├── Monument Valley/
│   ├── assets/          # 原版模型、贴图、音频等
│   ├── build/           # prelude 构建产物、截图、对比结果（大文件不提交）
│   ├── tools/           # 几何/渲染/打包/快照/校验工具链
│   └── iOS/             # 原版 iOS 资源
├── Flappy/
│   ├── flappy/          # 从原版拆出的图片、声音、字体、文本
│   └── Flappy.sb3
├── ZombiegalKawaii/
│   ├── resource/        # 游戏资源
│   └── ZombiegalKawaii.sb3
├── ReverseEngineeringTools/  # 逆向工具集（zip 走 Git LFS，解压产物不入库）
├── install_dev_env.bat        # Windows 一键装齐开发环境
├── install_dev_env.command    # macOS 一键装齐开发环境
├── AGENTS.md            # 开发约束与工作流
└── LICENSE              # MIT License
```

## 运行游戏

1. 下载或安装 [TurboWarp](https://turbowarp.org/) 或支持 `.sb3` 的 Scratch 3 编辑器。
2. 直接打开上表中的 `.sb3` 文件即可试玩。

> `CutTheRope/build/high/ctr_high.sb3` 使用自定义 Canvas2D 扩展 `ext/cr2d.js`，首次加载时需要在 TurboWarp 中允许运行扩展 / 不受沙箱限制。

## CutTheRope 复刻说明

- 目标设备：iPhone 5（设计分辨率 320×568，关卡世界 320×480，垂直居中偏移 44）。
- 可玩关卡：1-1 至 1-10（high 档已覆盖全部 10 关；medium / low 档暂覆盖 1-1 至 1-5）。
- 三档实现：
  - **high**：Canvas2D 扩展 `cr2d.js` 渲染高清图集，支持原版混合、图集帧、绳索分段着色等效果；
  - **medium / low**：纯 Scratch 精灵版本，使用相同的关卡数据、物理与布局。
- 已还原内容包括：星星光晕与浮动动画、吃星消失特效、吃星/切绳音效、分段渐变绳索、随机钉子样式与双层高光、泡泡关（第 5/6/8/9 关）、Om Nom 动画与 HUD 等。

### 环境准备

项目统一使用仓库根目录的 `Toolbox/` 内置 Python 3.12 环境（已含 numpy / Pillow / playwright / chromium），不再依赖各项目内的 `.venv`：

```powershell
# 所有脚本统一用 Toolbox\py.bat（Windows）或 ./Toolbox/py.command（macOS）
# 不再使用 Monument Valley\.venv\Scripts\python.exe
```

主要依赖：`pillow`、`numpy`、`playwright`（chromium 已由 Toolbox 自动装齐）。

### 构建

在仓库根目录执行：

```powershell
# 构建高档工程（整包 + 单关 split + 课程初始版）
Toolbox\py.bat CutTheRope\tools\build_high.py
Toolbox\py.bat CutTheRope\tools\build_high.py --split
Toolbox\py.bat CutTheRope\tools\build_course.py

# 构建中 / 低档工程
Toolbox\py.bat CutTheRope\tools\build_medium.py
Toolbox\py.bat CutTheRope\tools\build_low.py
```

构建产物：

```text
CutTheRope/build/high/ctr_high.sb3            # 整包 10 关
CutTheRope/build/high/levels/ctr_high_1_*.sb3  # 10 个单关独立工程
CutTheRope/build/high/course/ctr_course_1_*.sb3 # 10 个课堂初始版（挖掉物理段）
CutTheRope/build/medium/ctr_medium.sb3
CutTheRope/build/low/ctr_low.sb3
```

### 资源与反编译工具

`CutTheRope/tools/` 中包含完整的资源导出与构建脚本，例如：

- `export_atlas_frames.py` / `export_levels.py` / `export_sound_map.py`：从原版提取图集帧、关卡与音效映射；
- `convert_audio.py` / `convert_raw.py`：CAF 音频与 `.raw` 贴图转码；
- `ctr_assets.py` / `ctr_omnom.py`：原版图集与 Om Nom 资源封装；
- `scratch_builder.py`：极简 Scratch 3 `.sb3` 积木 DSL 构建器；
- `build_high.py` / `build_medium.py` / `build_low.py`：三档构建；
- `test_high.py` / `test_medium.py` / `test_low.py`：基于 Playwright + TurboWarp 的无头回归测试。

### 本地验证

测试脚本需要本地静态服务把 `CutTheRope/build` 挂到 `http://127.0.0.1:8770`：

```powershell
Toolbox\py.bat CutTheRope\tools\serve_build.py
```

另开终端运行测试：

```powershell
Toolbox\py.bat CutTheRope\tools\test_high.py
Toolbox\py.bat CutTheRope\tools\test_medium.py
Toolbox\py.bat CutTheRope\tools\test_low.py
```

测试覆盖 1-1 切绳过关、1-2 多绳、1-1 至 1-10 关卡切换、1-5 泡泡关完整流程等，通过标准为输出 `errors 0`。

## Monument Valley 复刻说明

当前主要还原 **Prelude** 章节，使用原版 GLB / Texture2D / `.mat` / `.anim` / IL2CPP 导出作为依据，工具链包含：

- `build_prelude.py`：生成 `build/prelude/prelude.sb3`；
- `shot.py` / `cmp_stage.py` / `validate_all.py`：渲染截图、阶段误差对比与综合校验；
- `export_obj.py`、`mvgeo.py`、`mvbg.py`、`bake_*` 等：模型、几何、光照、贴图与烘焙工具。

> 文件级快照机制（`backups/` 目录与 `snapshot.py`）已退役，版本管理统一由 Git 接管。

### 验证闭环

修改 `Monument Valley/tools/` 或重建 `build/prelude/` 之前，先把当前可用状态 `git commit` 一次（改前先提交），再依次执行：

```powershell
# 1. 改动后依次验证（shot.py 依赖 8766 端口的 serve.py）
Toolbox\py.bat "Monument Valley\tools\export_obj.py"
Toolbox\py.bat "Monument Valley\tools\build_prelude.py"
Toolbox\py.bat "Monument Valley\tools\shot.py"
Toolbox\py.bat "Monument Valley\tools\cmp_stage.py"
Toolbox\py.bat "Monument Valley\tools\validate_all.py"
```

规则：整幅误差不得高于上一个已提交版本；变差即回滚（`git checkout <commit> -- <path>`），不做叠加式修补。详细约束见 [AGENTS.md](AGENTS.md) 和 [.trae/rules/project_rules.md](.trae/rules/project_rules.md)。

## 其他项目

- **Flappy**：`Flappy/Flappy.sb3` 为可玩工程，`Flappy/flappy/` 保存从原版 SWF 拆出的图片、SVG 形状、字体、文本和音效素材。
- **ZombiegalKawaii（崩坏学园 1 / Zombiegal Kawaii）**：米哈游早期作品《崩坏学园 1》的复刻，`ZombiegalKawaii/ZombiegalKawaii.sb3` 为可玩工程，`ZombiegalKawaii/resource/` 保存对应图片、字体、音频等资源。

## 开发约定

- 只使用原版资产与反编译结果作为事实来源，不按截图采样贴图或拟合参数；无法避免的近似需单独说明误差与影响范围。
- 改前先提交：修改 `Monument Valley/tools/` 或重建 `build/prelude/` 前先 `git commit` 当前可用状态，跑偏用 `git checkout <commit> -- <path>` 回滚。
- 每次改动渲染或几何后执行完整验证闭环，误差变差立即回滚。
- 大体积逆向工具、构建缓存、临时截图、Trae 分享包与 Toolbox/bin 不纳入 Git（见 [.gitignore](.gitignore)）。

## License

[MIT License](LICENSE) © 2026 Kifary
