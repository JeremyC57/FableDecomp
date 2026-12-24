# pcache.sh ROWFILE...: private census cache $L/cs/census/cache (links to the shared one, which stays untouched) with entries for the rows at the tree's HEAD; run in a clean tree. Prints rows filled and rows still missing.
source ${ENVF:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/t.sh}; cd $W; R=$S/census; P=$L/cs/census; mkdir -p $P/logs $P/work
[ -d $P/cache ] || cp -rs $R/cache $P/cache
grep -ohE '00[0-9a-f]{6}' "$@" | sort -u > $P/want.txt
python3 - $P <<'Q'
import sys,os; sys.path.insert(0,os.environ['N']); import census_pairs as CP
P=sys.argv[1]; w=open(P+'/want.txt').read().split(); o,m=CP.pairs('.',P+'/cache',set(w)); open(P+'/fill.txt','w').write('\n'.join(m)+('\n' if m else '')); print('rows',len(w),'without an entry',len(m))
Q
[ -s $P/fill.txt ] || exit 0
cp -n $R/ovr.json $P/ 2>/dev/null; (export S=$L/cs FABLE_ROOT=$W CENSUS_OVERRIDE=$P/ovr.json CENSUS_TAG=p- PYTHONDONTWRITEBYTECODE=1; nice -n 10 python3 $R/drv.py 0 1 $P/fill.txt > $P/logs/fill.out 2>&1); tail -n 2 $P/logs/fill.out
python3 - $P <<'Q'
import sys,os; sys.path.insert(0,os.environ['N']); import census_pairs as CP
P=sys.argv[1]; w=open(P+'/want.txt').read().split(); o,m=CP.pairs('.',P+'/cache',set(w)); print('still without an entry',len(m),m[:20])
Q
