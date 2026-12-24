# tchoff.sh: offcheck.sh for the four edited headers of C_TCHOMES_1, one after another
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB3/cb.sh; cd $W; git checkout -q -- .
for h in CTCDegradableBase CSteeringAgent CCreatureAction_LeapLong CTCCreatureModeManager; do echo "== $h"; diff -u --label a/rebuild/include/engine/$h.h --label b/rebuild/include/engine/$h.h rebuild/include/engine/$h.h $L/in/C_TCHOMES_1/hdr/$h.h > $L/nv/$h.diff; bash $L/tools/offcheck.sh $L/nv/$h.diff engine/$h.h | tail -4; done; echo OFFDONE
