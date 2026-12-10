"""Creates art.h (the launcher's pictures) and checks app.ico is present.

Put your own images next to this script, then run:  python make_art.py
    hero.jpg      big picture at the top of the launcher (about 1280x560)
    backdrop.jpg  background behind the window content (small, gets blurred/dark)
    logo.png      square logo (128x128)
    app.ico       the launcher's icon
Since build 39 (the "PSO UE4" look and the look icons in Settings) also:
    pso_stadium.jpg  the picture behind the PSO UE4 look (about 1680x1000)
    pso_emblem.png   the logo in the middle of that look (about 420x404, transparent background)
    pso_gear.png, pso_back.png, pso_play.png   three signs, white on transparent, 120x120
    look_pso.jpg, look_flood.jpg, look_aurora.jpg, look_dusk.jpg, look_abyss.jpg, look_nebula.jpg, look_sayo.jpg
                     the seven look icons in Settings, 120x120 each
"""
import os, sys
here = os.path.dirname(os.path.abspath(__file__))
parts = [("HERO_JPG", "hero.jpg"), ("BACKDROP_JPG", "backdrop.jpg"), ("LOGO_PNG", "logo.png"),
         ("PSO_BG_JPG", "pso_stadium.jpg"), ("PSO_EMBLEM_PNG", "pso_emblem.png"), ("PSO_IC_GEAR_PNG", "pso_gear.png"), ("PSO_IC_BACK_PNG", "pso_back.png"), ("PSO_IC_PLAY_PNG", "pso_play.png"),
         ("LOOK_PIC_PSO_JPG", "look_pso.jpg"), ("LOOK_PIC_FLOOD_JPG", "look_flood.jpg"), ("LOOK_PIC_AURORA_JPG", "look_aurora.jpg"), ("LOOK_PIC_DUSK_JPG", "look_dusk.jpg"),
         ("LOOK_PIC_ABYSS_JPG", "look_abyss.jpg"), ("LOOK_PIC_NEBULA_JPG", "look_nebula.jpg"), ("LOOK_PIC_SAYO_JPG", "look_sayo.jpg")]
out = []
for name, fn in parts:
    p = os.path.join(here, fn)
    if not os.path.exists(p):
        sys.exit(f"missing {fn}")
    b = open(p, "rb").read()
    out.append(f"static const unsigned char {name}[{len(b)}] = {{{','.join(map(str, b))}}};\n")
open(os.path.join(here, "art.h"), "w").write("".join(out))
if not os.path.exists(os.path.join(here, "app.ico")):
    print("note: add app.ico (the launcher icon) before building")
print("art.h written")
