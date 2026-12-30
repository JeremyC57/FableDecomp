S=SCRATCH; cd $S/lanes/CD2/x24; nice -n 15 flock -s $S/lanes/head4.lock timeout 100 python3 r.py "$@" </dev/null 2>&1 | sed 's/std@@@std@@@std/&/g' | cut -c1-${C:-420}
