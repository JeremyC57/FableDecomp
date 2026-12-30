# htup.sh: bring the frozen tree $L/ht to origin/FullDecomp-C (no checkout; read with git archive)
source SCRATCH/lanes/CD2/tools/own.sh
own SCRATCH/lanes/CD2/ht
source SCRATCH/lanes/CD2/cb.sh; cd $W; B=$(cat $L/ht/BASE); H=$(git rev-parse ${BASEREF:-origin/FullDecomp-C}); git diff --name-status --no-renames $B $H -- rebuild tools ':!rebuild/candidates' ':!rebuild/tests' > $L/ht.diff
grep '^D' $L/ht.diff | cut -f2 | while read f; do rm -f "$L/ht/$f"; done; grep -v '^D' $L/ht.diff | cut -f2 > $L/ht.add; [ -s $L/ht.add ] && xargs -a $L/ht.add git archive $H -- | tar xf - -C $L/ht; echo $H > $L/ht/BASE; echo "ht at ${H:0:10}, $(wc -l < $L/ht.diff) files"
