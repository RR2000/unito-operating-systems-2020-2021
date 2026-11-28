#!/bin/sh
# Small run of the simulation: builds it, answers the questions on stdin with
# small values and checks that it ends by itself, prints the final report and
# leaves no System V IPC objects behind.
# Run it from the repository root (the program uses ftok() on its own sources).
# Warning: the program starts with "ipcrm -a", which removes every message
# queue, semaphore set and shared memory segment of the current user.
set -eu

DURATION=${DURATION:-3}

make clean >/dev/null
make CC="${CC:-gcc}" >/dev/null

# 0 = no preset, then: taxis, sources, holes, min/max capacity,
# min/max crossing time (ns), taxi timeout (s), duration (s), top cells,
# and Enter after the map.
input="0
10
3
5
1
3
1000000
5000000
1
$DURATION
5

"

start=$(date +%s)
set +e
printf '%s' "$input" | TERM=dumb timeout $((DURATION + 30)) stdbuf -oL ./TaxicabGame > smoke.log 2>&1
status=$?
set -e
elapsed=$(( $(date +%s) - start ))

echo "exit status: $status, ${elapsed}s"
grep -a -E '^Numero|^Maggior' smoke.log || true

fail=0
if [ "$status" -ne 0 ]; then echo "FAIL: exit status $status (124 = did not end)"; fail=1; fi
for line in 'Numero successi' 'Numero  inevasi' 'Numero abortiti' 'Maggior numero richieste accolte'; do
    grep -a -q "$line" smoke.log || { echo "FAIL: missing '$line' in the report"; fail=1; }
done
if grep -a -q 'Errore fatale' smoke.log; then
    echo "FAIL: fatal error printed"; grep -a 'Errore fatale' smoke.log | head -5; fail=1
fi
left=$(ipcs -q -s -m | awk -v u="$(id -un)" '$3 == u' | wc -l)
if [ "$left" -ne 0 ]; then echo "FAIL: $left IPC objects left"; ipcs; fail=1; fi

[ "$fail" -eq 0 ] && echo "OK"
exit "$fail"
