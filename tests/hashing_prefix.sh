#!/bin/bash
# Prefix-hash substring comparison. The file is a full program that reads
# substrcmp.in and writes substrcmp.out, so the test runs it in a temp dir.
set -e
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
cp Strings/Hashing/prefix_hash_substring_compare.cpp "$tmp/"
cd "$tmp"
g++ -std=c++17 -O1 -o ph prefix_hash_substring_compare.cpp
printf 'abcabc\n2\n1 3 4 6\n1 3 2 4\n' > substrcmp.in
./ph < /dev/null
out=$(tr '\n' ' ' < substrcmp.out)
echo "hashing output: $out (expect Yes No )"
[ "$out" = "Yes No " ] || exit 1
