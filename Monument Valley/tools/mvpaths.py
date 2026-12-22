"""项目内统一路径。所有脚本通过这里定位工程，不再依赖临时目录。"""
import atexit
import shutil
from pathlib import Path

ROOT = Path(__file__).resolve().parent.parent          # Monument Valley/
BUILD = ROOT / "build" / "prelude"                     # sb3 与全部中间产物
ASSETS = ROOT / "assets"                               # 构建用模板等
REF = ROOT / "ref"                                     # 原版截图 ref1-3.png
SHOTS = ROOT / "build" / "shots"                       # 实机验证截图
GLB = ROOT / "iOS" / "AssetRipper_Export" / "Assets" / "SceneHierarchyObject" / "Prelude Export.glb"
UNITY_ASSETS = ROOT / "iOS" / "AssetRipper_UnityProject" / "ExportedProject" / "Assets"
IL2CPP_ASSETS = ROOT / "iOS" / "AssetRipper_UnityProject_IL2CPP" / "ExportedProject" / "Assets"

BUILD.mkdir(parents=True, exist_ok=True)
SHOTS.mkdir(parents=True, exist_ok=True)


def temp_project(prefix="test"):
    """给 playwright 用的临时工程副本，返回文件名（与 prelude.sb3 同目录，供本地服务加载）。

    每次调用先清掉上一轮遗留的副本，脚本退出时自动删除自己那份 —— 否则
    build/prelude 里会攒下几十个 2.7MB 的同名快照。
    """
    for p in BUILD.glob("*.sb3"):
        if p.name != "prelude.sb3":
            try:
                p.unlink()
            except OSError:
                pass
    dst = BUILD / ("%s_%d.sb3" % (prefix, __import__("time").time()))
    shutil.copyfile(BUILD / "prelude.sb3", dst)
    atexit.register(lambda: dst.unlink(missing_ok=True))
    return dst.name
