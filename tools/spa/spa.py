#!/usr/bin/env python3
"""Unpack and pack SPL particle files (.spa), such as battle move particles.

    spa.py unpack <in.spa> <dir>    write particles.json and texture_N.png
    spa.py pack <dir> <out.spa>     the reverse

particles.json follows the structs in lib/spl/include/spl_resource.h. Fixed
point values are written as decimals and colours as [r, g, b] from 0 to 31.
A resource has the optional sections (scaleAnim, gravity, ...) that it lists.
A texture without a "palette" gets one built from its PNG.
"""

import argparse
import json
import pathlib
import struct

from PIL import Image

EMISSION_TYPES = [
    'point', 'sphereSurface', 'circleBorder', 'circleBorderUniform', 'sphere', 'circle',
    'cylinderSurface', 'cylinder', 'hemisphereSurface', 'hemisphere',
]
DRAW_TYPES = ['billboard', 'directionalBillboard', 'polygon', 'directionalPolygon']

# Each struct is a list of (type, name). Types: a struct format character, 'fx' (fx16),
# 'FX' (fx32), 'vfx'/'VFX' (vectors of those), 'rgb', or a list of (bits, name) preceded by
# the format character of the unit that holds them.
HEADER = [
    (('I', [(4, 'emissionType'), (2, 'drawType'), (2, 'circleAxis'), (5, None), (1, 'randomInitAngle'),
            (1, 'selfMaintaining'), (1, 'followEmitter'), (1, None), (2, 'polygonRotAxis'),
            (1, 'polygonReferencePlane'), (1, 'randomizeLoopedAnim'), (1, 'drawChildrenFirst'),
            (1, 'hideParent'), (1, 'useViewSpace'), (6, None), (1, 'hasFixedPolygonID'),
            (1, 'childHasFixedPolygonID')]), None),
    ('VFX', 'emitterBasePos'), ('FX', 'emissionCount'), ('FX', 'radius'), ('FX', 'length'),
    ('vfx', 'axis'), ('rgb', 'color'), ('FX', 'initVelPosAmplifier'), ('FX', 'initVelAxisAmplifier'),
    ('FX', 'baseScale'), ('fx', 'aspectRatio'), ('H', 'startDelay'), ('h', 'minRotation'),
    ('h', 'maxRotation'), ('H', 'initAngle'), ('H', 'reserved'), ('H', 'emitterLifeTime'),
    ('H', 'particleLifeTime'),
    ('B', 'randomBaseScale'), ('B', 'randomLifeTime'), ('B', 'randomInitVel'), ('B', 'randomPadding'),
    ('B', 'emissionInterval'), ('B', 'baseAlpha'), ('B', 'airResistance'), ('B', 'textureIndex'),
    (('I', [(8, 'loopFrames'), (16, 'dbbScale'), (2, 'textureTileCountS'), (2, 'textureTileCountT'),
            (3, 'scaleAnimDir'), (1, 'dpolFaceEmitter')]), None),
    (('I', [(1, 'flipTextureS'), (1, 'flipTextureT'), (30, 'miscPadding')]), None),
    ('fx', 'polygonX'), ('fx', 'polygonY'), ('I', 'userData'),
]
SECTIONS = [  # (flag bit, name, struct)
    (8, 'scaleAnim', [('fx', 'start'), ('fx', 'mid'), ('fx', 'end'), ('B', 'curveIn'), ('B', 'curveOut'),
                      ('H', 'loop'), ('H', 'padding')]),
    (9, 'colorAnim', [('rgb', 'start'), ('rgb', 'end'), ('B', 'curveIn'), ('B', 'curvePeak'), ('B', 'curveOut'),
                      ('B', 'curvePadding'),
                      (('H', [(1, 'randomStartColor'), (1, 'loop'), (1, 'interpolate'), (13, 'flagPadding')]), None),
                      ('H', 'padding')]),
    (10, 'alphaAnim', [(('H', [(5, 'start'), (5, 'mid'), (5, 'end'), (1, 'alphaPadding')]), None),
                       (('H', [(8, 'randomRange'), (1, 'loop'), (7, 'flagPadding')]), None),
                       ('B', 'curveIn'), ('B', 'curveOut'), ('H', 'padding')]),
    (11, 'texAnim', [('8B', 'textures'), ('B', 'frameCount'), ('B', 'step'),
                     (('H', [(1, 'randomizeInit'), (1, 'loop'), (14, 'flagPadding')]), None)]),
    (16, 'childResource', [
        (('H', [(1, 'usesBehaviors'), (1, 'hasScaleAnim'), (1, 'hasAlphaAnim'), (2, 'rotationType'),
                (1, 'followEmitter'), (1, 'useChildColor'), (2, 'drawType'), (2, 'polygonRotAxis'),
                (1, 'polygonReferencePlane'), (4, 'flagPadding')]), None),
        ('fx', 'randomInitVelMag'), ('fx', 'endScale'), ('H', 'lifeTime'), ('B', 'velocityRatio'),
        ('B', 'scaleRatio'), ('rgb', 'color'), ('B', 'emissionCount'), ('B', 'emissionDelay'),
        ('B', 'emissionInterval'), ('B', 'texture'),
        (('I', [(2, 'textureTileCountS'), (2, 'textureTileCountT'), (1, 'flipTextureS'), (1, 'flipTextureT'),
                (1, 'dpolFaceEmitter'), (25, 'miscPadding')]), None)]),
    (24, 'gravity', [('vfx', 'magnitude'), ('H', 'padding')]),
    (25, 'random', [('vfx', 'magnitude'), ('H', 'applyInterval')]),
    (26, 'magnet', [('VFX', 'target'), ('fx', 'force'), ('H', 'padding')]),
    (27, 'spin', [('H', 'angle'), ('H', 'axis')]),
    (28, 'collisionPlane', [('FX', 'y'), ('fx', 'elasticity'), ('H', 'collisionType')]),
    (29, 'convergence', [('VFX', 'target'), ('fx', 'force'), ('H', 'padding')]),
]
HAS_ROTATION = 1 << 12

