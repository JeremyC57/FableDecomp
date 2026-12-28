# go.sh KIT RDIR [build] : rk1 (compile, names, pairs), rk2 (name agreement), hp (header policy), rkfix (comments), lmod (local models), outclash (6b ahead), rk3 (class tables, used copies); with 'build' the kit build follows (bk.sh, own commit base)
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; K=$1; R=$L/r/$K; T=$L/tools
[ -d $R/e ] && [ -n "$(find $R/e $R/inc -name '*.cpp' -newer $R/more.patch -o -name '*.h' -newer $R/more.patch 2>/dev/null | head -1)" ] && { echo 'GO: texts newer than the patches, rehd.sh'; bash $T/rehd.sh $K; }   # 2026-12-24: a rebuild ran with old patches
{ [ -s $R/in.txt ] && ! grep -qvE '^[0-9a-f]{8}$' $R/in.txt && [ -z "$(sort $R/in.txt | uniq -d)" ]; } || { echo "GO STOP in.txt: one address per line, none twice"; exit 1; }   # 2026-12-27: a file on one line was read as one row by copychk
[ "$3" = build ] && bash $T/lowload.sh
bash $T/rk1.sh $K $R/in.txt $2 || exit 1; tail -1 $R/rk1.txt | grep -q "bad 0" || { echo "GO bad rows, once more: $(tail -1 $R/rk1.txt)"; bash $T/rk1.sh $K $R/in.txt $2 || exit 1; tail -1 $R/rk1.txt | grep -q "bad 0" || { echo "GO STOP bad rows: $(tail -1 $R/rk1.txt)"; exit 1; }; }   # 2026-12-25: a build ran with a row left over
bash $T/cenfull.sh $S/wt_cb2_g || { echo "GO STOP census/cache has a gap"; exit 1; }; bash $T/rk2.sh $K; grep "RK2 STOP" $R/rk2.txt && { echo "GO STOP rk2: census/cache not filled for this head"; exit 1; }; python3 $T/hp.py $K | tee $R/hp.txt; (. $L/e.sh; python3 $T/rkfix.py $K)
bash $T/lmod.sh $K $2; grep -q ", OK$" $R/lmod.txt || lm=1        # A's shipping check on the texts
exec 5> $L/G.lock; flock 5   # main, 2026-12-26: no gate of mine changes wt_cb2_g while the checks below read it (orphan_check keeps names under the key of the text it read first: wrong entry of 0096af60 in $S/orphan_cache)
(. $L/e.sh; cd $S/wt_cb2_g; nice -n 10 python3 $T/outclash.py $K 40 > $R/outclash.txt 2>&1); grep "^CLASH\|^OUTCLASH\|census failed" $R/outclash.txt | cut -c1-300        # gate step 6b ahead of the build
(. $L/e_g.sh; cd $S/wt_cb2_g; nice -n 10 python3 $T/newdef.py $K > $R/newdef.txt 2>&1); grep "CLASH\|^HEADPAIR\|^SELECTION\|^NEWDEF\|failed" $R/newdef.txt | cut -c1-300        # 2026-12-25: the same for thin rows inside the kit
bash $L/r/copychk.sh $K > $R/copychk.txt 2>&1; grep -v "THROUGH" $R/copychk.txt | cut -c1-300        # main, 2026-12-25: every copy of the new objects, thin rows through their new parents, against Fable.exe
if [ "$3" = build ]; then
  python3 $T/pkdok.py $K && grep -q " stale 0 " $R/copychk.txt && ! grep -q "READER FAILED" $R/copychk.txt || { echo "GO STOP copychk"; exit 1; }
  python3 $L/r/g0.py $K > $R/g0.txt 2>&1; grep "slot 0 in Fable.exe [0-9a-f]" $R/g0.txt | grep -v "not landed$" | cut -c1-260 | tee $R/g0.stop; [ -s $R/g0.stop ] && [ ! -f $R/g0.ok ] && { echo "GO STOP g0: a deleting destructor of the kit has a landed home under another name"; exit 1; }   # 2026-12-25: gate step 5
  python3 $L/r/newspell.py $K > $R/newspell.txt 2>&1; grep NEWSPELL $R/newspell.txt | cut -c1-260; grep -q 'PDBs: 0$' $R/newspell.txt || [ -f $R/newspell.ok ] || { echo "GO STOP newspell: a callee gains a spelling that no table and no PDB has"; exit 1; }   # 2026-12-25: gate step 4, 0x0097D6F0
  bash $T/selfnames.sh || { echo "GO STOP selfnames"; exit 1; }
  FABLE_EXE="${FABLE_EXE:-/tmp/claude-0/s/912842151751/scratchpad/dl/game/Fable The Lost Chapters/Fable.exe}" python3 $T/calltgt.py $K > $R/calltgt.txt 2>&1 || { echo "GO STOP calltgt: a copy calls a function without a home where Fable.exe calls another one"; grep "NEW\|Error" $R/calltgt.txt | cut -c1-300; exit 1; }; tail -n 1 $R/calltgt.txt   # C_AISTATE_2 0x008FE616, 2026-12-27
  python3 $T/thinflags.py $K > $R/thinflags.txt 2>&1; cat $R/thinflags.txt; grep -q 'other flags 0$' $R/thinflags.txt || [ -f $R/thinflags.ok ] || { echo "GO STOP thinflags"; exit 1; }   # 2026-12-26: a thin row with its own /Os compiled the shared header's speed copy for size (00903216)
  bash $L/r/acc.sh $K > $R/access.txt 2>&1; grep -q 'wrong 0$' $R/access.txt || [ -f $R/access.ok ] || { echo "GO STOP access"; tail -5 $R/access.txt | cut -c1-250; exit 1; }   # main, 2026-12-25
  bash $L/r/sd7.sh $K > $R/sd7.out 2>&1; tail -1 $R/sd7.out; grep -q "^SD7 $K clashes 0 1$" $R/sd7.out || { echo "GO STOP sd7: a pick-any copy of a strong home (step 6b)"; grep ^CLASH $R/sd7.out; exit 1; }   # C_IPTR_1, 2026-12-25 20:07
  python3 $T/alignchk.py $K > $R/alignchk.txt 2>&1; grep -v "^NOT READ" $R/alignchk.txt; grep -q "to look at 0$" $R/alignchk.txt || python3 $T/alignok.py $K $R/alignchk.txt || { echo "GO STOP alignchk: the alignment of an own function changes without need"; exit 1; }   # C_ACTION_11 0x008CF8F0, 2026-12-25 21:02
  python3 $L/tools/flagline.py $K > $R/flagline.txt || { echo "GO STOP flagline: a // Flags: line differs from the catalog flags"; cat $R/flagline.txt | cut -c1-200; exit 1; }   # CB1's check, main 2026-12-26
  python3 $T/joins.py $K > $R/joins.txt 2>&1; cut -c1-400 $R/joins.txt; grep -q "joining from outside 0 " $R/joins.txt || { echo "GO STOP joins: rows outside the list that include a changed file of the kit; they need a claim"; exit 1; }   # C_STREAMTAB_1, 2026-12-26
  python3 $T/pairhome.py $K > $R/pairhome.txt 2>&1; tail -1 $R/pairhome.txt; grep -q "right name: 0$" $R/pairhome.txt || { echo "GO STOP pairhome: a call loses the right name of its target"; exit 1; }   # C_IPTR_1, 2026-12-25 19:30
  [ -z "$lm" ] || { echo "GO STOP local models"; exit 1; }
  ! grep -h REVIEW $R/lmod.txt || [ -f $R/review.ok ] || { echo "GO STOP local models REVIEW: a question to answer before the sha"; exit 1; }   # main, 2026-12-26 08:36
  python3 $T/newnames.py $K pre || { echo "GO STOP newnames"; exit 1; }
  (cd $S/wt_cb2_h; L=$L python3 $T/desccheck.py $K) | tee $R/desc.txt | tail -2; grep -q "open 0$" $R/desc.txt || { echo "GO STOP desccheck: an old line of descriptive_names.tsv"; exit 1; }   # C_PERSTAB_2, 2026-12-26
  grep -q "^OUTCLASH.* clashes 0$" $R/outclash.txt || { echo "GO STOP outclash"; exit 1; }
  bash $L/tools/newhdr_local.sh $K | tee $R/newhdr_local.txt; grep -q "^NEWHDR_LOCAL $K open 0$" $R/newhdr_local.txt || { echo "GO STOP newhdr_local: a text of the kit still models a class whose shared header the kit brings"; exit 1; }   # 2026-12-27, C_PGUI_1 0043b570
  grep -q "^NEWDEF.* clashes 0$" $R/newdef.txt || { echo "GO STOP newdef"; exit 1; }
  ! grep -q "^unused" $R/outclash.txt || { [ -f $R/unused.ok ] && [ "$(grep -c ^unused $R/outclash.txt)" = "$(head -1 $R/unused.ok)" ]; } || { echo "GO STOP outside copies that differ ($(grep -c ^unused $R/outclash.txt))"; exit 1; }   # BUILDER_BRIEF_2 point 11
  tail -1 $R/hp.txt | grep -q "gain 0" || { echo "GO STOP policy"; exit 1; }
  python3 $T/lostlines.py $K > $R/lostlines.txt 2>&1; cut -c1-200 $R/lostlines.txt   # to read: a landing after the draft that the kit's header would take back (CSystemManager.h, 2026-12-26 23:0x)
  python3 $T/pairbind.py $K > $R/pairbind.txt 2>&1; grep "STOP\|MOVED\|moved" $R/pairbind.txt | cut -c1-260; grep -q " 0 stops$" $R/pairbind.txt || { echo "GO STOP pairbind: a call gets a name that is bound to another address"; exit 1; }   # C_AISTATE_7, 2026-12-26 22:37
  (cd $S/wt_cb2_g; python3 $T/selfmulti.py $K) > $R/selfmulti.txt 2>&1 || { cat $R/selfmulti.txt; echo "GO STOP selfmulti: extra/$K/SELF_MULTI_OK.tsv has no line"; exit 1; }   # 2026-12-27, C_TAVERN_1 01229150
  (. $L/e_g.sh; cd $S/wt_cb2_g; python3 $T/twoname.py $K) > $R/twoname.txt 2>&1; cut -c1-300 $R/twoname.txt; two=; for t in $(awk '$1=="TWO"{print $3}' $R/twoname.txt); do grep -q "^$t" $L/extra/$K/EXPECTED_ADD.tsv 2>/dev/null || two="$two $t"; done; [ -z "$two" ] || { echo "GO STOP twoname:$two keep two names and EXPECTED_ADD.tsv has no line for them"; exit 1; }; grep -q "^$K addresses with two names" $R/twoname.txt || { echo "GO STOP twoname did not end"; exit 1; }   # main, 2026-12-27, C_PSCTAB_1 00af1280: a caller outside keeps another name
  (cd $S/wt_cb2_g; python3 $T/eclose.py $K) > $R/eclose.txt 2>&1; cut -c1-300 $R/eclose.txt; grep -q "^ECLOSE $K open .* missing 0$" $R/eclose.txt || { echo "GO STOP eclose: a _\$E row closes with its variable and EXPECTED_ADD.tsv has no line for it (or the check did not end)"; exit 1; }   # main, 2026-12-27, C_PGUIDEF_1 01228b30 0121a350
  python3 $T/selchange.py $K > $R/selchange.log 2>&1; grep "^HOMECHANGE" $R/selchange.log | cut -c1-400; grep -q "^HOMECHANGE $K .*-> OK$" $R/selchange.log || { echo "GO STOP selchange: HOME_CHANGE.tsv and the measured changes differ"; exit 1; }   # main, 2026-12-26 22:40
  for x in all:_all.txt ren:_ren.txt; do :; done; cp $R/all.txt $R/b_all.txt; cp $R/ren.txt $R/b_ren.txt; cp $R/pairs.tsv $R/b_pairs.tsv; [ ! -f $R/anon.txt ] || python3 $L/tools/anonfix.py $R/anon.txt $R/b_pairs.tsv;   # A, 2026-12-25: table lines carry the hash of Fable.exe's RTTI
  [ ! -f $R/PAIRS_ADD.tsv ] || { cat $R/PAIRS_ADD.tsv >> $R/b_pairs.tsv; echo "PAIRS_ADD $K $(grep -c . $R/PAIRS_ADD.tsv) lines"; }   # 2026-12-27: a used copy whose name moves to another home in this kit: identity line (row, name, name, new home), form of the landed C_DSHOWTAB_1 (0x00CAFCE0)
  python3 $T/basepair.py $R | cut -c1-200; [ ${PIPESTATUS[0]} = 0 ] || { echo "GO STOP basepair"; exit 1; }   # a variable and a member of it under one name: only the line of the variable
  python3 $T/oldpre.py $K > $R/oldpre.txt 2>&1 || { echo "GO STOP oldpre: a table line that the builder keeps without a word (texts in oldpre_*.tsv, for extra/$K)"; tail -3 $R/oldpre.txt | cut -c1-300; exit 1; }; tail -1 $R/oldpre.txt   # main, 2026-12-27, C_STATICS_2 AgentLists
  cp $R/patch.final $R/b.patch
  [ ! -f $R/anon.txt ] || grep -q " " $R/anon.txt || python3 $L/tools/anonleaf.py $R/b.patch $(cat $R/anon.txt)
  bash $T/textcens.sh $K fill
  bash $L/r/prekit.sh $K > $R/prekit.txt 2>&1; grep -q "Traceback\|SELCH STOP" $R/prekit.txt && { echo "GO STOP prekit: a step ended with an error"; grep -A12 "Traceback\|SELCH STOP" $R/prekit.txt | tail -3 | cut -c1-250; exit 1; }; grep -q "^RETIRE.* other names 0 " $R/prekit.txt && grep -q "to look at 0$" $R/prekit.txt || { bash $L/tools/prekitok.sh $R || { echo "GO STOP a row outside the kit uses another name for a home of the kit"; grep -B1 '<-' $R/prekit.txt | cut -c1-250; exit 1; }; }   # main, 2026-12-25; prekit.ok holds the number and the text of the lines read and accepted
  grep -q "^$K new selves .* strong homes beside another definer 0 no name \[\]$" $R/prekit.txt || { echo "GO STOP selfdef: 6b would read a strong new self beside another definer"; grep '\*\*\|CENSUS\|no name' $R/prekit.txt | cut -c1-250; exit 1; }   # main, 2026-12-25
  (. $L/e_g.sh; export L; cd $S/wt_cb2_g; mkdir -p $L/extra/$K; python3 $T/thinmodel.py $K)   # 2026-12-25: thin rows outside the kit whose parent the kit changes (respell_batch --model)
  flock -u 5; exec 5>&-
  (. $L/e_g.sh; python3 $T/oraadd.py $K)
  CB2_ENV=$L/e.sh bash $T/bk.sh $K $R/b_all.txt $R/b_ren.txt $R/b_pairs.tsv $R/b.patch $([ -f $R/PKD.tsv ] && echo $R/PKD.tsv) > $L/bk_$K.out 2>&1
fi
[ "$3" = build ] || { flock -u 5; exec 5>&-; }
bash $T/rk3.sh $K; echo "GO done $K $(date +%T)"
