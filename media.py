"""Prepare local media in the build directory."""
import hashlib, sys, wave
from pathlib import Path

EXPECTED = '36f38f5beb01f7710104a6d9ff112a138135c921394c1f8afa731965ed629843'
FILES = [
    ('sound.wav', 9728, 28039382),
    ('frames', 28049112, 17034624),
    ('aura.wav', 45084536, 17738060),
    ('aura.raw', 62822596, 38292480),
    ('demons.wav', 101115080, 29382648),
    ('demons.raw', 130497728, 63452160),
    ('pop.wav', 193949888, 23236382),
    ('pop.raw', 217186270, 62726400),
]

if len(sys.argv) == 2:
    source = Path(sys.argv[1]).read_bytes()
    if hashlib.sha256(source).hexdigest() != EXPECTED:
        sys.exit("Expected Calculator.exe from Calculator_PoPiPo_Win10.zip")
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
