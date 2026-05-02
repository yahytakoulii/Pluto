from PIL import Image, ImageDraw
from pathlib import Path
import shutil

ROOT = Path(__file__).resolve().parent
ASSETS = ROOT / "assets"

ANIMS = {
    "walk": (393, 258, 5),
    "jump": (593, 310, 7),
    "fire": (459, 282, 5),
    "die": (505, 301, 6),
    "idle": (393, 258, 5),
    "fall": (593, 310, 7),
}


def recolor(src, dst, mapping):
    img = Image.open(src).convert("RGBA")
    px = img.load()
    for y in range(img.height):
        for x in range(img.width):
            r, g, b, a = px[x, y]
            if a == 0:
                continue
            nr, ng, nb = r, g, b
            if r > 95 and 35 < g < 150 and b < 90:
                nr, ng, nb = mapping["suit"]
            elif r > 80 and g > 70 and b < 55:
                nr, ng, nb = mapping["shadow"]
            elif b > 65 and g > 55 and r < 90:
                nr, ng, nb = mapping["visor"]
            px[x, y] = (nr, ng, nb, a)
    img.save(dst)


def add_markings(path, accent):
    img = Image.open(path).convert("RGBA")
    width, height = img.size
    cols = ANIMS[path.stem][2] if path.stem in ANIMS else 5
    fw = width // cols
    fh = height // 2
    draw = ImageDraw.Draw(img)
    for row in range(2):
        for col in range(cols):
            x = col * fw
            y = row * fh
            draw.rectangle([x + fw // 2 - 10, y + 36, x + fw // 2 + 9, y + 42], fill=accent)
            draw.rectangle([x + fw // 2 - 6, y + 76, x + fw // 2 + 6, y + 84], fill=accent)
    img.save(path)


def copy_originals():
    orange = ASSETS / "characters" / "joueur1" / "orange"
    blue = ASSETS / "characters" / "joueur1" / "blue"
    for name in ("walk", "jump", "fire", "die"):
        shutil.copy2(ASSETS / f"{name}.png", orange / f"{name}.png")
        recolor(
            ASSETS / f"{name}.png",
            blue / f"{name}.png",
            {"suit": (38, 118, 204), "shadow": (18, 58, 112), "visor": (80, 210, 235)},
        )
    make_derived_j1(orange)
    make_derived_j1(blue)
    make_portrait(orange / "portrait.png", (222, 104, 36), (40, 210, 220), "J1")
    make_portrait(blue / "portrait.png", (38, 118, 204), (80, 210, 235), "J1")


def crop_frame(sheet_path, cols):
    img = Image.open(sheet_path).convert("RGBA")
    return img.crop((0, 0, img.width // cols, 0 + img.height // 2))


def make_derived_j1(folder):
    idle_frame = crop_frame(folder / "walk.png", 5)
    make_sheet_from_frame(idle_frame, folder / "idle.png", ANIMS["idle"][0], ANIMS["idle"][1], 5)
    fall_frame = crop_frame(folder / "jump.png", 7)
    make_sheet_from_frame(fall_frame, folder / "fall.png", ANIMS["fall"][0], ANIMS["fall"][1], 7)


def make_sheet_from_frame(frame, dst, width, height, cols):
    out = Image.new("RGBA", (width, height), (0, 0, 0, 0))
    fw = width // cols
    fh = height // 2
    frame = frame.resize((fw, fh), Image.NEAREST)
    for row in range(2):
        row_frame = frame.transpose(Image.FLIP_LEFT_RIGHT) if row else frame
        for col in range(cols):
            out.alpha_composite(row_frame, (col * fw, row * fh))
    out.save(dst)


def draw_j2_frame(draw, x, y, fw, fh, facing, frame, anim, suit, accent, visor):
    cx = x + fw // 2
    step = ((frame % 4) - 1.5) * 3 if anim == "walk" else 0
    jump = -8 if anim == "jump" else (7 if anim == "fall" else 0)
    lean = -5 if anim == "fire" else 0
    if facing == 1:
        lean = -lean
    body_top = y + 31 + jump
    foot_y = y + fh - 13 + jump
    sx = -1 if facing == 1 else 1

    def rect(cx0, cy0, w, h, color):
        draw.rectangle([cx0 - w // 2, cy0 - h // 2, cx0 + w // 2, cy0 + h // 2], fill=color)

    leg_offset = int(step)
    draw.rectangle([cx - 18 + leg_offset, foot_y - 27, cx - 8 + leg_offset, foot_y], fill=(26, 32, 50, 255))
    draw.rectangle([cx + 8 - leg_offset, foot_y - 27, cx + 18 - leg_offset, foot_y], fill=(24, 28, 42, 255))
    draw.rectangle([cx - 24 + leg_offset, foot_y - 5, cx - 7 + leg_offset, foot_y + 3], fill=(16, 18, 28, 255))
    draw.rectangle([cx + 7 - leg_offset, foot_y - 5, cx + 24 - leg_offset, foot_y + 3], fill=(16, 18, 28, 255))
    draw.rectangle([cx - 25 + lean, body_top + 25, cx + 25 + lean, body_top + 78], fill=suit)
    draw.rectangle([cx - 15 + lean, body_top + 40, cx + 15 + lean, body_top + 55], fill=accent)
    draw.rectangle([cx - 30 + lean, body_top + 34, cx - 22 + lean, body_top + 66], fill=(22, 27, 44, 255))
    draw.rectangle([cx + 22 + lean, body_top + 34, cx + 30 + lean, body_top + 66], fill=(22, 27, 44, 255))
    arm_y = body_top + 48
    if anim == "fire":
        draw.rectangle([cx + sx * 12, arm_y - 5, cx + sx * 48, arm_y + 8], fill=(30, 34, 46, 255))
        draw.rectangle([cx + sx * 42, arm_y - 9, cx + sx * 66, arm_y + 5], fill=(14, 16, 24, 255))
        draw.rectangle([cx + sx * 62, arm_y - 6, cx + sx * 74, arm_y - 2], fill=accent)
    else:
        draw.rectangle([cx - 42 + leg_offset, arm_y - 4, cx - 25 + leg_offset, arm_y + 27], fill=(30, 34, 48, 255))
        draw.rectangle([cx + 25 - leg_offset, arm_y - 4, cx + 42 - leg_offset, arm_y + 27], fill=(30, 34, 48, 255))
    draw.rectangle([cx - 26 + lean, body_top - 16, cx + 26 + lean, body_top + 30], fill=(22, 25, 38, 255))
    draw.rectangle([cx - 16 + lean + sx * 4, body_top - 4, cx + 20 + lean + sx * 4, body_top + 14], fill=visor)
    draw.rectangle([cx - 6 + lean, body_top + 72, cx + 6 + lean, body_top + 82], fill=accent)
    if anim == "die":
        draw.line([cx - 32, foot_y - 20, cx + 32, foot_y - 2], fill=(16, 18, 28, 255), width=8)


def make_j2_sheet(folder, anim, suit, accent, visor):
    width, height, cols = ANIMS[anim]
    fw = width // cols
    fh = height // 2
    out = Image.new("RGBA", (width, height), (0, 0, 0, 0))
    draw = ImageDraw.Draw(out)
    for row in range(2):
        for col in range(cols):
            draw_j2_frame(draw, col * fw, row * fh, fw, fh, row, col, anim, suit, accent, visor)
    out.save(folder / f"{anim}.png")


def make_portrait(dst, suit, visor, label):
    img = Image.new("RGBA", (160, 160), (0, 0, 0, 0))
    draw = ImageDraw.Draw(img)
    draw.rectangle([12, 12, 148, 148], fill=(18, 22, 34, 255), outline=(92, 202, 220, 255))
    draw.rectangle([15, 15, 145, 145], outline=(92, 202, 220, 255))
    draw.rectangle([52, 76, 108, 130], fill=suit)
    draw.rectangle([44, 34, 116, 92], fill=(22, 25, 38, 255))
    draw.rectangle([58, 53, 108, 73], fill=visor)
    draw.rectangle([63, 92, 97, 108], fill=(245, 245, 220, 255))
    draw.text((65, 132), label, fill=(255, 230, 90, 255))
    img.save(dst)


def make_j2():
    variants = [
        ("violet", (126, 78, 186), (60, 34, 98), (80, 215, 235), (232, 86, 112, 255)),
        ("green", (38, 142, 94), (18, 72, 48), (122, 220, 255), (238, 185, 70, 255)),
    ]
    for name, suit, shadow, visor, accent in variants:
        folder = ASSETS / "characters" / "joueur2" / name
        for anim in ("walk", "jump", "fire", "die"):
            recolor(
                ASSETS / f"{anim}.png",
                folder / f"{anim}.png",
                {"suit": suit, "shadow": shadow, "visor": visor},
            )
            add_markings(folder / f"{anim}.png", accent)
        make_derived_j1(folder)
        make_portrait(folder / "portrait.png", suit, visor, "J2")


def make_ui():
    bg = Image.new("RGBA", (1280, 720), (12, 15, 24, 255))
    draw = ImageDraw.Draw(bg)
    for y in range(0, 720, 24):
        shade = 18 + (y // 24) % 2 * 5
        draw.rectangle([0, y, 1280, y + 12], fill=(shade, shade + 4, shade + 12, 255))
    for x in range(40, 1280, 120):
        draw.ellipse([x, 80 + (x % 220), x + 2, 82 + (x % 220)], fill=(120, 185, 210, 255))
    bg.save(ASSETS / "ui" / "character_select_bg.png")


copy_originals()
make_j2()
make_ui()
