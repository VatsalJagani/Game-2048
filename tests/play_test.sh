#!/bin/sh
# Plays the built game with piped keys and checks it starts, moves and quits cleanly.
set -eu
GAME=${1:-./2048}

out=$(printf 'q' | "$GAME" --skip-intro --seed 7)
echo "$out" | grep -q "TWO-ZERO-FOUR-EIGHT" || { echo "FAIL: board not shown"; exit 1; }
echo "$out" | grep -q "THANKS TO PLAY" || { echo "FAIL: goodbye not shown"; exit 1; }
echo "PASS: starts and quits with q"

# arrow keys (Esc [ A..D) and WASD, then Esc to quit
out=$(printf '\033[A\033[B\033[C\033[Dwasd\033' | "$GAME" --skip-intro --seed 7)
moves=$(echo "$out" | grep -c "SCORE  :")
[ "$moves" -ge 2 ] || { echo "FAIL: keys didn't move ($moves boards)"; exit 1; }
echo "PASS: arrow keys and WASD move ($moves boards drawn)"

# end of input quits instead of looping forever
printf '' | "$GAME" --skip-intro >/dev/null
echo "PASS: closed input quits"

"$GAME" --bad-flag >/dev/null && { echo "FAIL: bad flag accepted"; exit 1; }
echo "PASS: bad flag rejected"
