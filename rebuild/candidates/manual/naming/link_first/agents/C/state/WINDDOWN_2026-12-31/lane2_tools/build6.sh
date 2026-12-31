# build6.sh KIT WORKDIR : the one build of a kit (owner and main, 2026-12-30), in place of pre6.sh: the kit's own land_check.sh first with LAND_PRE=1 (logs/precheck.log, ends PRECHECK_PASS), then,
# on a clean tree, with LAND_BUILDER=1 (logs/land_check.log, ends BUILDER_PASS and the fingerprint of FILES.tsv). On its objects: step 7b (own7b.sh), steps 7c and 7d of ALL owners and the
# selection report (names1/proofs.sh), which the landing reads for the first time otherwise. As in pre6.sh, outside copies that differ (6b) are a stop until main has judged them (finu.sh).
# Result KIT.pre6.txt, last line PRE6 OK or PRE6 STOP (the word that the later scripts read). HEAD's objects of the owners come from respell_batch.py (WORKDIR/KIT/_work/obj/<row>.head.obj).
source ${CB2_ENV:-/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/e.sh}; cd $W; K=$1; OB=$2/$K/_work/obj; X=$KITS/$K; OUT=$L/run_$K; T=$L/$K.pre6.txt; bad=0; : > $T
D=$W/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K; ps(){ echo "$*" | tee -a $T; }; tr_(){ git checkout -q -- . ; git clean -fdq rebuild tools ghidra_out; }
inst(){ tr_; rm -rf "${D:?}"; mkdir -p $(dirname $D); cp -r $X $D; rm -rf $D/_work; mkdir -p $D/logs; }
end(){ tr_; [ $bad = 0 ] && ps "PRE6 OK $K $(date +%T)" || ps "PRE6 STOP $K $(date +%T)"; exit $bad; }
ps "cache: $(python3 $S/swarm/tool/ppclean.py fix | head -1)"
ps "stage at the start: $(KITS=$KITS bash $S/lanes/CB1/t/stagesha.sh $K | head -1)"
python3 -I $S/swarm/tool/unwindself.py $X | cut -c1-250 | tee -a $T; [ ${PIPESTATUS[0]} = 0 ] || { ps "unwind rows without the new name of their parent (SELF_SYMBOLS.tsv)"; bad=1; end; }
python3 -I $S/swarm/tool/testhash.py $X/stage/rebuild | cut -c1-250 | tee -a $T; [ ${PIPESTATUS[0]} = 0 ] || { ps "a test holds the number of an unnamed namespace"; bad=1; end; }   # main, 30 Dec
h=$(git log -1 --format=%h); inst; LAND_PRE=1 nice -n 10 bash $D/land_check.sh $OUT > $L/$K.precheck.log 2>&1; sed "s#$S#\$S#g" $L/$K.precheck.log > $X/logs/precheck.log; ps "steps 1 to 4: $(tail -1 $L/$K.precheck.log)"
# (as pre6_steps.sh) LAND_PRE leaves out step 4w, which refreshes the hashes of DATUM_WITNESSES.tsv, so step 8 reads such a row as open. When every line it stops for is a row of that table and
# nothing is missing (dw_trk.py only), the builder's run decides: it runs 4w and step 8 itself and stops when the row does not keep its state.
dw=0; if [ -s $D/DATUM_WITNESSES.tsv ] && [ "$(tail -1 $L/$K.precheck.log)" = "CHAIN_STOP tracker" ] && python3 $L/tools/dw_trk.py only $D $OUT; then dw=1; ps "pre-check: only rows of DATUM_WITNESSES.tsv stop it ($(grep -c '^UNEXPECTED' $OUT/tracker.txt)); step 4w and step 8 of the builder's run decide"; fi
[ $dw = 1 ] || [ "$(tail -1 $L/$K.precheck.log)" = "KIT_${K}_PRECHECK_PASS" ] || { tail -5 $L/$K.precheck.log | cut -c1-300 | tee -a $T; bad=1; end; }
inst; LAND_BUILDER=1 bash $S/gate_slot.sh nice -n 10 bash $D/land_check.sh $OUT > $L/$K.land_check.log 2>&1; sed "s#$S#\$S#g" $L/$K.land_check.log > $X/logs/land_check.log
fp=$(tail -n +2 $X/FILES.tsv | cut -f1,2 | sha1sum | cut -c1-40); ps "builder at $h: $(tail -1 $L/$K.land_check.log)"
[ "$(tail -1 $L/$K.land_check.log)" = "KIT_${K}_BUILDER_PASS $fp" ] || { tail -8 $L/$K.land_check.log | cut -c1-300 | tee -a $T; bad=1; end; }
echo "$h" > $X/logs/GATED_AT.txt; echo "$K $h builder" >> $L/gated_at.txt
awk '/^\[step 6b\]/{p=1;next} /^\[step /{p=0} p' $L/$K.land_check.log > $OUT/STRONGDEF.out; n=$(grep -oE '^[0-9a-f]{8}' $D/SELF_SYMBOLS.tsv $D/OWNERS.tsv -h | sort -u | grep -c .)
s5=$(grep "^\[step 5\]" $L/$K.land_check.log | tail -1); if [ -n "$s5" ]; then ps "step 5: passed inside the builder's run ($n owners; $s5)"; else ps "step 5: no line in the builder's log"; bad=1; fi
ps "4c: $(tail -1 $OUT/CALLTARGETS.txt | cut -c1-200)"; ps "4d: $(tail -1 $OUT/ROWDATA.txt | cut -c1-200)"
grep -vE '^warning' $OUT/STRONGDEF.out | cut -c1-260 | tail -12 | tee -a $T
grep -q "^strong-definition pre-check:.*, 0 clashes," $OUT/STRONGDEF.out || { ps "6b: the clash count is not 0"; bad=1; }
grep -q "^new-self check.*, 0 pre-existing outside copies" $OUT/STRONGDEF.out || { python3 $L/tools/outok6.py $K $OUT > $OUT/OUTOK.txt 2>&1 && tail -1 $OUT/OUTOK.txt | grep -q "^OUTOK $K lines [0-9]* copies [0-9]* stops 0$" && ps "6b: $(tail -1 $OUT/OUTOK.txt)"; } || { tail -4 $OUT/OUTOK.txt | cut -c1-250 | tee -a $T; ps "6b: outside copies that differ are listed"; bad=1; }   # only the exact copies of DIFFCOPY_OK.txt (read by main), unused and as at HEAD
v=$(grep -c . $OUT/VT.txt); a=$(grep -vc 'GATE2 OK' $OUT/VT.txt); ps "6: $((v-a)) rows pass, $a stop$([ $a = 0 ] || echo ", $a accepted by A")"
mkdir -p $OUT/own_head; for r in $(grep -oE '^[0-9a-f]{8}' $D/SELF_SYMBOLS.tsv $D/OWNERS.tsv -h | sort -u); do [ ! -f $OB/$r.head.obj ] || cp $OB/$r.head.obj $OUT/own_head/$r.obj; done
nice -n 10 bash $L/tools/own7b.sh $D $OUT > $OUT/OWN7B.txt 2>&1 || bad=1; grep -v '^$' $OUT/OWN7B.txt | cut -c1-400 | tail -4 | tee -a $T
# used copies: on this run's objects, the kit still applied in $W (its tables name the homes). A used copy that differs, a missing object or a crash is a stop
PYTHONDONTWRITEBYTECODE=1 PYTHONPATH=$S/lanes/CB1/t W=$W FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe" nice -n 10 python3 $S/lanes/CB1/t/usedcopies.py --all $OUT/lv $X/rows.txt > $OUT/USEDCOPIES.txt 2>&1; uc=$?
u=$(awk -F'\t' '$5 ~ /^USED/' $OUT/USEDCOPIES.txt | grep -c .); no=$(grep -c NOOBJ $OUT/USEDCOPIES.txt); ps "used copies: rc $uc, differ $u, without an object $no, unused that differ $(awk -F'\t' '$5=="unused" && $6 ~ /DIFF/' $OUT/USEDCOPIES.txt | grep -c .)"
python3 $L/tools/usedok.py $K $OUT/USEDCOPIES.txt $OUT > $OUT/USEDOK.txt 2>&1; uo=$?; tail -4 $OUT/USEDOK.txt | cut -c1-250 | tee -a $T   # main, 2026-12-30: only a pair of r/KIT/USED_OK.txt passes, and only when the copy has the bytes and relocations of HEAD's object
{ [ "$uc" = 0 ] || { [ "$uc" = 1 ] && [ "$u" -gt 0 ]; }; } && [ "$uo" = 0 ] && tail -1 $OUT/USEDOK.txt | grep -q "^USEDOK $K used $u accepted $u stops 0$" && [ "$no" = 0 ] && ! grep -q '^Traceback' $OUT/USEDCOPIES.txt || { ps "used copies: not clean (run_$K/USEDCOPIES.txt)"; bad=1; }
tr_; nice -n 10 bash $S/swarm/names1/proofs.sh $K $OUT $OUT $W $OUT/proofs > $OUT/PROOFS.txt 2>&1; cut -c1-300 $OUT/PROOFS.txt | grep -v "^SELREADME" | tail -20 | tee -a $T
grep -qE "^PROOFS $K 7c owners [0-9]+ 7d rows [0-9]+ without an object 0 FAIL 0$" $OUT/PROOFS.txt && grep -q "^home_change rc 0$" $OUT/PROOFS.txt || { ps "7c, 7d or the selection report: not clean (run_$K/PROOFS.txt)"; bad=1; }
# Fable.exe: the objects of THIS run, all bytes and every relocation's target (main's research/exekit.sh); store.sh reads research/rd_KIT/exe.out
# names with the number of an unnamed namespace, read from this run's objects; nameshere.py proves each line, a refusal is a stop (main, 30 Dec)
{ [ ! -s $L/r/$K/NAMES_HERE.want ] || python3 $L/tools/nameshere6.py $K $OUT; } > $OUT/NAMES_HERE.txt 2>&1 && python3 -I $S/swarm/tool/nameshere_built.py $K $OUT/lv >> $OUT/NAMES_HERE.txt 2>&1 && cat $( [ -s $L/r/$K/NAMES_HERE.want ] && echo $OUT/names_here.in ) $S/tmp1/nh_$K.tsv | sort -u > $OUT/names_here.all && { [ ! -s $OUT/names_here.all ] || python3 $S/swarm/tool/nameshere.py $K $OUT/names_here.all >> $OUT/NAMES_HERE.txt 2>&1; } || { ps "names_here: refused (run_$K/NAMES_HERE.txt)"; bad=1; }; grep -v "^ok" $OUT/NAMES_HERE.txt | tail -3 | cut -c1-250 | tee -a $T
bash $S/research/exekit.sh $K $OUT/lv > $OUT/EXEKIT.txt 2>&1; xr=$?; xl=$(tail -1 $S/research/rd_$K/exe.out 2>/dev/null); ps "exekit: exit $xr, $xl"; grep "^NO OBJECT\|^NO TEXT" $OUT/EXEKIT.txt | tee -a $T
[ $xr = 0 ] && grep -qE '^rc 0 stage [0-9a-f]{40}' <<< "$xl" && ! grep -q "^NO OBJECT\|^NO TEXT" $OUT/EXEKIT.txt || { ps "exekit: not clean (run_$K/EXEKIT.txt)"; bad=1; }
end
