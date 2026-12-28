"""Prepare local media in the build directory."""
import hashlib, sys, wave
from pathlib import Path

EXPECTED = "597069ebeb42c307fd9d967a8ff3bc9b0169880db9c9fa3eabebc5ba92636be4"
FILES = [
    ("sound.wav", 10240, 28039382),
    ("frames", 28049624, 17034624),
    ("aura.wav", 45085048, 17738060),
    ("aura.raw", 62823108, 38292480),
    ("demons.wav", 101115592, 29382648),
    ("demons.raw", 130498240, 63452160),
    ("pop.wav", 193950400, 23236382),
    ("pop.raw", 217186782, 62726400),
    ("vox.wav", 279913184, 30580574),
    ("vox.raw", 310493758, 66044160),
]

if len(sys.argv) == 2:
    source = Path(sys.argv[1]).read_bytes()
    if hashlib.sha256(source).hexdigest() != EXPECTED:
        sys.exit("Expected Calculator.exe from DigitCalc_v1.1.0_Win10_x64.zip")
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
        width, height, peak = (96, 54, 42) if name == "frames" else (160, 72, 255)
        pattern = bytes((x + y) % width * peak // width
                        for y in range(height) for x in range(width))
        with open(name, "wb") as out:
            for frame in range(size // len(pattern)):
                shift = frame % width
                out.write(pattern[shift:] + pattern[:shift])
