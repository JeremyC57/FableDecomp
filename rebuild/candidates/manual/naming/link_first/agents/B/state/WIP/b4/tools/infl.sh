# infl.sh ADDR... : each address against both of A's lists (exact match anywhere at a line start or as a word); prints one line per address
cd /opt/fable_lane/p9_b4; git --no-optional-locks -C ../wt_b4 show refs/remotes/origin/FullDecomp:rebuild/candidates/manual/naming/link_first/A_INFLIGHT_NOW.tsv > x/a_now.tsv
for a in "$@"; do echo "$a txt=$(grep -ciw $a ../p7_inflight/A_INFLIGHT.txt) now=$(grep -iw $a x/a_now.tsv | cut -f2 | tr '\n' ' ')"; done
