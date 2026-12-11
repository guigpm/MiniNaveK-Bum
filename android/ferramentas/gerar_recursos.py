#!/usr/bin/env python3
"""Gera malhas OBJ editáveis, imagens estáticas de efeitos e áudio original."""

from math import cos, exp, pi, sin
from pathlib import Path
from random import Random
from struct import pack
from wave import open as wave_open
from zlib import compress, crc32

MAIN = Path(__file__).resolve().parents[1] / "app/src/main"
MODELS = MAIN / "assets/modelos"
EFFECTS = MAIN / "assets/efeitos"
AUDIO = MAIN / "res/raw"
PALETTE = {
    "ambar": "ec8733", "painel": "ffc477", "titanio": "99aabd",
    "grafite": "334159", "vidro": "4775ad", "reator": "64def6",
    "lima": "9bd542", "flux": "348b78", "cupula": "72a7ff",
    "verde": "339259", "asa": "234840", "turquesa": "48d4bd",
    "cinza": "736a67", "alarme": "f19566",
}


class Mesh:
    def __init__(self, name):
        self.name = name
        self.vertices = []
        self.faces = []

    def solid(self, label, outline, bottom, top, material, cap=None, bevel=.13):
        # O contorno é anti-horário no plano XY. Os anéis fecham a peça em Z.
        cx = sum(x for x, _ in outline) / len(outline)
        cy = sum(y for _, y in outline) / len(outline)
        rings = []
        for z, scale in ((bottom, 1 - bevel), (bottom + (top-bottom)*.45, 1), (top, 1 - bevel)):
            ring = []
            for x, y in outline:
                self.vertices.append((cx+(x-cx)*scale, cy+(y-cy)*scale, z))
                ring.append(len(self.vertices))
            rings.append(ring)
        self.faces.append((label, material, rings[0][::-1]))
        for a, b in zip(rings, rings[1:]):
            for i in range(len(outline)):
                j = (i+1) % len(outline)
                self.faces.append((label, material, (a[i], a[j], b[j], b[i])))
        self.faces.append((label, cap or material, rings[-1]))

    def disc(self, label, x, y, rx, ry, bottom, top, material, cap=None, sides=10):
        outline = [(x+rx*cos(i*2*pi/sides), y+ry*sin(i*2*pi/sides)) for i in range(sides)]
        self.solid(label, outline, bottom, top, material, cap)

    def write(self):
        lines = ["# Mini Nave K-Bum | geometria original do remake", "mtllib frota.mtl", f"o {self.name}"]
        lines += [f"v {x:.4f} {y:.4f} {z:.4f}" for x, y, z in self.vertices]
        group, current = None, None
        for label, material, indexes in self.faces:
            if label != group:
                lines.append(f"g {label}")
                group = label
            if material != current:
                lines.append(f"usemtl {material}")
                current = material
            triangles = ([(indexes[0], indexes[1], indexes[2]), (indexes[0], indexes[2], indexes[3])]
                         if len(indexes) == 4 else self.triangulate(indexes))
            lines += [f"f {a} {b} {c}" for a, b, c in triangles]
        (MODELS / f"{self.name}.obj").write_text("\n".join(lines) + "\n", encoding="utf-8")

    def triangulate(self, indexes):
        def turn(a, b, c):
            x, y, _ = self.vertices[a-1]
            bx, by, _ = self.vertices[b-1]
            cx, cy, _ = self.vertices[c-1]
            return (bx-x)*(cy-y)-(by-y)*(cx-x)

        remaining = list(indexes)
        normal = 1 if sum(turn(remaining[0], remaining[i], remaining[i+1])
                          for i in range(1, len(remaining)-1)) > 0 else -1
        triangles = []
        while len(remaining) > 3:
            for i, b in enumerate(remaining):
                a, c = remaining[i-1], remaining[(i+1) % len(remaining)]
                if normal * turn(a, b, c) <= 1e-7:
                    continue
                if any(all(normal * turn(x, y, p) >= -1e-7
                           for x, y in ((a,b), (b,c), (c,a)))
                       for p in remaining if p not in (a,b,c)):
                    continue
                triangles.append((a,b,c))
                remaining.pop(i)
                break
            else:
                raise ValueError(f"Contorno inválido em {self.name}")
        triangles.append(tuple(remaining))
        return triangles


