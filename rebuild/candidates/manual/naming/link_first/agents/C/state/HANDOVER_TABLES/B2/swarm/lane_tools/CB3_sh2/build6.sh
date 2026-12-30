# build6.sh KIT "TITLE"
S=SCRATCH; L=$S/lanes/CB3
exec flock $S/lanes/build2.lock bash -c '[ $(df -m / | tail -1 | awk "{print \$4}") -ge 2048 ] || { echo "STOP disk"; exit 1; }; bash '$L'/sh2/line6.sh "$0" '$L'/sh2/README_$0.md "$1"' "$1" "$2"
