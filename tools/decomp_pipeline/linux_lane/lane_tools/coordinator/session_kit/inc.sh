cd /home/user/FableDecomp; export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1; export PYTHONDONTWRITEBYTECODE=1
L=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad/r29/hp33land; LT=tools/decomp_pipeline/linux_lane/lane_tools; side=$1; P=$L/inc_$side; mkdir -p $P/rc
python3 -B $LT/recheck.py $P/rc 006eae20 00bc5ff0 006f8010 0056ad40 00661600 0092c520 004375e0 0079deb0 008cf0c0 006cb5f0 0087ebd0 > $P/recheck.log 2>&1
timeout 3600 env LANDVERIFY_WORK=$P/wd python3 -u -B $LT/vland.py $P/rc/payload.json $P/rc/oracle.tsv --recheck-landed > $P/vland.log 2>&1
grep -E "^[0-9a-f]{8} " $P/vland.log | head -20; echo INC_DONE_$side
