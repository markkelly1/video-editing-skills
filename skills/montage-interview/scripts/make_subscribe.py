"""Draw the animated Subscribe button as a transparent video for the Brand pack.

Usage: python make_subscribe.py <output.mov>
Timing follows the button seen in the AI Ireland episodes: fade in, click the thumb,
click Subscribe, ring the bell, fade out. About 5.2 s at 25 fps.
"""
import subprocess
import sys
import tempfile
from pathlib import Path

from PIL import Image, ImageDraw, ImageFilter, ImageFont

from common import FFMPEG

FPS = 25
W, H = 530, 96
SS = 3
FONT = "C:/Windows/Fonts/arialbd.ttf"
SYMBOLS = "C:/Windows/Fonts/seguisym.ttf"
BLUE, GREY, RED, DARK = (26, 115, 232), (150, 150, 150), (234, 51, 35), (15, 15, 15)
TIMES = {"fade_in": 0.5, "thumb": 1.5, "sub": 2.75, "bell": 3.75, "fade_out": 4.9, "end": 5.2}
THUMB, BUTTON, BELL = (92, 48), (280, 48), (440, 48)
HOME = (330, 130)


def glyph(char, size, colour, outline=False):
    font = ImageFont.truetype(SYMBOLS, size * SS)
    layer = Image.new("L", (size * SS * 2, size * SS * 2), 0)
    ImageDraw.Draw(layer).text((size * SS, size * SS), char, font=font, fill=255, anchor="mm")
    if outline:
        layer = Image.composite(layer, Image.new("L", layer.size, 0), layer.point(lambda p: 255))
        inner = layer.filter(ImageFilter.MinFilter(2 * SS + 3))
        layer = Image.fromarray(__import__("numpy").clip(
            __import__("numpy").asarray(layer, dtype="int16") - __import__("numpy").asarray(inner, dtype="int16"), 0, 255
        ).astype("uint8"))
    tinted = Image.new("RGBA", layer.size, colour + (255,))
    tinted.putalpha(layer)
    return tinted


def paste_center(canvas, item, x, y):
    canvas.alpha_composite(item, (int(x * SS - item.width / 2), int(y * SS - item.height / 2)))


def ease(a, b, t):
    t = max(0.0, min(1.0, t))
    t = t * t * (3 - 2 * t)
    return a + (b - a) * t


def cursor_at(t):
    """Glide between the three targets, then leave."""
    path = [(0.7, HOME), (1.25, THUMB), (1.75, THUMB), (2.3, BUTTON), (3.0, BUTTON), (3.55, BELL), (4.3, BELL), (4.7, (500, 130))]
    if t <= path[0][0]:
        return None
    for (t0, p0), (t1, p1) in zip(path, path[1:]):
        if t <= t1:
            k = (t - t0) / (t1 - t0)
            return ease(p0[0], p1[0], k), ease(p0[1], p1[1], k)
    return None


def frame(t):
    canvas = Image.new("RGBA", (W * SS, H * SS), (0, 0, 0, 0))
    draw = ImageDraw.Draw(canvas)
    draw.rounded_rectangle((0, 0, W * SS - 1, H * SS - 1), radius=H * SS // 2, fill=(255, 255, 255, 255))
    thumb_on = t >= TIMES["thumb"]
    paste_center(canvas, glyph("\U0001F44D", 40, BLUE if thumb_on else GREY), *THUMB)
    subscribed = t >= TIMES["sub"]
    if subscribed:
        font = ImageFont.truetype(FONT, 30 * SS)
        draw.text((BUTTON[0] * SS, BUTTON[1] * SS), "SUBSCRIBED", font=font, fill=(90, 90, 90, 255), anchor="mm")
    else:
        draw.rounded_rectangle((145 * SS, 18 * SS, 415 * SS, 78 * SS), radius=30 * SS, fill=RED + (255,))
        font = ImageFont.truetype(FONT, 30 * SS)
        draw.text((BUTTON[0] * SS, BUTTON[1] * SS), "SUBSCRIBE!", font=font, fill=(255, 255, 255, 255), anchor="mm")
    bell_on = t >= TIMES["bell"]
    bell = glyph("\U0001F514", 38, DARK, outline=not bell_on)
    if TIMES["bell"] <= t < TIMES["bell"] + 0.4:
        bell = bell.rotate(14 * (1 if int(t * 12) % 2 else -1), resample=Image.BICUBIC)
    paste_center(canvas, bell, *BELL)
    spot = cursor_at(t)
    if spot:
        hand = glyph("\U0001F446", 34, DARK)
        halo = glyph("\U0001F446", 40, (255, 255, 255))
        paste_center(canvas, halo, spot[0] + 8, spot[1] + 20)
        paste_center(canvas, hand, spot[0] + 8, spot[1] + 20)
    small = canvas.resize((W, H), Image.LANCZOS)
    alpha = min(1.0, t / 0.2) * min(1.0, max(0.0, (TIMES["end"] - t) / 0.3))
    small.putalpha(small.getchannel("A").point(lambda p: int(p * alpha)))
    if t < 0.2:
        grown = small.resize((int(W * (0.9 + 0.5 * t)), int(H * (0.9 + 0.5 * t))), Image.LANCZOS)
        centred = Image.new("RGBA", (W, H), (0, 0, 0, 0))
        centred.alpha_composite(grown, ((W - grown.width) // 2, (H - grown.height) // 2))
        return centred
    return small


def main():
    out = Path(sys.argv[1]).resolve()
    with tempfile.TemporaryDirectory() as tmp:
        total = int(TIMES["end"] * FPS)
        for n in range(total):
            frame(n / FPS).save(Path(tmp) / f"f{n:04d}.png")
        subprocess.run([FFMPEG, "-y", "-v", "error", "-nostdin", "-framerate", str(FPS), "-i", str(Path(tmp) / "f%04d.png"),
                        "-c:v", "qtrle", "-pix_fmt", "argb", str(out)], check=True)
        frame(1.8).save(out.with_name("subscribe_preview_a.png"))
        frame(3.9).save(out.with_name("subscribe_preview_b.png"))
    print("wrote", out)


if __name__ == "__main__":
    main()
