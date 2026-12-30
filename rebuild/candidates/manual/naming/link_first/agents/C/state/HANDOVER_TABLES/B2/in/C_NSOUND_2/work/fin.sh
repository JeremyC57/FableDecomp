# fin.sh: C_NSOUND_2 after the build: README, closing checks, tests outside the kit
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh>/dev/null; export L S FABLE_EXE; cd $L; K=C_NSOUND_2
python3 n2/rdm.py
for d in $S/codex_review/kits/$K b/$K; do mkdir -p $d/logs; cp n2/pdbraw.tsv $d/logs/pdbraw.tsv; done
bash tools/finkit.sh $K $L/readme_nsound2_v.md 2>&1 | tail -70
echo "== after"; bash tools/after.sh $K n2 2>&1
echo "== homechk"; bash tools/homechk.sh $K n2 $S/codex_review/kits/$K $L/n2/ct2/n 2>&1 | tail -45 | cut -c1-300
echo "== curesck"; python3 $L/tools/curesck.py $S/codex_review/kits/$K
echo "== testinc"; python3 $L/tools/testinc.py $L/tree $S/codex_review/kits/$K
cp $S/codex_review/kits/$K/README.md b/$K/README.md; echo FINDONE
