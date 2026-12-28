"""Prepare local media in the build directory."""
import hashlib, sys, wave
from pathlib import Path

EXPECTED = "2d699b80a97d6314719f7672a3ae2431dcd6be1c5f6f4c243cc23edf6d01f0ec"
FILES = [
    ("sound.wav", 10752, 28039382),
    ("frames", 28050136, 17034624),
    ("aura.wav", 45085560, 17738060),
    ("aura.raw", 62823620, 70202880),
    ("demons.wav", 133026504, 29382648),
    ("demons.raw", 162409152, 116328960),
    ("pop.wav", 278738112, 23236382),
    ("pop.raw", 301974494, 114998400),
    ("vox.wav", 416972896, 30580574),
    ("vox.raw", 447553470, 121080960),
]

if len(sys.argv) == 2:
    source = Path(sys.argv[1]).read_bytes()
    if hashlib.sha256(source).hexdigest() != EXPECTED:
        sys.exit("Expected Calculator.exe from DigitCalc_2.0_Color_Win10.zip")
    for name, offset, size in FILES:
        Path(name).write_bytes(source[offset:offset+size])
else:
    # Silent moving test pattern with the same frame counts as the full build.
    for name, _, size in FILES:
        if name.endswith(".wav"):
            with wave.open(name, "wb") as out:
                out.setparams((1, 2, 8000, 0, "NONE", ""))
                out.writeframes(bytes(16000))
            continue
        width, height, peak = (96, 54, 42) if name == "frames" else (176, 80, 220)
        pattern = bytes((x + y) % width * peak // width
                        for y in range(height) for x in range(width))
        if width == 176:
            pattern += bytes(64 + (x % 88) for x in range(3520))
            pattern += bytes(190 - (x % 88) for x in range(3520))
        with open(name, "wb") as out:
            for frame in range(size // len(pattern)):
                shift = frame % width
                out.write(pattern[shift:width*height] + pattern[:shift] + pattern[width*height:])
