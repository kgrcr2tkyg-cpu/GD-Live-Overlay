import plistlib
import re
from pathlib import Path
from PIL import Image

base = Path(__file__).resolve().parent

with open(base / "GJ_GameSheet03-uhd.plist", "rb") as f:
    data = plistlib.load(f)

sheet = Image.open(
    base / "GJ_GameSheet03-uhd.png"
).convert("RGBA")

output = base / "icons"
output.mkdir(exist_ok=True)

count = 0

for name, frame in data["frames"].items():

    if not name.startswith("difficulty_"):
        continue

    rect = frame["textureRect"]
    x, y, w, h = map(int, re.findall(r"-?\d+", rect))

    if frame.get("textureRotated", False):
        icon = sheet.crop((x, y, x + h, y + w))
        icon = icon.transpose(Image.Transpose.ROTATE_90)
    else:
        icon = sheet.crop((x, y, x + w, y + h))

    icon.save(output / name)

    print("Extraido:", name)
    count += 1

print(f"\nTotal de iconos extraidos: {count}")
print("Proceso terminado correctamente.")