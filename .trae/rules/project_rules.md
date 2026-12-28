# Monument Valley 复刻项目规则

适用于 `Monument Valley/` 下的全部工作。

## 1. 改前先提交（Git 即快照）

- 版本管理完全由 Git 接管，**不再使用文件级整目录快照**（`Monument Valley/backups/`
  与 `tools/snapshot.py` 已退役）。修改 `Monument Valley/tools/` 或重新生成
  `build/prelude/` 之前，先把当前可用状态 `git commit` 一次；跑偏时用
  `git checkout <commit> -- <path>` 回滚，禁止在坏结果上继续叠补丁。

- 全仓库统一用 `Toolbox/` 内置 Python 3.12 环境：Windows `Toolbox\py.bat <脚本>`，
  macOS `./Toolbox/py.command <脚本>`；下文 `python xxx.py` 一律用它们替代。

- 一次只改一个主题（几何 / 光照 / 贴图 / 交互），每改完立即验证并提交。

## 2. 事实来源

- 只用原版资产作依据：场景 GLB、Texture2D、.mat、.anim、IL2CPP 导出。
- 禁止从截图取像素生成贴图，禁止按截图拟合颜色/位置参数。
- 无法避免的近似必须单独计量（误差数值、影响区域），并在交付说明中列出。

## 3. 验证闭环

每次改动渲染或几何后依次执行，整幅误差不得高于上一个已提交版本：

```
python tools/export_obj.py
python tools/build_prelude.py
python tools/shot.py
python tools/cmp_stage.py
python tools/validate_all.py
```

`shot.py` 依赖 8766 端口的本地静态服务（serve.py）。变差就回滚，不做叠加式修补。

## 4. 禁止事项

- 不新增原版不存在的几何、光晕、贴花、背景元素。
- 不用 `_cull_down` 之类手工删面替代原版背面剔除，不用 flatten 恒色替代图集。
- 不在研究未完成时做局部修改；不确定处先查原版资产，不猜。