def mirrored(points, side):
    if side == 1:
        return points
    return [(-x, y) for x, y in reversed(points)]


def create_fleet():
    player = Mesh("mininave-1")
    for side in (-1, 1):
        tag = "esq" if side < 0 else "dir"
        player.solid(f"asa_{tag}", mirrored([(.20,-.32),(.58,-.46),(.94,-.16),(.96,.31),
                     (.66,.68),(.27,.60)], side), .01, .20, "titanio", "titanio")
        player.solid(f"placa_{tag}", mirrored([(.37,-.24),(.65,-.26),(.82,.02),
                     (.78,.35),(.52,.50),(.35,.36)], side), .19, .28, "ambar", "painel")
        player.disc(f"exaustor_{tag}", side*.32, .61, .116, .14, .02, .22, "grafite", "reator", 7)
    player.solid("fuselagem", [(0,-.91),(.32,-.55),(.37,.23),(.20,.66),(-.20,.66),
                 (-.37,.23),(-.32,-.55)], 0, .40, "ambar", "painel")
    player.solid("cabine", [(0,-.57),(.145,-.29),(.14,.14),(-.14,.14),(-.145,-.29)],
                 .37, .53, "grafite", "vidro")

    flux = Mesh("flux")
    flux.disc("anel", 0, 0, .98, .57, -.09, .19, "flux", "lima", 14)
    flux.disc("borda", 0, -.015, .81, .45, .175, .22, "lima", "flux", 14)
    flux.disc("cupula", 0, -.10, .42, .35, .20, .52, "vidro", "cupula", 10)
    for side in (-1, 1):
        flux.disc(f"emissor_{side}", side*.66, .04, .12, .14, .205, .25, "flux", "reator", 6)

    marco = Mesh("marco")
    for side in (-1, 1):
        marco.solid(f"asa_{side}", mirrored([(.13,-.51),(.27,-.82),(.77,-.76),(.45,-.38),
                     (.65,.43),(.51,.73),(.30,.54)], side), 0, .19, "asa", "titanio")
        marco.solid(f"motor_{side}", mirrored([(.47,.03),(.59,.24),(.62,.59),(.44,.65),
                     (.37,.39)], side), .14, .30, "asa", "lima")
    marco.solid("fuselagem", [(0,-.88),(.22,-.62),(.30,.16),(.20,.63),(0,.92),(-.20,.63),
                 (-.30,.16),(-.22,-.62)], 0, .36, "verde", "lima")
    marco.disc("cabine", 0, .28, .16, .25, .34, .47, "verde", "turquesa", 8)

    boss = Mesh("chefe-2")
    for side in (-1, 1):
        boss.solid(f"asa_{side}", mirrored([(.21,-.22),(.43,-.49),(.8,-.85),(.98,-.83),
                   (.87,.36),(.71,.54),(.44,.22),(.26,.30)], side), -.02, .23, "asa", "asa")
        boss.solid(f"lamina_{side}", mirrored([(.66,-.47),(.85,-.65),(.89,-.05),(.73,.30),
                   (.61,.09)], side), .21, .32, "asa", "verde")
        boss.solid(f"canhao_{side}", mirrored([(.35,-.25),(.54,-.28),(.59,.50),(.41,.62),
                   (.33,.29)], side), .15, .38, "grafite", "titanio")
        boss.disc(f"emissor_{side}", side*.46, .48, .073, .09, .36, .41, "grafite", "alarme", 7)
    boss.solid("fuselagem", [(0,-.88),(.23,-.77),(.32,-.36),(.29,.05),(.19,.50),
               (0,1),(-.19,.50),(-.29,.05),(-.32,-.36),(-.23,-.77)], 0, .51, "asa", "titanio")
    boss.disc("cabine", 0, -.35, .18, .32, .48, .63, "grafite", "turquesa", 10)
    boss.disc("nucleo", 0, .12, .11, .16, .49, .55, "asa", "reator", 8)

    rock = Mesh("meteoro")
    rock.solid("superficie", [(-.67,-.60),(-.17,-.97),(.55,-.81),(.94,-.25),(.79,.43),
               (.29,.87),(-.40,.80),(-.89,.30)], -.25, .43, "cinza", "cinza", .28)
    for model in (player, flux, marco, boss, rock):
        model.write()
    definitions = []
    for name, color in PALETTE.items():
        rgb = " ".join(f"{int(color[i:i+2], 16)/255:.6f}" for i in (0, 2, 4))
        definitions += [f"newmtl {name}", f"Kd {rgb}", "illum 1", ""]
    (MODELS / "frota.mtl").write_text("\n".join(definitions), encoding="utf-8")


