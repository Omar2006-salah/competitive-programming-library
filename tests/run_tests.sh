#!/bin/bash
# Compile and run the assertion tests. Run from the repository root: bash tests/run_tests.sh
set -e
cd "$(dirname "$0")"
fail=0
for f in bit dsu sieve ncr lca segment_tree lazy_segment_tree segment_tree_2d; do
    if g++ -std=c++17 -O1 -o /tmp/cplib_$f $f.cpp 2>/tmp/cplib_$f.err; then
        /tmp/cplib_$f || fail=1
    else
        echo "BUILD FAIL $f"; head -3 /tmp/cplib_$f.err; fail=1
    fi
done
if g++ -std=c++17 -O1 -o /tmp/cplib_mo mo.cpp 2>/tmp/cplib_mo.err; then
    out=$(/tmp/cplib_mo < mo_input.txt | tr '\n' ' ')
    echo "mo output: $out (expect 2 3 3 )"
    [ "$out" = "2 3 3 " ] || fail=1
else
    echo "BUILD FAIL mo"; head -3 /tmp/cplib_mo.err; fail=1
fi
[ $fail -eq 0 ] && echo "ALL TESTS PASS" || echo "SOME TESTS FAILED"
exit $fail
