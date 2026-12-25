# line.sh KIT README_DRAFT "TITLE": the build line of a kit of D1, only after the coordinator's word (work trees at the newest head: chain_hdr.sh moves wt_cb3, step 0 here moves wt_cb3_t). Logs under the names that fill.py and finkit.sh read. Stops at the first fault; the README step (finkit.sh KIT README_DRAFT) is run by hand after reading the logs
K=$1; T=$3; L=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3; S=/tmp/claude-0/s/912842151751/scratchpad
[ -n "$T" ] && [ -f "$2" ] && [ -f $L/in/$K/EDITS.tsv ] || { echo "usage: line.sh KIT README_DRAFT TITLE (in/KIT/EDITS.tsv must exist)"; exit 1; }
[ "$DRY" = 1 ] && { echo "DRY $K | $2 | $T"; exit 0; }
git -C $S/wt_cb3 fetch -q origin FullDecomp-C; for w in wt_cb3 wt_cb3_t; do [ -z "$(git -C $S/$w status --porcelain -- rebuild tools ghidra_out | head -1)" ] || { echo "STOP $w not clean"; exit 1; }; git -C $S/$w checkout -q --detach origin/FullDecomp-C || exit 1; done; echo "head $(git -C $S/wt_cb3_t rev-parse --short=10 HEAD)"
grep -q "^== $K .* 0 pairs" $L/d1/chk_$K.out || { echo "STOP clash: run d1/chk.sh first"; exit 1; }
bash $L/tools/chain_hdr.sh $K "$T" > $L/$K.chain.log 2>&1; grep -q "^CHAINDONE $K" $L/$K.chain.log || { echo "STOP chain"; tail -5 $L/$K.chain.log; exit 1; }
grep " STOP" $L/$K.step6.txt && { echo "STOP step 6"; exit 1; }
bash $L/tools/preb.sh $K > $L/$K.pb.log 2>&1; grep "STOP\|PREBDONE" $L/$K.pb.log; echo LINEDONE
