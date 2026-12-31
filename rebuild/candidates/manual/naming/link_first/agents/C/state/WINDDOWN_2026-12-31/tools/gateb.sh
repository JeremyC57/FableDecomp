#!/bin/bash
# gateb.sh KIT TREE: the ONE run of a kit before its hand-over (owner, 30 Dec: one full check, at landing). No build before it: dry pass -> main's yes to the texts (GATE_OK) -> this script:
#   yes for this stage sha, base of every replaced file, README with "## Landing", census -> pre-check -> land_check.sh with LAND_BUILDER=1 (steps 0 to 6b, 8, 10; its objects are THE build) ->
#   on those objects, in $L/run_KIT: tests, used copies, names_here, exekit (Fable.exe), access letters, HEAD's objects anew, 7c / 7d / selection report (proofs.sh), class tables, call targets against HEAD -> passed.sh.
# Stops at the first missing yes and before the run when something is not as told; after the run every check reports, also when one before it fails. Last lines: GATEB KIT OK | NOT OK <what>, then GATEEND.
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB1; K=${1:?}; T=${2:?}; X=$S/swarm/kitwork/$K; KD=$S/codex_review/kits/$K; N1=$S/swarm/names1; export S KITS=$S/codex_review/kits
python3 $S/swarm/tool/ppclean.py fix | head -1   # records of link folders out of the shared cache
stop() { echo "GATEB $K NOT RUN: $1"; echo "GATEEND $(date +%T)"; exit 1; }
bad=""; c() { printf '%-34s %s\n' "$1" "$2"; [ "$2" = "$3" ] || { bad="$bad | $1"; echo "   ^^^ expected $3"; }; }
[ -s $KD/FILES.tsv ] && [ -s $L/k/$K.README.md ] || stop "no kit or no README"
V=$(bash $L/t/stagesha.sh $K | tail -1 | grep -oE '[0-9a-f]{40}'); [ -n "$V" ] && grep -q "$V" $X/GATE_OK 2>/dev/null || stop "stage $V has no yes in $X/GATE_OK"
[ "$(grep -c '^## Landing' $L/k/$K.README.md)" = 1 ] && grep -q 'Queue subject' $L/k/$K.README.md || stop "README without ## Landing / Queue subject"
grep -q '^\*\*Gate\.\*\*' $L/k/$K.README.md && stop "README holds the Gate line of an earlier run: take it out"
base() { cd $S/wt_coord; local H=$(git rev-parse origin/FullDecomp-C) m=0 p a b c k h; while IFS=$'\t' read -r p a b c k h; do [ "$k" = replace ] || continue; [ "$(git show $H:$p 2>/dev/null | sha1sum | cut -c1-40)" = "$h" ] || { echo "BASE MOVED $p"; m=1; }; done < $KD/FILES.tsv; return $m; }
base || stop "base moved"
python3 -I $S/swarm/tool/unwindself.py $KD || stop "unwind rows without the new name of their parent (SELF_SYMBOLS.tsv)"
python3 -I $S/swarm/tool/testhash.py $KD/stage/rebuild || stop "a test holds the number of an unnamed namespace (it links in one build folder only)"   # main, 30 Dec
exec 8>$L/pm/b3.lock; flock 8; cd $T || stop "no tree $T"; [ -z "$(git status --porcelain | grep -v '^??')" ] || stop "$T is not clean"
exec 7>$S/swarm/gate.lock; flock -s 7; base || stop "base moved while waiting"; touch $X/gate.started
source $L.env >/dev/null 2>&1; export KITS=$S/codex_review/kits TREE=$T W=$T FABLE_ROOT=$T FABLE_REPO=$T; cd $T; D=$T/rebuild/candidates/manual/naming/link_first/agents/C/kits/$K
git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out; git checkout -q --detach origin/FullDecomp-C; HB=$(git rev-parse HEAD); echo "gateb $K stage $V head ${HB:0:10} $(date +%T)"
python3 $L/t/censusfull.py $L/pm/census_missing.txt || stop "census not complete"
cp $L/k/$K.README.md $KD/README.md; PYTHONPATH=$L/t python3 $L/t/fresh.py $K | tail -3
python3 $L/t/mirror.py $KD $D; bash $L/t/gate.sh pre $K; cp $L/$K.precheck.log $KD/logs/precheck.log; grep -q "KIT_${K}_PRECHECK_PASS" $L/$K.precheck.log || { grep CHAIN_STOP $L/$K.precheck.log | head -5 | cut -c1-300; stop "pre-check"; }
git checkout -q -- .; git clean -fdq rebuild/src rebuild/tests rebuild/include; rm -f ghidra_out/labels_kits_${K}_*.tsv; echo $HB > $KD/logs/GATED_AT.txt; [ -z "$(git status --porcelain | grep -v agents/C/kits)" ] || stop "tree not clean after the pre-check"
echo "pre-check passed, run starts $(date +%T)"; python3 $L/t/mirror.py $KD $D; bash $L/t/gate.sh builder $K; sed "s#$S#\$S#g" $L/$K.land_check.log > $KD/logs/land_check.log; echo "run ended $(date +%T)"
R=$L/run_$K; if ! tail -1 $L/$K.land_check.log | grep -qE "^KIT_${K}_BUILDER_PASS [0-9a-f]{40}$" || [ ! $L/$K.land_check.log -nt $X/gate.started ]; then grep "CHAIN_STOP" $L/$K.land_check.log | cut -c1-400; echo "GATEB $K NOT OK the run stopped (objects so far in $R)"; echo "GATEEND $(date +%T)"; exit 1; fi
# the kit is still applied in $T: used copies need that
nice -n 10 python3 $L/t/usedcopies.py --all $R/lv $KD/rows.txt > $L/$K.usedcopies.log 2>&1; cp $L/$K.usedcopies.log $KD/logs/usedcopies.log
OK=$L/k/$K/USED_OK.txt; [ -s $OK ] || OK=/dev/null
c "used copies that differ" "$(awk -F'\t' '$5 ~ /^USED/' $L/$K.usedcopies.log | grep -v -F -f <(grep . $OK || echo NONE) | wc -l)" 0; c "NOOBJ in used copies" "$(grep -c NOOBJ $L/$K.usedcopies.log)" 0; echo "unused copies that differ: $(awk -F'\t' '$5=="unused" && $6 ~ /DIFF/' $L/$K.usedcopies.log | wc -l)"
# the tests ran in step 4 with the gate's own regrade: one line per row out of its log
python3 -I - $K $KD/rows.txt $R > $L/$K.kt.log <<'P'
import sys,re,glob
k,rows,R=sys.argv[1:]; g={}
for f in glob.glob(R+'/vland_*.log'):
    for l in open(f,errors='replace'):
        m=re.match(r'([0-9a-f]{8}) +(\S+) +(\S+)',l)
        if m: g[m[1]]=(m[2],m[3])
