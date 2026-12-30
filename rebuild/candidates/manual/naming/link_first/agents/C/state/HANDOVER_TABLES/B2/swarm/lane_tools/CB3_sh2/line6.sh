# line6.sh KIT README_DRAFT "TITLE": build line of the C_SPAWNEDHDR kits (one switch line per row); run through build.sh
K=$1; T=$3; L=SCRATCH/lanes/CB3; S=SCRATCH
[ -n "$T" ] && [ -f "$2" ] && [ -f $L/in/$K/EDITS.tsv ] || { echo "usage"; exit 1; }
git -C $S/wt_cb3 fetch -q origin FullDecomp-C; for w in wt_cb3 wt_cb3_t; do [ -z "$(git -C $S/$w status --porcelain -- rebuild tools ghidra_out | head -1)" ] || { echo "STOP $w not clean"; exit 1; }; git -C $S/$w checkout -q --detach $(cat SCRATCH/lanes/CB3/sh2/PIN 2>/dev/null || echo origin/FullDecomp-C) || exit 1; done; echo "head $(git -C $S/wt_cb3_t rev-parse --short=10 HEAD)"
bash $S/research/censuscheck.sh $S/wt_cb3 || { echo "STOP census"; exit 1; }
python3 -B $L/sh2/basesame.py $S/wt_cb3 $L/in/$K || { echo "STOP base text"; exit 1; }
{ grep -q ", 0 clashes," $L/in/$K/logs/6b.txt 2>/dev/null && [ $L/in/$K/logs/6b.txt -nt $L/sh2/PIN ] && echo "6b ahead: the official strongdef_check.py, 0 clashes"; } || grep -q "^== $K .* 0 pairs" $L/d1/chk_$K.out || python3 -B $L/hn/headpairs.py run $K || { echo 'STOP clash: 0 pairs expected, or only pairs that HEAD has'; exit 1; }
bash $L/tools/chain_hdr.sh $K "$T" > $L/$K.chain.log 2>&1; grep -q "^CHAINDONE $K" $L/$K.chain.log || { echo "STOP chain"; tail -5 $L/$K.chain.log; exit 1; }
n=$(grep -c . $L/in/$K/rows.txt); m=$(grep -o "^build: [0-9]*" $L/$K.build.log | cut -d" " -f2); [ "${m:-0}" -ge $n ] && [ $(wc -l < $L/b/$K/LEFT.tsv) -le 1 ] || { echo "STOP not every row proven"; cat $L/b/$K/LEFT.tsv; exit 1; }
grep " STOP" $L/$K.step6.txt && { echo "STOP step 6"; exit 1; }
bash $L/tools/preb.sh $K > $L/$K.pb.log 2>&1; grep "STOP\|PREBDONE" $L/$K.pb.log; grep -q STOP $L/$K.pb.log && { echo "STOP pre-check"; exit 1; }; echo LINEDONE
