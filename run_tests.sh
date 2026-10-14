#!/usr/bin/env bash
# Użycie: ./run_tests.sh [program] [katalog_z_testami]
PROG=${1:-./medals}
DIR=${2:-testy}
pass=0; fail=0
for in in "$DIR"/*.in; do
    name=${in%.in}
    "$PROG" < "$in" > /tmp/out.txt 2> /tmp/err.txt
    ok=1
    cmp -s /tmp/out.txt "$name.out" || ok=0
    if [ -f "${name}_error.out" ]; then
        cmp -s /tmp/err.txt "${name}_error.out" || ok=0
    else
        [ -s /tmp/err.txt ] && ok=0
    fi
    if [ $ok -eq 1 ]; then
        pass=$((pass + 1))
    else
        fail=$((fail + 1))
        echo "FAIL: $in"
    fi
done
echo "OK: $pass, FAIL: $fail"
