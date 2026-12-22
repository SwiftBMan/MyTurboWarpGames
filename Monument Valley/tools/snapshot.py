"""修改前的整目录快照。

用途：在改动 tools/ 或重新构建之前，把「当前可用状态」原样存一份，
以便跑偏时整目录回滚，而不是在坏结果上继续叠补丁。

内容：
  * tools/*.py                  —— 导出、构建、验证脚本
  * build/prelude/*.obj/.mtl    —— 当前几何
  * build/prelude/*.json        —— 路径、动态光照、提示布局等数据
  * build/prelude/*.png         —— 图集与背景
  * build/prelude/prelude.sb3   —— 当前工程

用法（工程根 = Monument Valley/）：
  .venv\\Scripts\\python.exe tools\\snapshot.py
输出：
  build/backup/<YYYYmmdd_HHMMSS>/
"""
import shutil
import time
from pathlib import Path

import mvpaths

SRC = mvpaths.ROOT
DST = mvpaths.BUILD / "backup" / time.strftime("%Y%m%d_%H%M%S")
SUFFIXES = {".obj", ".mtl", ".json", ".png", ".sb3"}

DST.mkdir(parents=True, exist_ok=False)

count = 0
for path in sorted((SRC / "tools").glob("*.py")):
    shutil.copy2(path, DST / path.name)
    count += 1

for path in sorted(mvpaths.BUILD.iterdir()):
    if path.is_file() and path.suffix in SUFFIXES:
        shutil.copy2(path, DST / path.name)
        count += 1

size = sum(p.stat().st_size for p in DST.iterdir()) / 1024.0 / 1024.0
print("snapshot: %s  (%d files, %.1f MB)" % (DST, count, size))