def png(path, width, height, pixels):
    def chunk(tag, data):
        return pack(">I", len(data)) + tag + data + pack(">I", crc32(tag+data))
    stride = width * 4
    raw = b"".join(b"\0" + pixels[y*stride:(y+1)*stride] for y in range(height))
    path.write_bytes(b"\x89PNG\r\n\x1a\n" +
                     chunk(b"IHDR", pack(">IIBBBBB", width, height, 8, 6, 0, 0, 0)) +
                     chunk(b"IDAT", compress(raw, 9)) + chunk(b"IEND", b""))


def create_effects():
    rng = Random(112)
    for warp in (False, True):
        w, h = 180, 320
        data = bytearray(w * h * 4)
        for _ in range(25 if warp else 46):
            x, y = rng.randrange(w), rng.randrange(h)
            color = rng.choice(((160,214,255), (255,193,130), (102,207,234)))
            length = rng.randrange(12, 43) if warp else 1
            for offset in range(min(length, h-y)):
                i = ((y+offset)*w+x)*4
                data[i:i+4] = bytes((*color, 80+int(90*offset/length)))
        png(EFFECTS / ("hiper-estatico.png" if warp else "estrelas-estaticas.png"), w, h, data)
    w, h = 32, 48
    data = bytearray(w*h*4)
    for y in range(h):
        for x in range(w):
            age = y/h
            distance = abs(x-(w-1)/2) / (w*.49)
            alpha = max(0, 1-distance/(1-.43*age)) * (1-age)**1.5
            i = (y*w+x)*4
            data[i:i+4] = bytes((255, int(220-125*age), int(128-60*age), int(alpha*225)))
    png(EFFECTS / "propulsao-estatica.png", w, h, data)


def create_audio():
    rate = 22050
    def write(name, length, sample):
        data = bytearray()
        for i in range(round(rate*length)):
            value = max(-1, min(1, sample(i/rate)))
            data.extend(pack("<h", round(value*32767)))
        with wave_open(str(AUDIO / f"{name}.wav"), "wb") as out:
            out.setparams((1, 2, rate, 0, "NONE", "not compressed"))
            out.writeframes(data)

    notes = (130.81,155.56,196,233.08,174.61,130.81,116.54,155.56)
    for name, pulse in (("tema_menu", .5), ("tema_voo", .30)):
        def music(t):
            beat = int(t/pulse)
            pos = t % pulse
            note = notes[beat % 8]
            attack = min(1, pos*52)
            lead = .17*attack*exp(-3*pos)*(sin(2*pi*note*pos)+.24*sin(4*pi*note*pos))
            bass = .105*sin(pi*notes[(beat//4*4) % 8]*t)* min(1, pos*33)*exp(-2*pos)
            return lead+bass
        write(name, 16*pulse, music)

    rng = Random(24)
    write("som_disparo", .13, lambda t: .35*exp(-27*t)*sin(2*pi*(830*t-1900*t*t)))
    write("som_impacto", .24, lambda t: .48*exp(-18*t)*(rng.uniform(-1,1)+.23*sin(2*pi*73*t)))
    write("som_salto", .64, lambda t: .40*sin(pi*t/.64)*sin(2*pi*(155*t+380*t*t)))


if __name__ == "__main__":
    for directory in (MODELS, EFFECTS, AUDIO):
        directory.mkdir(parents=True, exist_ok=True)
    create_fleet()
    create_effects()
    create_audio()
