#!/bin/sh
set -e
cd "$(dirname "$0")"
python3 verify.py
cc -O2 -o /tmp/verify2_791 verify2.c && /tmp/verify2_791
echo "ALL CHECKS PASS"
