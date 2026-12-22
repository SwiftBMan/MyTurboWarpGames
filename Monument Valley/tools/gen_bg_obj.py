"""Build a full-screen background quad (OBJ) for simple3D.

The quad lives in the same space the level meshes use AFTER the sb3 model
transform, i.e. it can be drawn with an identity modelToWorld matrix.
Vertices are pre-transformed so that the orthographic camera maps them exactly
onto the stage (the horizontal half-extent is the stage aspect from mvgeo).
"""
import math, os

from mvpaths import BUILD
import mvgeo
OUT = str(BUILD)
ASPECT = mvgeo.ASPECT
CAM_PITCH, CAM_YAW, CAM_Z = 35.264, 225.0, -2.0
Z_VIEW = -2.9          # farther than the level (level z_view ~ -1.5..-2.5)


def rot_x(deg):
    c, s = math.cos(math.radians(deg)), math.sin(math.radians(deg))
    return [[1, 0, 0], [0, c, -s], [0, s, c]]


def rot_y(deg):
    c, s = math.cos(math.radians(deg)), math.sin(math.radians(deg))
    return [[c, 0, s], [0, 1, 0], [-s, 0, c]]


def mul(a, b):
    return [[sum(a[i][k]*b[k][j] for k in range(3)) for j in range(3)] for i in range(3)]


R = mul(rot_x(CAM_PITCH), rot_y(CAM_YAW))
RT = [[R[j][i] for j in range(3)] for i in range(3)]


def to_obj(vx, vy):
    vz = Z_VIEW - CAM_Z     # view-space z minus camera offset (CAM_Z is applied later)
    # q = R^-1 * (vx, vy, vz)
    q = [sum(RT[i][j] * (vx, vy, vz)[j] for j in range(3)) for i in range(3)]
    return q


# screen corners in view space
corners = [
    (-ASPECT, -1.0),   # bottom-left
    (ASPECT, -1.0),    # bottom-right
    (ASPECT, 1.0),     # top-right
    (-ASPECT, 1.0),    # top-left
]
uvs = [(0.0, 0.0), (1.0, 0.0), (1.0, 1.0), (0.0, 1.0)]
verts = [to_obj(x, y) for x, y in corners]

lines = ['# background plate quad', 'mtllib bg.mtl', 'o bg']
for q in verts:
    lines.append('v %.6f %.6f %.6f 1 1 1' % (q[0], q[1], q[2]))
for u, v in uvs:
    lines.append('vt %.6f %.6f' % (u, v))
lines.append('usemtl bg')
lines.append('f 1/1 2/2 3/3')
lines.append('f 1/1 3/3 4/4')
open(os.path.join(OUT, 'bg.obj'), 'w', newline='\n').write('\n'.join(lines) + '\n')
open(os.path.join(OUT, 'bg.mtl'), 'w', newline='\n').write(
    'newmtl bg\nKd 1 1 1\nKa 0 0 0\nKs 0 0 0\nd 1\nillum 1\n\n')
print('bg.obj verts:')
for q in verts:
    print('  %.5f %.5f %.5f' % tuple(q))
