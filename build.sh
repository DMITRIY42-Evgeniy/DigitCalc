set -eu
mkdir -p out
if [ "$#" -gt 0 ]; then set -- "$(realpath "$1")"; fi
cp dir ico glyph out/
cd out
python3 ../media.py "$@"
as ../assets.s -o assets.o
gcc -O2 -mabi=ms -mno-red-zone -fshort-wchar -ffreestanding -fno-asynchronous-unwind-tables -fno-ident -fno-stack-protector -fpie -c ../app.c
ld -mi386pep --image-base 0x400000 -e start --subsystem windows -Map=map -s app.o assets.o -o Calculator.exe
objdump -h Calculator.exe
