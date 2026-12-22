# -*- coding: utf-8 -*-
"""在 reverse/ 中生成适合复刻查阅的参考资料：
    - game_classes.json : 过滤掉第三方 SDK 后的类（父类/实例变量/方法/IMP 地址）
    - game_methods.txt  : 人类可读的类-方法-地址清单（Ghidra 反编译对照用）
    - asset_references.json : 二进制字符串里引用的资源文件名（按扩展名分类）
"""
import json
import os
import re

ROOT = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
REV = os.path.join(ROOT, "reverse")

EXCLUDE_PREFIXES = (
    "BCOV", "BIT", "Flurry", "IMA", "GAD", "OL", "Mixpanel", "MPC", "BSInterstitial",
    "BannerSystems", "BaseBanner", "MoreGames", "CurtainBanner", "AdditionalParameters",
    "Rollbar", "OtherLevels", "OpenUDID", "GKAchievement", "HCYoutube", "YouTube", "VP",
    "VideoPlayer", "GalleryController", "ImageLoader", "Episode", "PlaylistView",
)
EXCLUDE_NAMES = {
    "Reachability", "Application", "Device", "DeviceUUID", "Preferences",
    "PeriodicalUpdateDispatcher", "ReviewRequestDelegate", "InAppIdsConverter", "PostLinkData",
    "Lift", "Slider", "Scrollbar", "BulletScrollbar", "ScrollableContainer", "HLiftScrollbar",
    "Popup", "BluePopup", "NotificationPermissionsPopup", "SuperpowersPopup",
    "SuperpowersBuyPopup", "SuperpowersInfoPopup", "SuperpowerTip", "FreeSuperpowersPopup",
    "Free114SuperpowersPopup", "BaseBuyPopup", "PackBuyPopup", "SeasonBuyPopup", "DailyReward",
    "DailyRewardContent", "DailyRewardPopup", "DailyRewardServerConfig", "ServerConfigManager",
    "UpdateChecker", "SocialNetworksRequester", "InAppPurchase", "GameCenter",
    "CTRStoreProductViewController", "FirstTimeSale", "SaleTag", "FreeSuperpowersChecker",
    "Accelerometer", "MovieMgr", "ScrollingBack",
}


def main():
    classes = json.load(open(os.path.join(REV, "objc_classes.json"), encoding="utf-8"))
    game = [c for c in classes if not c["name"].startswith(EXCLUDE_PREFIXES) and c["name"] not in EXCLUDE_NAMES]
    with open(os.path.join(REV, "game_classes.json"), "w", encoding="utf-8") as f:
        json.dump(game, f, ensure_ascii=False, indent=1)

    lines = []
    for c in sorted(game, key=lambda x: x["name"]):
        lines.append("=== %s : %s ===" % (c["name"], c["superclass"]))
        if c["ivars"]:
            lines.append("  ivars: " + ", ".join(
                "%s(%s)" % (i["name"], i["type"]) for i in c["ivars"]))
        for m in c["methods"]:
            lines.append("  -%-60s imp=0x%x  types=%s" % (m["selector"], m["imp"], m["types"]))
    with open(os.path.join(REV, "game_methods.txt"), "w", encoding="utf-8") as f:
        f.write("\n".join(lines))

    cs = open(os.path.join(REV, "cstrings.txt"), encoding="utf-8").read().split("\n")
    cf = json.load(open(os.path.join(REV, "cfstrings.json"), encoding="utf-8"))
    alls = set(cs) | {x["string"] for x in cf}
    pat = re.compile(r"^[\w\-./@ ]+\.(?:raw|caf|xml|png|jpeg|jpg|ttf|mp4|dat|plist|mom|omo|wav|mp3)$", re.I)
    by_ext = {}
    for s in sorted(alls):
        t = s.strip()
        if pat.match(t):
            ext = os.path.splitext(t)[1].lower()
            by_ext.setdefault(ext, []).append(t)
    with open(os.path.join(REV, "asset_references.json"), "w", encoding="utf-8") as f:
        json.dump({"count": sum(len(v) for v in by_ext.values()), "byExtension": by_ext},
                  f, ensure_ascii=False, indent=1)
    print("game classes:", len(game), "methods:", sum(len(c["methods"]) for c in game),
          "asset refs:", sum(len(v) for v in by_ext.values()))


if __name__ == "__main__":
    main()
