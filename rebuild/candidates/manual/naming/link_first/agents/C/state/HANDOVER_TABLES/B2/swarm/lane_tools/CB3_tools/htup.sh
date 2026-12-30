# htup.sh: bring the frozen tree $L/ht to origin/FullDecomp-C (no checkout; read with git archive)
[ "$(readlink -f SCRATCH/lanes/CB3/ht)" = "$(readlink -f SCRATCH/wt_cb3_t)" ] || { echo 'STOP: ht does not lead into wt_cb3_t'; exit 1; }   # OWN TREE ONLY (2026-12-27): this script writes through ht
source SCRATCH/lanes/CB3/cb.sh; cd $W; B=$(cat $L/ht/BASE); H=$(git rev-parse origin/FullDecomp-C); git diff --name-status --no-renames $B $H -- rebuild tools ':!rebuild/candidates' ':!rebuild/tests' > $L/ht.diff
grep '^D' $L/ht.diff | cut -f2 | while read f; do rm -f "$L/ht/$f"; done; grep -v '^D' $L/ht.diff | cut -f2 > $L/ht.add; [ -s $L/ht.add ] && xargs -a $L/ht.add git archive $H -- | tar xf - -C $L/ht; echo $H > $L/ht/BASE; echo "ht at ${H:0:10}, $(wc -l < $L/ht.diff) files"
