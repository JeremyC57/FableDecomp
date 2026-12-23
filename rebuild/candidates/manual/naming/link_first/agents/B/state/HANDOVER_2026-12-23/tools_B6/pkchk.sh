# pkchk.sh kNN.. : B7's pkcheck.py (PK_DEBT lines against the builder's conditions) on my folder layout (pkd.tsv, thin/, l/n)
D=SCRATCH for k in "$@"; do K=LANEROOT/p9_b6/$k; mkdir -p $D; T=$(mktemp -d $D/$k.XXXX)
ln -s $K/pkd.tsv $T/PK_DEBT.tsv; ln -s $K/thin $T/p; [ -d $K/l/n ] && ln -s $K/l/n $T/no; ln -s $K/HAND.tsv $T/HAND.tsv; echo "== $k ($(grep -c . $K/pkd.tsv) lines in pkd.tsv)"; python3 -I LANEROOT/p9_b7/tools2/pkcheck.py $T; done
