
import plistlib
import re
import os
import tkinter as tk
from tkinter import filedialog, messagebox
from pathlib import Path
from PIL import Image

root = tk.Tk()
root.withdraw()

try:
    folder = filedialog.askdirectory(
        title="Select your Geometry Dash folder"
    )

    if not folder:
        raise SystemExit

    resources = Path(folder)

    if (resources / "Resources").is_dir():
        resources = resources / "Resources"

    plist = resources / "GJ_GameSheet03-uhd.plist"
    png = resources / "GJ_GameSheet03-uhd.png"

    if not plist.is_file() or not png.is_file():
        raise FileNotFoundError(
            "Geometry Dash resources were not found."
        )

    output = Path(os.environ["USERPROFILE"]) / "MODOVERLAY" / "icons"
    output.mkdir(parents=True, exist_ok=True)

    with open(plist, "rb") as f:
        data = plistlib.load(f)

    sheet = Image.open(png).convert("RGBA")
    count = 0

    for name, frame in data["frames"].items():

        if not re.fullmatch(r"difficulty_[a-zA-Z0-9_]+\.png", name):
            continue

        rect = frame["textureRect"]
        x, y, w, h = map(int, re.findall(r"-?\d+", rect))

        if frame.get("textureRotated", False):
            icon = sheet.crop((x, y, x + h, y + w))
            icon = icon.transpose(Image.Transpose.ROTATE_90)
        else:
            icon = sheet.crop((x, y, x + w, y + h))

        icon.save(output / name)
        count += 1

    if count == 0:
        raise RuntimeError("No difficulty icons were found.")

    messagebox.showinfo(
        "GD Live Overlay",
        f"Installation successful!\n\n"
        f"{count} icons extracted.\n\n"
        f"Location:\n{output}"
    )

except Exception as e:
    messagebox.showerror("GD Live Overlay", str(e))

finally:
    root.destroy()
