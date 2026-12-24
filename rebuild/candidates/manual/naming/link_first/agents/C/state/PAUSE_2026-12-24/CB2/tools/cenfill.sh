# cenfill.sh [ROWFILE] : fills my own census cache ($L/cens/census/cache, hard links to the shared one + new entries) for the rows whose current text of wt_cb2_h has no entry
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh; export FABLE_ROOT=$S/wt_cb2_h FABLE_REPO=$S/wt_cb2_h GEN4_WT=$S/wt_cb2_h; cd $FABLE_ROOT; M=$L/cens/miss.$$
python3 - ${1:-} > $M <<'P'
import sys,os
sys.path.insert(0,os.environ['LT']+'/naming_batch'); import census_pairs as CP
A=set(open(sys.argv[1]).read().split()) if len(sys.argv)>1 else None
print('\n'.join(CP.pairs('.',os.environ['L']+'/cens/census/cache',addrs=A)[1]))
P
echo "missing $(grep -c . $M) $(date +%T)"; for w in 0 1; do S=$L/cens CENSUS_TAG=cb2$$_ nice -n 15 python3 $S/census/drv.py $w 2 $M > $L/cens/census/logs/cb2_$w.log 2>&1 & done; wait; tail -qn1 $L/cens/census/logs/cb2_[01].log | cut -c1-200; echo "CENFILL done $(date +%T)"
