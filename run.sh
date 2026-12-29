#!/bin/sh
set -e
LIM=${1:-100000000}
TABLE=${2:-10000000}
gcc -O2 -o census census.c -lm
nice -n 10 ./census "$LIM" "$TABLE" > census.log 2> census.err
cat census.log
if [ -f table.csv ]; then gzip -9 -f table.csv; fi
gcc -O2 -o verify2 verify2.c
nice -n 10 ./verify2 1000000
python3 verify.py
