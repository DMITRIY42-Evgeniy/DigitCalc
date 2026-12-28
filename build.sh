set -eu
mkdir -p out
if [ "$#" -gt 0 ]; then set -- "$(realpath "$1")"; fi
cp dir ico glyph out/
cd out
python3 ../media.py "$@"
bash ../compile.sh
