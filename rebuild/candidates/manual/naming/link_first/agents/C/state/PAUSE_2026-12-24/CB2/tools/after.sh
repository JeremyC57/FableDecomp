# after.sh OUTFILE CMD... : run CMD when OUTFILE ends in PRE6 OK / PRE6 STOP / BK STOP
f=$1; shift; until grep -qE "^(PRE6 (OK|STOP)|BK STOP)" $f; do sleep 10; done; exec "$@"