r=open(rows).read().split(); b=0; print("# from the regrade of step 4 of the builder's run (land_check.sh, LAND_BUILDER=1)")
for a in r:
    x=g.get(a,('-','NO LINE')); ok=x[0] in('MATCH','RELOCATION_MATCH') and x[1]=='PASS'; b+=not ok; print(a,'PASS' if ok else 'NOT PASS %s %s'%x)
print('KIT_TESTS',k,len(r),'rows, %d not PASS'%b)
P
cp $L/$K.kt.log $KD/logs/kit_tests.log; c "tests not PASS" "$(sed -n 's/.*rows, \([0-9]*\) not PASS.*/\1/p' $L/$K.kt.log)" 0
cp $R/CALLTARGETS.txt $KD/logs/calltargets.log; cp $R/STRONGDEF.txt $KD/logs/step5_6b.log; c "CLASH in STRONGDEF" "$(grep -c '^CLASH' $R/STRONGDEF.txt)" 0
O=$(grep -c . $R/OUTSIDE_COPIES.txt 2>/dev/null); echo "outside copies listed by 6b: ${O:-0}"
python3 -I $S/swarm/tool/nameshere_built.py $K $R/lv && python3 $S/swarm/tool/nameshere.py $K $S/tmp1/nh_$K.tsv | grep -v "^ok" | cut -c1-200   # names with the number of an unnamed namespace, as this folder spells them (main, 30 Dec)
bash $S/research/exekit.sh $K $R/lv > $X/exekitb.out 2>&1; c "exekit exit" "$?" 0; c "Fable.exe: rc of both readers" "$(tail -1 $S/research/rd_$K/exe.out | cut -c1-5)" "rc 0 "; tail -3 $S/research/rd_$K/exe.out | cut -c1-200
F=$L/flat_$K; rm -rf "${L:?}/flat_${K:?}"; mkdir -p $F/n $F/h; for a in $(cat $KD/rows.txt); do ln -s $R/lv/${a:0:2}/${a:2:2}/$a/$a.obj $F/n/$a.obj; done
W=$S/wt_coord python3 $S/research/access_def.py $KD/rows.txt $F/n > $F/access.txt 2>&1; c "access letters exit" "$?" 0; head -4 $F/access.txt | cut -c1-200
python3 $L/t/ownhead.py $K $F/h | tail -1          # HEAD's objects (the run removes its own); rows without a staged text: HEAD's text with HEAD's headers as well
for a in $(cat $KD/rows.txt); do [ -f $F/h/$a.obj ] || echo $a; done > $F/nohead; NW=$(python3 $L/t/newrows.py $KD | grep -oE '[0-9a-f]{8}' | sort -u | tr '\n' ' ')
cd $T; git reset -q; git checkout -q -- .; git clean -fdq rebuild ghidra_out      # from here HEAD's tables
if [ -s $F/nohead ]; then (cd $N1; source env1.sh; export W=$T/ NAMES1_JOBS=1 NAMES1_T=tlm; mkdir -p $F/t; for a in $(cat $F/nohead); do p=$(cd $T; ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp 2>/dev/null) && mkdir -p $F/t/$(dirname $p) && cp $T/$p $F/t/$p; done; python3 -B sample.py $F/nohead $F/t $F/o | head -5); for a in $(cat $F/nohead); do [ -f $F/o/obj/$a.obj ] && cp $F/o/obj/$a.obj $F/h/; done; fi
c "rows without a HEAD object" "$(for a in $(cat $KD/rows.txt); do [ -f $F/h/$a.obj ] || echo $a; done | sort -u | tr '\n' ' ')" "$NW"
bash $N1/proofs.sh $K $F/h $F/n $T $F/pr > $F/proofs.txt 2>&1; P=$(grep "^PROOFS $K 7c" $F/proofs.txt); echo "$P"; c "7c 7d FAIL" "$(sed -n 's/.*FAIL \([0-9]*\).*/\1/p' <<< "$P")" 0; c "selection report rc" "$(sed -n 's/^home_change rc //p' $F/proofs.txt)" 0; grep "^SELECTION_CHANGE summary\|^FAIL\|^SELREADME" $F/proofs.txt | cut -c1-240; c "selections not in the README" "$(sed -n 's/^selreadme: not named //p' $F/proofs.txt)" 0
c "tables without VT_GONE line" "$(python3 $L/t/vtleft.py $KD/VT_GONE.tsv $KD/rows.txt "$F/h/{a}.obj" "$F/n/{a}.obj" | tee $F/vtleft.txt | tail -1)" "vtleft 0"
c "LEFT.tsv lines" "$(bash $L/t/leftck.sh $K | grep -c .)" 0; c "scratch paths outside logs" "$(grep -rl --exclude-dir=logs '/tmp/claude' $KD | wc -l)" 0
mkdir -p $F/ct; tr -s ' \n' '\n' < $KD/rows.txt | grep . > $F/ct/rows; for a in $(cat $F/ct/rows); do ln -s $F/n/$a.obj $F/ct/$a.new.obj; ln -s $F/h/$a.obj $F/ct/$a.head.obj; done; awk -F'\t' '$1~/^[0-9a-f]{8}$/&&$2{print $1"\t"$2}' $KD/SELF_SYMBOLS.tsv > $F/ct/names
(cd $S/wt_coord; python3 tools/decomp_pipeline/naming_status.py --out $F/ct/trk >/dev/null 2>&1; cut -f1,2 $F/ct/trk/NAMES.tsv | grep -aP "^[0-9a-f]{8}\t\S" > $F/ct/tracker.tsv) > $F/ct/trk.out 2>&1; c "names of the tracker read" "$([ "$(wc -l < $F/ct/tracker.tsv)" -gt 60000 ] && echo yes || echo no)" yes   # names of today, not a list of 27 Dec (main, 30 Dec)
(cd $S/wt_coord; W=$S/wt_coord PYTHONDONTWRITEBYTECODE=1 python3 $S/lanes/CB2/tools/calltgt.py $K $F/ct $F/ct $F/ct/names,$F/ct/tracker.tsv,$S/research/gs/leafhomes.tsv $F/ct/rows) > $F/ct/out 2>&1; A=$L/k/$K/CALLTGT_OK.txt; [ -s $A ] || A=/dev/null
c "new call targets, not accepted" "$(grep "^CALLTGT NEW" $F/ct/out | grep -vxFf $A | grep -c .)" 0; tail -1 $F/ct/out | cut -c1-240
python3 $L/t/fillrun.py $K | tee $F/fillrun.txt; c "open places in the README" "$(sed -n 's/^FILLRUN .* open \([0-9]*\) .*/\1/p' $F/fillrun.txt)" 0   # the README's @@..@@ places from this run's own logs; one that stays open is a stop (main, 30 Dec)
c "stage unchanged" "$(bash $L/t/stagesha.sh $K | tail -1 | grep -oE '[0-9a-f]{40}')" "$V"
if [ -z "$bad" ]; then bash $L/t/passed.sh $K $T 2>&1 | tee $F/passed.txt | cut -c1-300; grep -q "STOP\|Error" $F/passed.txt && bad=" | passed.sh"; grep -q "^\*\*Gate\.\*\*" $KD/README.md || bad="$bad | no Gate line"; fi
[ -z "$bad" ] && echo "GATEB $K OK $(tail -1 $L/$K.land_check.log)" || echo "GATEB $K NOT OK$bad"; echo "GATEEND $(date +%T)"