FORMATS = {'a3i5': 1, 'pltt4': 2, 'pltt16': 3, 'pltt256': 4, 'a5i3': 6, 'direct': 7}
FORMAT_NAMES = {v: k for k, v in FORMATS.items()}
MAX_COLORS = {'a3i5': 32, 'pltt4': 4, 'pltt16': 16, 'pltt256': 256, 'a5i3': 8}


def color_to_list(c):
    return [c & 31, c >> 5 & 31, c >> 10 & 31]


def color_from_list(c):
    return c[0] | c[1] << 5 | c[2] << 10


class Reader:
    def __init__(self, data):
        self.data, self.pos = data, 0

    def take(self, fmt):
        v = struct.unpack_from('<' + fmt, self.data, self.pos)
        self.pos += struct.calcsize('<' + fmt)
        return v if len(v) > 1 else v[0]


def read_struct(r, spec):
    out = {}
    for kind, name in spec:
        if isinstance(kind, tuple):
            value = r.take(kind[0])
            for bits, field in kind[1]:
                if field:
                    out[field] = value & ((1 << bits) - 1)
                value >>= bits
        elif kind == 'rgb':
            out[name] = color_to_list(r.take('H'))
        elif kind in ('fx', 'FX'):
            out[name] = r.take('h' if kind == 'fx' else 'i') / 4096
        elif kind in ('vfx', 'VFX'):
            out[name] = [v / 4096 for v in r.take('3h' if kind == 'vfx' else '3i')]
        else:
            v = r.take(kind)
            out[name] = list(v) if isinstance(v, tuple) else v
    return {k: v for k, v in out.items() if not (v == 0 and 'adding' in k)}


