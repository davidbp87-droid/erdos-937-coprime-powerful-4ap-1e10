#!/bin/sh
set -e
gcc -O3 -o solve937 solve937.c -lm
./solve937 100000000
python3 verify.py 2000000
