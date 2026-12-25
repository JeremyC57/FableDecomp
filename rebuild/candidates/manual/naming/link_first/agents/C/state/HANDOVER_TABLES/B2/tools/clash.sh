# clash.sh [KIT]: CB4's clash check (tools/clash.py, paths of CD2) on the trial objects of vtpre.sh; needs the full census. Result: d2/out/clash.txt. After the build: `clash.sh KIT built` takes the build's objects
K=${1:-C_CTCTAB_2}; source /tmp/claude-0/s/912842151751/scratchpad/lanes/CD2/cb.sh; Q=$L/qk/$K/c; rm -rf $Q; mkdir -p $Q
for r in $(cat $L/in/$K/rows.txt); do for x in h:head n:new; do [ "$2" = built ] && o=$L/b/$K/_work/obj/$r.${x#*:}.obj || o=$L/nv/vtp/$K/${x%:*}/$r.obj; [ -f $o ] && ln -s $o $Q/$r.${x%:*}.obj || echo "no object $o"; done; done
nice -n 19 python3 $L/tools/clash.py $K > $L/d2/out/clash.txt 2>&1; echo "clash rc $?"; head -40 $L/d2/out/clash.txt | cut -c1-300
