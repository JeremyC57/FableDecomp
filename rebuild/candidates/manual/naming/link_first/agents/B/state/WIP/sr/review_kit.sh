#!/bin/bash
# review_kit.sh KIT : coordinator's review - logs, freshness, hygiene, separate regrade of every staged row source with the kit's own headers
S=/opt/fable_lane; K=$S/codex_review/kits/$1; cd $K || exit 1; R=/home/user/FableDecomp
echo "== gate: $(tail -n 1 logs/land_check.log) | gated at $(tail -n 1 logs/GATED_AT.txt) | tests: $(tail -n 1 logs/kit_tests.log)"; grep -nE "STOP|FAIL|NOT RUN" logs/land_check.log | cut -c1-200 | head -5
sc=$(grep -h 'new-self check' logs/land_check.log | grep -oE '[0-9]+ pre-existing outside' | cut -d' ' -f1 | tail -1); [ -f DIFFCOPY_OK.txt ] && dn=$(grep -oE '\b00[0-9a-f]{6}\b' DIFFCOPY_OK.txt | sort -u | wc -l) || dn=none; echo "== 6b outside differing copies: gate counts ${sc:-0}, DIFFCOPY_OK.txt names $dn addresses (homes included); the gate prints a copy once per emitting kit row, so its count can be higher; every distinct copy must be named"
echo "== hygiene: files $(find . -type f | wc -l), >400K $(find . -type f -size +400k | wc -l), scratch paths $(grep -rlE '/opt/fable_lane|/tmp/|/home/user' . | tr '\n' ' '), _work $(find . -name '_work*' | wc -l), asm/volatile $(grep -rlE '__asm|\bnaked\b|\b_emit\b|\bvolatile\b' stage | tr '\n' ' ')"
python3 -I /opt/fable_lane/sr/selfkeep.py $1
echo "== local models (A shipping check):"; (cd /opt/fable_lane/wt_coord && python3 tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/local_models.py $K 2>&1 | tail -4 | cut -c1-300)
git -C $R fetch -q origin FullDecomp; python3 - $K <<'P'
import csv,hashlib,subprocess,sys
K=sys.argv[1]+'/'; R='/home/user/FableDecomp'; n=bad=0
for r in csv.DictReader(open(K+'FILES.tsv'),delimiter='\t'):
    p=r['staged_path']; s=open(K+r['scratch_location'],'rb').read(); g=subprocess.run(['git','-C',R,'show','origin/FullDecomp:'+p],capture_output=True); h=g.stdout; n+=1
    f=lambda b:{hashlib.sha1(b).hexdigest(),hashlib.sha1(b.replace(b'\r\n',b'\n')).hexdigest()}
    ok=r['sha1'] in f(s) and (r['kind'] in('new','add') and g.returncode!=0 or r['head_sha1'] in f(h))
    if not ok: bad+=1; print('   STALE/HASH',p,r['kind'])
print(f'== files {n}, stale or wrong hash {bad}')
P
find $S/sr/merge/w -maxdepth 1 -type d -name "rv_B_*" -mmin +60 -exec rm -rf {} + >/dev/null 2>&1 &  # in the background; my own review trees, 0.7 GB each
T=$S/sr/merge/w/rv_$1; mkdir -p $T; X=$T/x; if [ ! -d $X ]; then mkdir -p $X/rebuild; for e in $(ls -A $S/wt_coord | grep -vE '^(rebuild|\.git)$'); do ln -s $S/wt_coord/$e $X/$e; done; for e in $(ls -A $S/wt_coord/rebuild); do case $e in include|src|tests) ;; *) ln -s $S/wt_coord/rebuild/$e $X/rebuild/$e;; esac; done; git -C $R archive origin/FullDecomp rebuild/include rebuild/src rebuild/tests | tar -x -C $X; cp -r stage/. $X/; fi
n=0; for f in $(cd stage; find rebuild/src -name '*.cpp' 2>/dev/null); do n=$((n+1)); a=$(basename $f .cpp | grep -oE '[0-9a-f]{8}$'); (d=$T/$a; mkdir -p $d; fl=$(grep -m1 '^// *Flags:' $X/$f | tr -d '\r' | sed 's/.*Flags: *//;s/ *(.*//'); bash -c "source $S/sr/SR8/env.sh; export FABLE_ROOT=$X; cd \$FABLE_ROOT; flock $S/sr/.review_slot.$((n%2)) timeout 100 python3 -I -B \$LT/pk_all/one.py $X/$f $a $d $fl" > $d/out 2>&1; echo "   $a $(grep -m1 ^grade $d/out | cut -c1-44) NEQ[$(grep -E '^ +NEQ' $d/out | awk '{print $3}' | sort -u | tr '\n' ' ')]") & done 2>/dev/null; wait 2>/dev/null
echo "== call targets (name in the object against retail; BAD = the name belongs to another address):"; python3 -I $S/wt_coord/tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/calltargets.py $K $T --root $S/wt_coord --exe /opt/fable_retail/Fable.exe | grep -v '^stand-in' | tail -25 | cut -c1-330
