. /tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/lanes/LK2/chainenv.sh
export OLD_LP=$L/lp1 OLD_ROOT=$S/wt_census LP=$L/lp4 FABLE_ROOT=$L/root CENSUS_ROOT=$S/wt_census CENSUS_CACHE=$S/census/cache NW=2
[ "$(git -C $S/wt_census rev-parse HEAD)" = fa48c665c690db6260517216836ba8de8d1bc433 ] || { echo "carry FAILED: census tree moved"; exit 1; }
date -u; nice -n 10 bash $T/probe/carry.sh; rc=$?; date -u; [ $rc = 0 ] && echo "carry ended rc 0" || echo "carry FAILED rc $rc"
