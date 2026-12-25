# tabtool.sh FOLDER TABLES.tsv: corrects the class tables of a list by program. FOLDER is your own work folder (made at the first run); TABLES.tsv has a line
# "address<tab>name<tab>slots<tab>row,row,..." for each table (columns 6, 7, 8 and 10 of research/sweep/GROUPS2.tsv), with ALL rows that hold the table.
# Result in FOLDER/out: src/<row>.cpp, hdr/engine/*.h, REPORT.txt (one line for each row: right / right after a rename / the reason why not), RENAMES.tsv, INCLUDERS.txt.
[ -z "${TRIALLOCK:-}" ] && { export TRIALLOCK=1; exec flock /tmp/claude-0/s/912842151751/scratchpad/lanes/trial.lock nice -n 19 bash "$0" "$@"; }   # one trial at a time on this machine (main, 2026-12-25)
set -u; ME=/tmp/claude-0/s/912842151751/scratchpad/lanes/CB3; exec 9>$ME/r2s.lock; flock 9      # one run at a time on this machine
export R2S=$(realpath -m $1); TF=$(realpath $2); SR=$ME/r2s
if [ ! -e $R2S/env.sh ]; then
  mkdir -p $R2S/research/RS2/work/ov/engine $R2S/lanes/LK2/lp4/obj $R2S/out; for x in dl pdb wine wt_gen thirdparty sdk; do cp -d $SR/$x $R2S/; done
  ln -sfn $SR/tools $R2S/tools; mkdir -p $R2S/hand/engine $R2S/handsrc;  cp $SR/research/RS2/work/pdbvt.pkl $R2S/research/RS2/work/
fi
cp $SR/env.sh $SR/ver.sh $SR/strong.sh $R2S/; source $R2S/env.sh; R=$S/research/RS2/work; T0=$(date +%s); stop(){ echo "TABTOOL STOP: $1"; exit 1; }; t(){ echo "== $1 $(( $(date +%s)-T0 )) s"; }
if [ "$(cat $R/BASE 2>/dev/null)" != "$(cat $S/wt_gen/BASE)" ]; then            # a new head: lists of rows, names, includes and the check tree
  python3 mk1.py && nice -n 19 python3 hidx.py | tail -1 && nice -n 19 python3 incl.py | tail -1 || { echo "TABTOOL STOP: lists"; exit 1; }
  rm -rf $S/vt; cp -al $(realpath $S/wt_gen) $S/vt; cp $S/wt_gen/BASE $R/BASE; t "new head"
else                                                                             # put back what the last run changed in the check tree (its copies have one link)
  (cd $S/vt; find rebuild/include/engine rebuild/src/compiled -type f -links 1 | while read f; do rm -f "$f"; [ -e $S/wt_gen/$f ] && ln $(realpath $S/wt_gen)/$f $f; done)
fi
rm -rf $R2S/obj $R/ov/engine $R/fix2 $R/fix3 $R/fix4 $R/fix5; mkdir -p $R/ov/engine $R/fix2 $R/fix3 $R/fix4 $R/fix5
cp $S/hand/engine/*.h $R/ov/engine/ 2>/dev/null      # headers written by hand for this run (FOLDER/hand/engine; hand/defs.tsv: class, switch); FOLDER/handsrc: sources written by hand
nice -n 19 python3 mkdb.py $TF || { echo "TABTOOL STOP: mkdb"; exit 1; }; nice -n 19 python3 truth.py > $R/truth.txt || stop truth; tail -1 $R/truth.txt
nice -n 19 python3 recipes.py > $R/recipes1.txt || stop recipes; : > $R/opt.done
for i in 1 2 3; do N="$( (cat $R/needopt.txt; [ $i = 1 ] && cat $S/bases.txt 2>/dev/null) | tr ' ' '\n' | awk 'NF&&!s[$0]++' | grep -vxFf $R/opt.done | tr '\n' ' ')"; [ -z "${N// }" ] && break
  echo "bases: $N"; nice -n 19 python3 vtopt.py $N || stop vtopt; echo $N | tr ' ' '\n' >> $R/opt.done; nice -n 19 python3 recipes.py > $R/recipes1.txt || stop recipes; done; cut -c1-250 $R/recipes1.txt; t bases
nice -n 19 python3 batch2.py 0 100000 || stop "step 1"; t "step 1, whole list in the row's class"
nice -n 19 python3 leafhdr.py || stop "step 2"; t "step 2, shared header"
nice -n 19 python3 thin.py || stop "step 3"; t "step 3, thin rows"
nice -n 19 python3 pair.py || stop "step 4"; t "step 4, constructor and destructor in one file"
bash $S/ver.sh; t "check with cl"
bash $S/strong.sh || stop "step 6b"; t "strong definitions"
nice -n 19 python3 incsame.py > $S/out/INCLUDERS.txt || stop includers; cat $S/out/INCLUDERS.txt; t "includers with the switches off"
python3 report.py $TF > $S/out/REPORT.txt || stop report; grep "^TABLES\|^ROWS\|^RENAME" $S/out/REPORT.txt; echo TABTOOLDONE
