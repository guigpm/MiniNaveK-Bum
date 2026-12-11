#!/usr/bin/env python3
"""Gera malhas OBJ editáveis, imagens estáticas de efeitos."""

from math import cos, pi, sin
from pathlib import Path
from random import Random
from struct import pack
from zlib import compress, crc32

MAIN = Path(__file__).resolve().parents[1] / "app/src/main"
MODELS = MAIN / "assets/modelos"
EFFECTS = MAIN / "assets/efeitos"
PALETTE = {
    "ambar": "ec8733", "painel": "ffc477", "titanio": "99aabd",
    "grafite": "334159", "vidro": "4775ad", "reator": "64def6",
    "lima": "9bd542", "flux": "348b78", "cupula": "72a7ff",
    "verde": "339259", "asa": "234840", "turquesa": "48d4bd",
    "cinza": "736a67", "alarme": "f19566",
    "ceramica": "e0e9ec", "cobalto": "376aca", "violeta": "844caa",
    "ouro": "d1a64b", "ferrugem": "a2483f", "bronze": "986b45",
}


class Mesh:
    def __init__(self, name):
        self.name = name
        self.vertices = []
        self.faces = []
        self.mounts = []

    def mount(self, group, x, y, z):
        self.mounts.append((group, (x, y, z)))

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
        lines += [f"v {x:.4f} {y:.4f} {z:.4f}" for _, (x, y, z) in self.mounts]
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
        for index, (group, _) in enumerate(self.mounts, len(self.vertices) + 1):
            lines += [f"g {group}", f"p {index}"]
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
        player.mount("propulsao", side*.32, .61, .22)
    player.solid("fuselagem", [(0,-.91),(.32,-.55),(.37,.23),(.20,.66),(-.20,.66),
                 (-.37,.23),(-.32,-.55)], 0, .40, "ambar", "painel")
    player.solid("cabine", [(0,-.57),(.145,-.29),(.14,.14),(-.14,.14),(-.145,-.29)],
                 .37, .53, "grafite", "vidro")
    player.mount("disparo", 0, -.91, .40)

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
    create_later_fleet()
    definitions = []
    for name, color in PALETTE.items():
        rgb = " ".join(f"{int(color[i:i+2], 16)/255:.6f}" for i in (0, 2, 4))
        definitions += [f"newmtl {name}", f"Kd {rgb}", "illum 1", ""]
    (MODELS / "frota.mtl").write_text("\n".join(definitions), encoding="utf-8")


