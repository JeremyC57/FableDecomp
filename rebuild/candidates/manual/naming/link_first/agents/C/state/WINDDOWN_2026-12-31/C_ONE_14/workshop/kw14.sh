# kw.sh: C_ONE_07 as a whole: leaf lines, guards, objects of HEAD and stage (t/h14, t/s14), chk, casts, left, exe, retail, aligncheck, tests
S=${SCRATCH:?}; cd $S/lanes/CB2/names14; . ./env1.sh; S=${SCRATCH:?}; cd $S/lanes/CB2/names14; export S NAMES1_JOBS=1 NAMES1_T=t_14; N=$S/lanes/CB2/names14; K=C_ONE_14; export FABLE_EXE="$S/dl/game/Fable The Lost Chapters/Fable.exe"; renice -n 19 $$ >/dev/null
sort -u t/all.lst > t/o14.rows
python3 -B leaf.py w/$K @t/o14.rows | tail -3 | cut -c1-200; python3 -B guard.py w/$K t/o14.rows | tail -3
rm -rf ${SCRATCH:?}/lanes/CB2/names14/t/s14; mkdir -p t/s14 t/h14/stage
if [ "$(cat t/h14/done 2>/dev/null)" != "$(git -C $W rev-parse HEAD)" ]; then for a in $(cat t/o14.rows); do p=$(cd $W; ls rebuild/src/compiled/${a:0:2}/${a:2:2}/*_$a.cpp); mkdir -p t/h14/stage/$(dirname $p); cp $W/$p t/h14/stage/$p; done; python3 -B sample.py t/o14.rows t/h14/stage t/h14 | tail -3; git -C $W rev-parse HEAD > t/h14/done; fi
python3 -B chk.py w/$K @t/o14.rows > t/o14.chk 2>&1; tail -1 t/o14.chk; awk '$2!=1&&$2!=2' t/o14.chk | cut -c1-250
python3 -B casts.py w/$K t/o14.rows > t/o14.casts 2>&1; tail -3 t/o14.casts | cut -c1-300
python3 -B sample.py t/o14.rows w/$K t/s14 | tail -3
python3 $S/swarm/tool/exe.py $K $N/t/s14/src $N/t/s14/obj $N/t/o14.rows $N/t/s14/NAMES.tsv > t/o14.exe 2>&1; tail -1 t/o14.exe | cut -c1-300; grep -v "^EQUAL\|^EXE" t/o14.exe | cut -c1-250 | head -20
bash $S/swarm/tool/retail.sh $K $N/t/s14/src $N/t/s14/obj $N/t/o14.rows $N/t/s14/NAMES.tsv > t/o14.ret 2>&1; grep -v "	EQUAL	" t/o14.ret | cut -c1-300 | head -20
python3 -B $S/swarm/tool/aligncheck.py t/s14/obj t/s14/src | tail -4 | cut -c1-300; python3 -B $S/swarm/tool/msvcguard.py $N/w/$K/rebuild | tail -1
mkdir -p w/$K/rebuild/tests; FABLE_HDR_OVERLAY=$N/w/$K/rebuild/include python3 -B testchk.py t/o14.rows t/s14/obj t/o14.test w/$K | tail -1; cut -f2 t/o14.test | cut -c1-40 | sort | uniq -c
echo KWEND $(date +%T)
