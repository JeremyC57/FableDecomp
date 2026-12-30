# EXPECTED_ADD.tsv: first column against the tracker's status of each address at the tree's head
S=SCRATCH; F=${1:-$S/wt_cb3_t}/rebuild/candidates/manual/naming/status/NAMES.tsv; head -1 $F | cut -c1-200
while IFS=$'\t' read a o n; do l=$(grep -iE "^(0x)?$a	" $F | head -1); case "$l" in *"	$o	"*|*"	$o") echo "ok $a $o -> $n";; *) echo "LOOK $a $o | $l" | cut -c1-250;; esac; done < $S/lanes/CB3/in/C_NCURE_6/EXPECTED_ADD.tsv
