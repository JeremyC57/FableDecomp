# fin.sh: C_NTEXT_2 after the build: README, closing checks, tests outside the kit
S=SCRATCH; L=$S/lanes/CD2; source $L/ht.sh>/dev/null; export L S FABLE_EXE; cd $L; K=C_NTEXT_2
python3 nt2/rdm.py
bash tools/finkit.sh $K $L/readme_ntext2_v.md 2>&1 | tail -70
echo "== after"; bash tools/after.sh $K nt2 2>&1
echo "== homechk"; bash tools/homechk.sh $K nt2 $S/codex_review/kits/$K $L/nt2/ct2/n 2>&1 | tail -45 | cut -c1-300
echo "== curesck"; python3 $L/tools/curesck.py $S/codex_review/kits/$K
echo "== testinc"; python3 $L/tools/testinc.py $L/tree $S/codex_review/kits/$K
cp $S/codex_review/kits/$K/README.md b/$K/README.md; echo FINDONE
