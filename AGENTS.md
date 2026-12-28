# AGENTS.md

本仓库含多个 TurboWarp 小游戏；当前主要工作在 `Monument Valley/`（纪念碑谷复刻）。

## 硬性约束

1. **改前先提交（Git 即快照）**：版本管理完全由 Git 接管，不再使用文件级整目录快照
   （`Monument Valley/backups/` 与 `tools/snapshot.py` 已退役）。修改 `Monument Valley/tools/`
   或重建 `build/prelude/` 之前，先把当前可用状态提交一次（`git commit`）；跑偏时用
   `git checkout <commit> -- <path>` 回滚，禁止在坏结果上叠补丁。

   > 全仓库统一用 `Toolbox/` 里内置的 Python 3.12 环境跑脚本，不再依赖全局 python 或项目内 .venv：
   > Windows 用 `Toolbox\py.bat <脚本>`，macOS 用 `./Toolbox/py.command <脚本>`，
   > 自检用 `Toolbox/env_check.py`。详见 `Toolbox/使用说明.txt`。

2. **事实来源**：只用原版资产（场景 GLB、Texture2D、.mat、.anim、IL2CPP 导出）。
   禁止从截图取像素生成贴图，禁止按截图拟合颜色/位置参数。
   无法避免的近似必须单独计量（误差数值、影响区域）并在交付说明中列出。

3. **验证闭环**：每次改动渲染或几何后依次执行，整幅误差不得高于上一个已提交版本，变差即回滚：

   ```
   python tools/export_obj.py
   python tools/build_prelude.py
   python tools/shot.py
   python tools/cmp_stage.py
   python tools/validate_all.py
   ```

4. **禁止事项**：不新增原版不存在的几何、光晕、贴花、背景元素；不用 `_cull_down`
   删面、flatten 恒色等补丁替代原版行为；研究未完成时不做局部修改。

5. **及时提交**：每完成一个功能或修复（并通过验证后），按功能拆分提交到 Git，
   写清提交说明；必要时推送到远端。不要把多个未验证的大改动积压在工作区，
   确保出问题时可以快速回滚到上一个可用提交。提交前确认不包含被 `.gitignore`
   排除的大体积目录或临时产物。

6. **分发包架构（站点包）**：给学员/老师的免安装站点包按以下分工，不要混：
   - **运行时二进制全局共享**：`SiteRuntime/`（win64/win32/mac-x64 免安装 Python，
     二进制走 Git LFS，标准库 .py 仍为文本）。所有子项目的站点启动脚本统一引用
     `../SiteRuntime/<平台>/python(.exe|3.12)`，不要在项目内再内嵌一份 runtime。
   - **打包脚本随项目走**：每个子项目在自己的 `tools/pack_*.py` 里定义"打哪些目录、
     zip 叫什么"。不抽成全局通用打包器——各项目要打包的内容差异大，抽全局会变成
     堆满条件分支的过度设计。当前只有 `CutTheRope/tools/pack_course_release.py`。
   - **产物不入库**：打包输出到各项目的 `dist/`（已在 .gitignore），zip 本身不进
     Git；要分发时手动传到 GitHub Release（免费、不计 LFS 配额）。

详细规则见 `.trae/rules/project_rules.md`。
