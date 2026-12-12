#!/bin/bash
t() {  # usage: t <expected> args...
  exp=$1; shift
  ./a.out "$@" >/dev/null 2>&1
  got=$?
  if [ "$got" -ne "$exp" ]; then
    printf 'FAIL (want %s, got %s): ./a.out' "$exp" "$got"
    printf ' [%s]' "$@"; echo
  fi
}

# ---- VALID (0)
t 0 3
t 0 0
t 0 -0
t 0 +0
t 0 +5
t 0 -5
t 0 3 2 1
t 0 "3 2" 1
t 0 "3 2 1"
t 0 1 "3 2"
t 0 32352 235235 "71 12 13" 90 7
t 0 "  1   2  "
t 0 2147483647
t 0 -2147483648
t 0 2147483647 -2147483648
t 0 0000000000000000001
t 0 -0000000000000000001
t 0 --simple 3 2 1
t 0 --medium 3 2 1
t 0 --complex 3 2 1
t 0 --adaptive 5 "4 3"
t 0 --bench 3 2 1
t 0 --bench --simple 3 2 1
t 0 --bench --medium 3 2 1
t 0 --bench --complex 3 2 1
t 0 --bench --adaptive 2 1
t 0 --medium "3 2" 1

# ---- NO NUMBERS (1)
t 1
t 1 ""
t 1 " "
t 1 "   "
t 1 --simple
t 1 --bench
t 1 --bench --simple
t 1 --simple ""

# ---- BAD NUMBER FORMAT (1)
t 1 a
t 1 1 a 2
t 1 -
t 1 +
t 1 +-1
t 1 -+1
t 1 --1
t 1 ++1
t 1 1-2
t 1 1+2
t 1 "- 1"
t 1 "+ 1"
t 1 1.5
t 1 0x10
t 1 1e3
t 1 "1 --2"
t 1 "1 2 a"
t 1 12abc
t 1 abc12
t 1 1 "" 2
t 1 "1 2" ""
t 1 ""  1

# ---- OVERFLOW (1)
t 1 2147483648
t 1 -2147483649
t 1 99999999999999999999
t 1 -99999999999999999999
t 1 4294967296
t 1 4294967297
t 1 "1 2147483648"
t 1 2147483648 1
t 1 00000000002147483648
t 1 +2147483648

# ---- DUPLICATES (1)
t 1 1 1
t 1 1 01
t 1 1 +1
t 1 0 -0
t 1 0 +0
t 1 -0 +0
t 1 "1 2" 2
t 1 "1 1"
t 1 1 2 3 4 5 1
t 1 3 2 3
t 1 -5 -5
t 1 -5 -05
t 1 2147483647 2147483647
t 1 -2147483648 -2147483648

# ---- FLAG ERRORS (1)
t 1 --
t 1 --foo 3 2 1
t 1 --SIMPLE 1
t 1 --simple1 1
t 1 --simpl 1
t 1 -simple 1
t 1 -s 1
t 1 --bench --bench 1
t 1 --simple --simple 1
t 1 --medium --medium 1
t 1 --simple --medium 1
t 1 --simple --complex 1
t 1 --simple --adaptive 1
t 1 --medium --complex 1
t 1 --adaptive --simple 1
t 1 --simple --bench 1
t 1 --medium --bench 1
t 1 --adaptive --bench 1
t 1 --bench --simple --medium 1
t 1 --bench --simple --bench 1
t 1 1 --simple 2
t 1 1 2 --bench
t 1 1 --bench --simple 2
t 1 --simple 1 --medium
t 1 --simple 1 --simple
t 1 "--simple 1 2"
t 1 "--simple" "1 --bench"
t 1 --simple --1
t 1 --bench --simple 1 --foo

echo "done"