def write_struct(spec, src):
    known = set()
    out = b''
    for kind, name in spec:
        if isinstance(kind, tuple):
            value = shift = 0
            for bits, field in kind[1]:
                if field:
                    known.add(field)
                    v = src.get(field, 0)
                    if not 0 <= v < 1 << bits:
                        raise ValueError(f'{field} = {v} does not fit in {bits} bits')
                    value |= v << shift
                shift += bits
            out += struct.pack('<' + kind[0], value)
            continue
        known.add(name)
        if kind == 'rgb':
            out += struct.pack('<H', color_from_list(src[name]))
        elif kind in ('fx', 'FX'):
            out += struct.pack('<h' if kind == 'fx' else '<i', round(src[name] * 4096))
        elif kind in ('vfx', 'VFX'):
            out += struct.pack('<3h' if kind == 'vfx' else '<3i', *(round(v * 4096) for v in src[name]))
        elif kind == '8B':
            out += struct.pack('<8B', *src[name])
        else:
            out += struct.pack('<' + kind, src.get(name, 0))
    unknown = set(src) - known
    if unknown:
        raise ValueError(f'unknown fields: {", ".join(sorted(unknown))}')
    return out


def read_resource(r):
    flags = struct.unpack_from('<I', r.data, r.pos)[0]
    res = read_struct(r, HEADER)
    res['emissionType'] = EMISSION_TYPES[res['emissionType']]
    res['drawType'] = DRAW_TYPES[res['drawType']]
    res['hasRotation'] = int(bool(flags & HAS_ROTATION))
    for bit, name, spec in SECTIONS:
        if flags >> bit & 1:
            res[name] = read_struct(r, spec)
    return res


def write_resource(res):
    res = dict(res)
    res['emissionType'] = EMISSION_TYPES.index(res['emissionType'])
    res['drawType'] = DRAW_TYPES.index(res['drawType'])
    extra = HAS_ROTATION if res.pop('hasRotation') else 0
    body = b''
    for bit, name, spec in SECTIONS:
        if name in res:
            extra |= 1 << bit
            body += write_struct(spec, res.pop(name))
    header = write_struct(HEADER, res)
    flags = struct.unpack_from('<I', header)[0] | extra
    return struct.pack('<I', flags) + header[4:] + body


