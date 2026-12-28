set -eu
cd out
python3 ../test.py
gcc -pie test.c -o test
./test
