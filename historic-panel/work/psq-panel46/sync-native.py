"""Copy the staged includes into the xmake project before compiling the translation unit."""
from pathlib import Path
import shutil

staged = Path(__file__).resolve().parent / "native"
destination = Path.cwd() / "native"
unit = destination / "PSQAppearance.cpp"
assert unit.is_file() and (destination / "Look20.inc").is_file()
for source in staged.iterdir():
    target = destination / source.name
    if source.is_file() and (not target.exists() or target.read_bytes() != source.read_bytes()):
        shutil.copyfile(source, target)
# Includes can have an older timestamp than an object from an overlapping previous build.
unit.touch()
