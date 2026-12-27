S=$S; sleep 5; while pgrep -f census/drv.py >/dev/null; do sleep 5; done
r=$(source $S/wine/env.sh >/dev/null 2>&1; cd $S/wt_census; export FABLE_ROOT=$PWD; python3 - <<P
import sys; sys.path[:0]=['tools/decomp_pipeline/linux_lane/lane_tools/naming_batch']; import census_pairs as CP
ent=CP.catalog('.'); o,m=CP.pairs('.','$S/census/cache',set(ent)); print('rows',len(ent),'without',len(m))
P
); echo "$r"; case "$r" in *"without 0") bash $S/lanes/GATE/run.sh $1;; *) echo "CENSUS NOT COMPLETE, not gated";; esac
