# post.sh KIT BASE GROUPTEXT [NOTES]: after bg.sh, in the clean tree wt_cb4_t: VT files and logs to the kit, bookings, tests, README
source ${ENVF:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB4/cb.sh}; cd $W; K=$1; O=$L/b/$K; D=$KITS/$K
[ -z "$(git status --porcelain -- rebuild | head -1)" ] || { echo "tree not clean"; exit 1; }
for f in VT_ACCEPT VT_GONE T3_ADD; do [ -f $O/$f.tsv ] && cp $O/$f.tsv $D/; done; mkdir -p $D/logs; [ -d $O/logs ] && cp -r $O/logs/. $D/logs/
nice -n 10 python3 $L/tools/pk5.py $K write | tee $L/$K.pk5.txt; tail -1 $L/$K.pk5.txt | grep -q ' 0 with a slot-0 home' || nice -n 10 python3 $L/tools/pk5.py $K | tee $L/$K.pk5.txt
nice -n 10 python3 $LT/link_first/coordinator/kit_tests.py $K > $D/logs/kit_tests.log 2>&1; tail -1 $D/logs/kit_tests.log
python3 $L/tools/readme_tab.py $K $2 "$3" $4
python3 $L/tools/srch.py $K | tail -2
python3 $L/tools/cover.py $K $2 readme | tail -1
python3 $L/tools/kinds.py $K $2
bash $L/tools/sel_cb.sh $K 2>&1 | tail -30
python3 $L/tools/small.py $K $2 readme | tail -1
python3 $L/tools/vtident.py $K || echo "VTIDENT STOP $K"
