import sys
sys.path.insert(0, "tools")
import export_chapter as E

docs, gos, tfs = E.parse_scene(E.SCENES["Intro Export"])

# animationCurve 3791
if 3791 in docs:
    typ, body = docs[3791]
    print(f"animationCurve 3791 type={typ}")
    print(body[:2000])
else:
    print("3791 not found")

# Also check 3790 (TowerRotator's curve)
if 3790 in docs:
    typ, body = docs[3790]
    print(f"\nanimationCurve 3790 type={typ}")
    print(body[:2000])
