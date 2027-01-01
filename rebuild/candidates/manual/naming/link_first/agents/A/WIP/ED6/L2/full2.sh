# full2.sh : chain4 (census, trial 6b, build), after.sh with the six measured moves, copy tables
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; K=$S/keep/ED6; L=$S/lanes/ED2; export GATE_JOBS=2
bash $K/L2/chain4.sh; grep -q "^build: 43 rows proven.* 0 lines left" $L/build_C_ONE_LEFT2.log || { echo "BUILD NOT CLEAN"; exit 1; }
nice -n 10 bash $K/L2/after.sh 00440c40:split_fixable:agree_pdb 004498c0:split_fixable:agree_pdb 004507a1:split_unknown:agree_std 00453554:split_fixable:agree_descriptive 0049c770:split_fixable:agree_pdb 0138cba8:split_unknown:agree_unverified > $L/after_LEFT2.log 2>&1; cut -c1-300 $L/after_LEFT2.log | tail -18
cd $L/n1; export S; python3 -B copyhome.py w/LEFT2 w/LEFT2/g2 w/LEFT2/tab w/LEFT2/tests.tsv 2>&1 | tail -1 | cut -c1-300; python3 $K/copyfull.py LEFT2 $S/lanes/LK2/lp5/obj $L/n1/w/LEFT2/tab/COPY_FULL.tsv 2>&1 | tail -1 | cut -c1-250
python3 $K/L2/diffobj.py w/LEFT2/on/obj w/LEFT2/oh/obj w/LEFT2/rows > w/LEFT2/changed_copies.txt; echo FULL2 END
