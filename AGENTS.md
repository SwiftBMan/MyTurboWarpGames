# AGENTS.md

本仓库含多个 TurboWarp 小游戏；当前主要工作在 `Monument Valley/`（纪念碑谷复刻）。

## 硬性约束

1. **改前备份**：修改 `Monument Valley/tools/` 或重建 `build/prelude/` 之前，先运行

   ```
   Monument Valley/.venv/Scripts/python.exe tools/snapshot.py
   ```

   快照写入 `Monument Valley/build/prelude/backup/<时间戳>/`。快照只增不改；
   跑偏时整目录回滚，禁止在坏结果上叠补丁。

2. **事实来源**：只用原版资产（场景 GLB、Texture2D、.mat、.anim、IL2CPP 导出）。
   禁止从截图取像素生成贴图，禁止按截图拟合颜色/位置参数。
   无法避免的近似必须单独计量（误差数值、影响区域）并在交付说明中列出。

3. **验证闭环**：每次改动渲染或几何后依次执行，整幅误差不得高于快照版本，变差即回滚：

   ```
   python tools/export_obj.py
   python tools/build_prelude.py
   python tools/shot.py
   python tools/cmp_stage.py
   python tools/validate_all.py
   ```

4. **禁止事项**：不新增原版不存在的几何、光晕、贴花、背景元素；不用 `_cull_down`
   删面、flatten 恒色等补丁替代原版行为；研究未完成时不做局部修改。

详细规则见 `.trae/rules/project_rules.md`。