def create_later_fleet():
    hybrid = Mesh("mininave-2")
    alien = Mesh("mininave-3")
    for side in (-1, 1):
        tag = "esq" if side < 0 else "dir"
        hybrid.solid(f"asa_{tag}", mirrored([(.16,-.37),(.67,-.54),(.98,-.22),(1,.37),(.62,.78),(.24,.58)], side),
                     0, .23, "titanio", "ambar")
        hybrid.solid(f"liga_{tag}", mirrored([(.35,-.52),(.59,-.70),(.76,-.38),(.74,.17),(.59,.43),(.40,.29)], side),
                     .18, .37, "asa", "turquesa")
        hybrid.disc(f"motor_{tag}", .43*side, .51, .15, .22, .14, .33, "grafite", "reator", 8)
        hybrid.mount("propulsao", .43*side, .51, .33)
        hybrid.mount("disparo", .59*side, -.70, .37)
        alien.solid(f"delta_{tag}", mirrored([(.13,-.68),(.80,.13),(1,.42),(.61,.74),(.27,.59)], side),
                    0, .29, "bronze", "ambar")
        alien.solid(f"lançador_{tag}", mirrored([(.14,-1),(.36,-.96),(.47,.05),(.39,.31),(.22,.09)], side),
                    .19, .42, "grafite", "turquesa")
        alien.disc(f"propulsor_{tag}", .48*side, .46, .14, .21, .26, .42, "grafite", "reator", 8)
        alien.mount("propulsao", .48*side, .46, .42)
        alien.mount("disparo", .17*side, -.97, .42)
        alien.mount("disparo", .33*side, -.94, .42)
    hybrid.solid("fuselagem", [(0,-.99),(.27,-.46),(.31,.39),(.14,.65),(-.14,.65),(-.31,.39),(-.27,-.46)],
                 .02, .44, "ambar", "painel")
    hybrid.disc("cabine", 0, -.25, .14, .25, .42, .54, "vidro", "cupula")
    alien.solid("fuselagem", [(0,-.97),(.33,.10),(.24,.58),(0,.76),(-.24,.58),(-.33,.10)],
                0, .49, "ferrugem", "painel")
    alien.disc("núcleo", 0, .01, .17, .29, .47, .64, "asa", "turquesa")
    hybrid.write()
    alien.write()

    # Silhuetas e cores dos respectivos quadros históricos. O nariz dos inimigos aponta para baixo.
    profiles = (
        ("crywolves", [(.18,-.38),(.96,-.65),(.85,-.20),(.56,.04),(.43,.52),(.26,.32)], "cobalto", "ceramica", .10),
        ("tifiz", [(.20,-.77),(.64,-.71),(.92,-.30),(.90,.45),(.57,.77),(.24,.62)], "cobalto", "vidro", .23),
        ("drake", [(.18,-.41),(.71,-.65),(.96,-.28),(.82,.26),(.59,.64),(.32,.41)], "ouro", "painel", .16),
        ("bizorox", [(.24,-.33),(.57,-.42),(.96,.27),(.91,.66),(.60,.79),(.43,.31)], "bronze", "ouro", .22),
        ("purple-reavens", [(.28,-.20),(.50,-.55),(.77,-.43),(.93,.24),(.57,.69),(.31,.57)], "violeta", "lima", .15),
        ("chaos-knight", [(.17,-.49),(.34,-.82),(.71,-.90),(.79,-.38),(.52,.34),(.28,.16)], "titanio", "ceramica", .13),
        ("axe", [(.20,-.56),(.83,-.63),(1,-.30),(.76,.29),(.63,.79),(.32,.63)], "grafite", "ferrugem", .26),
        ("chefe-3", [(.23,-.57),(.61,-.91),(.94,-.77),(.85,-.06),(.65,.84),(.39,.63)], "cobalto", "ceramica", .17),
        ("chefe-4", [(.26,-.41),(.54,-.70),(.90,-.62),(1,.30),(.63,.72),(.35,.52)], "asa", "titanio", .29),
        ("chefe-5", [(.19,-.26),(.92,-.88),(1,-.65),(.66,.07),(.52,.80),(.32,.60)], "ferrugem", "ouro", .13),
        ("chefe-6", [(.25,-.51),(.50,-.68),(.94,-.43),(.94,.43),(.68,.85),(.35,.56)], "verde", "titanio", .29),
        ("chefe-7", [(.22,-.38),(.49,-.67),(.72,-.51),(.97,-.20),(.94,.28),(.57,.46),(.33,.35)], "ceramica", "ouro", .20),
        ("chefe-8", [(.18,-.43),(.57,-.66),(.94,-.82),(1,.37),(.76,.68),(.32,.66)], "grafite", "ferrugem", .36),
    )
    for name, outline, hull, trim, thickness in profiles:
        aircraft = Mesh(name)
        aircraft.solid("casco", [(0,-.88),(.29,-.59),(.37,.22),(.25,.66),(0,.98),(-.25,.66),
                                  (-.37,.22),(-.29,-.59)], 0, thickness+.21, hull, trim)
        aircraft.disc("cabine", 0, .38, .15, .22, thickness+.19, thickness+.34, "grafite", "vidro", 8)
        for side in (-1, 1):
            tag = "esq" if side < 0 else "dir"
            aircraft.solid(f"asa_{tag}", mirrored(outline, side), 0, thickness, hull, trim)
            aircraft.disc(f"motor_{tag}", side*.27, -.48, .088, .13, thickness, thickness+.13,
                          "grafite", "reator", 6)
        aircraft.write()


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


if __name__ == "__main__":
    for directory in (MODELS, EFFECTS):
        directory.mkdir(parents=True, exist_ok=True)
    create_fleet()
    create_effects()
