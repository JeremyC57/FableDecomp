# hdreqd.sh KIT.. : main's hdreq.py (unchanged but for its folders) on the DRAFT headers r/KIT/inc, before the build; result r/KIT/hdreqd.txt
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2
for k in "$@"; do D=$L/tmp/hdr/$k; [ -n "$(find $L/r/$k/inc -name "*.h" 2>/dev/null | head -1)" ] && [ -s $L/r/$k/in.txt ] || { echo "STOP HDREQ $k: no draft header or no in.txt" | tee $L/r/$k/hdreqd.txt; exit 1; }; rm -rf "${L:?}/tmp/hdr/${k:?}/stage"; mkdir -p $D/stage/rebuild/include $L/tmp/eq; cp -r $L/r/$k/inc/. $D/stage/rebuild/include/; tr -s ' \n' '\n' < $L/r/$k/in.txt > $D/rows.txt
(. $L/e_g.sh; export S FABLE_EXE; nice -n 10 python3 $L/tools/hdreqd.py $k 2) > $L/r/$k/hdreqd.txt 2>&1; done; echo HDREQD_DONE $*
