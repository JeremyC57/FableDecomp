# gq.sh kNN:KIT ... : pre-check of the finished folder (7b between the kit's objects, land_check LAND_PRE with the tracker), then the gate; my gate tree under w2/wtb6.lock
cd LANEROOT/p9_b6; exec 8> w2/wtb6.lock; flock 8
for x in "$@"; do k=${x%%:*}; n=${x#*:}
{ bash tools/pre7b.sh $k ../codex_review/kits/$n && bash tools/landpre.sh $n; } > $k/landpre.out 2>&1 || { { echo "STOP pre-check, gate not run"; tail -5 $k/landpre.out; echo GATE_DONE $n; } > $k/gate.out; continue; }
flock LANEROOT/gate.lock bash tools/gate.sh $n > $k/gate.out 2>&1; done