def decode_texels(fmt, data, count):
    """Return (palette index, alpha 0-255) for every texel."""
    if fmt == 'a3i5':
        return [(b & 31, (b >> 5) * 255 // 7) for b in data[:count]]
    if fmt == 'a5i3':
        return [(b & 7, (b >> 3) * 255 // 31) for b in data[:count]]
    bpp = {'pltt4': 2, 'pltt16': 4, 'pltt256': 8}[fmt]
    return [(data[i * bpp // 8] >> i * bpp % 8 & (1 << bpp) - 1, 255) for i in range(count)]


def scale_color(c):
    return tuple(round(v * 255 / 31) for v in c)


def read_texture(r, path):
    start = r.pos
    magic, param, size, pal_off, pal_size, unused0, unused1, total = r.take('8I')
    tex = {
        'format': FORMAT_NAMES[param & 15],
        'width': 8 << (param >> 4 & 15),
        'height': 8 << (param >> 8 & 15),
        'repeat': param >> 12 & 3,
        'flip': param >> 14 & 3,
        'transparentColor0': param >> 16 & 1,
    }
    if param >> 17 & 1:
        tex['sharedTexture'] = param >> 18 & 255
    data = r.data[start + 32:start + 32 + size]
    if pal_size:
        tex['palette'] = [color_to_list(c) for c in struct.unpack_from(f'<{pal_size // 2}H', r.data, start + pal_off)]
    if 'sharedTexture' not in tex:
        count = tex['width'] * tex['height']
        if tex['format'] == 'direct':
            pixels = [(*scale_color(color_to_list(c)), 255 * (c >> 15)) for c in struct.unpack_from(f'<{count}H', data)]
        else:
            pal = [scale_color(c) for c in tex['palette']]
            pixels = []
            for index, alpha in decode_texels(tex['format'], data, count):
                if index == 0 and tex['transparentColor0'] and tex['format'].startswith('pltt'):
                    alpha = 0
                pixels.append((*(pal[index] if index < len(pal) else (0, 0, 0)), alpha))
        image = Image.new('RGBA', (tex['width'], tex['height']))
        image.putdata(pixels)
        image.save(path)
    r.pos = start + total
    return tex


def write_texture(tex, path):
    fmt, width, height = tex['format'], tex['width'], tex['height']
    param = (FORMATS[fmt] | (width.bit_length() - 4) << 4 | (height.bit_length() - 4) << 8
             | tex['repeat'] << 12 | tex['flip'] << 14 | tex['transparentColor0'] << 16)
    palette = [tuple(c) for c in tex.get('palette', [])]
    data = b''
    if 'sharedTexture' in tex:
        param |= 1 << 17 | tex['sharedTexture'] << 18
    else:
        image = Image.open(path).convert('RGBA')
        if image.size != (width, height):
            raise ValueError(f'{path} is {image.size}, expected {(width, height)}')
        pixels = [(tuple(round(v * 31 / 255) for v in p[:3]), p[3]) for p in image.getdata()]
        clear0 = fmt.startswith('pltt') and tex['transparentColor0']
        if fmt == 'direct':
            data = struct.pack(f'<{len(pixels)}H', *(color_from_list(c) | (a > 127) << 15 for c, a in pixels))
        else:
            if not palette:
                palette = [(0, 0, 0)] if clear0 else []
                palette += sorted({c for c, a in pixels if a} - set(palette if not clear0 else ()))
                if len(palette) > MAX_COLORS[fmt]:
                    raise ValueError(f'{path} has {len(palette)} colours, {fmt} allows {MAX_COLORS[fmt]}')
                palette += [(0, 0, 0)] * (MAX_COLORS[fmt] - len(palette))
            lookup = {}
            for i, c in enumerate(palette):
                if not (i == 0 and clear0):
                    lookup.setdefault(c, i)
            texels = []
            for c, a in pixels:
                if c not in lookup and a:
                    raise ValueError(f'{path}: colour {c} is not in the palette')
                index = lookup.get(c, 0)
                if fmt == 'a3i5':
                    texels.append(index | round(a * 7 / 255) << 5)
                elif fmt == 'a5i3':
                    texels.append(index | round(a * 31 / 255) << 3)
                else:
                    texels.append(index if a or not clear0 else 0)
            per_byte = {'pltt4': 4, 'pltt16': 2}.get(fmt, 1)
            bpp = 8 // per_byte
            data = bytes(sum(v << bpp * k for k, v in enumerate(texels[i:i + per_byte]))
                         for i in range(0, len(texels), per_byte))
    pal = struct.pack(f'<{len(palette)}H', *map(color_from_list, palette))
    head = struct.pack('<4s7I', b' TPS', param, len(data), 32 + len(data) if pal else 0, len(pal), 0, 0,
                       32 + len(data) + len(pal))
    return head + data + pal


def unpack(src, out):
    r = Reader(pathlib.Path(src).read_bytes())
    magic, version, res_count, tex_count, _, _, _, tex_offset, _ = r.take('4s4sHH5I')
    if magic != b' APS':
        raise ValueError(f'{src} is not a .spa file')
    out = pathlib.Path(out)
    out.mkdir(parents=True, exist_ok=True)
    resources = [read_resource(r) for _ in range(res_count)]
    if res_count and tex_count and r.pos != tex_offset:
        raise ValueError(f'{src}: resources end at {r.pos}, textures start at {tex_offset}')
    textures = [read_texture(r, out / f'texture_{i}.png') for i in range(tex_count)]
    (out / 'particles.json').write_text(json.dumps({'resources': resources, 'textures': textures}, indent=2) + '\n')


def pack(src, out):
    src = pathlib.Path(src)
    spec = json.loads((src / 'particles.json').read_text())
    resources = b''.join(write_resource(res) for res in spec['resources'])
    textures = b''.join(write_texture(t, src / f'texture_{i}.png') for i, t in enumerate(spec['textures']))
    header = struct.pack('<4s4sHH5I', b' APS', b'12_1', len(spec['resources']), len(spec['textures']), 0,
                         len(resources), len(textures), 32 + len(resources), 0)
    pathlib.Path(out).write_bytes(header + resources + textures)


def main():
    parser = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    sub = parser.add_subparsers(dest='command', required=True)
    for name, func in (('unpack', unpack), ('pack', pack)):
        p = sub.add_parser(name)
        p.add_argument('src')
        p.add_argument('out')
        p.set_defaults(func=func)
    args = parser.parse_args()
    args.func(args.src, args.out)


if __name__ == '__main__':
    main()
