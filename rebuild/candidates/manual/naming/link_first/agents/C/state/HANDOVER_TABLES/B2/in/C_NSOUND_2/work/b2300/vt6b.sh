# vt6b.sh: tools/vt6.sh for this kit, with the binding of its new class table name (vw = links to the frozen tree and a reloc_bindings.tsv of its own, made again from the tree each time)
S=SCRATCH; L=$S/lanes/CD2; V=$L/n2/vw/rebuild/oracles/reloc_bindings.tsv; [ -L $V ] && { echo "STOP vw links into the tree"; exit 1; }
for f in $L/tree/rebuild/oracles/*; do b=$(basename $f); [ $b = reloc_bindings.tsv ] || [ -e $L/n2/vw/rebuild/oracles/$b ] || ln -s $f $L/n2/vw/rebuild/oracles/$b; done; cp $L/tree/rebuild/oracles/reloc_bindings.tsv $V; printf '??_7CASyncDecoderWorker@@6B@\t012b8034\t00c485e0\n' >> $V
# 00c4bb00 and 00c4be80: the new name of the table 012b8364 and the names that C_NTEXT_10, which lands first, gives its four slots (libpk/PKCStaticQueue.h of that kit)
printf '??_7?$PKCStaticQueue@K@@6B@\t012b8364\t00c4be80\n' >> $V; O=$L/n2/vw/rebuild/oracles/self_symbols.tsv; rm -f $O; python3 - $L/tree/rebuild/oracles/self_symbols.tsv $O $V <<'P'
import sys
N={'00c4beb0':'?Pop@?$PKCStaticQueue@K@@UAEKXZ','00c4bb20':'?Push@?$PKCStaticQueue@K@@UAEJPBK@Z','00c4bc00':'?GetCount@?$PKCStaticQueue@K@@UAEKXZ','00c4bc10':'?IsFull@?$PKCStaticQueue@K@@UAEJXZ'}
o=open(sys.argv[2],'w')
for l in open(sys.argv[1],errors='replace'):
    q=l.rstrip('\n').split('\t')
    if q[0] in N: q[1]=N[q[0]]
    o.write('\t'.join(q)+'\n')
open(sys.argv[3],'a').write(''.join(f'{s}\t{a}\tC_NTEXT_10\n' for a,s in N.items()))
P
# the two landed rows whose // Leaf: line is read (slots 0 and 1), with C_NTEXT_10's names, in a folder of links
T=$L/tree/rebuild/src; R=$L/n2/vw/rebuild/src; [ -L $R ] && rm $R; mkdir -p $R/compiled/00/c4; for d in $T $T/compiled $T/compiled/00 $T/compiled/00/c4; do q=$R${d#$T}; for f in $d/*; do b=$(basename $f); case $f in $T/compiled|$T/compiled/00|$T/compiled/00/c4|*_00c4beb0.cpp|*_00c4bb20.cpp) ;; *) [ -e $q/$b ] || ln -s $f $q/$b;; esac; done; done
sed 's#^// Leaf: .*#// Leaf: ?Pop@?$PKCStaticQueue@K@@UAEKXZ#' $T/compiled/00/c4/*_00c4beb0.cpp > $R/compiled/00/c4/PKCStaticQueue_Pop_00c4beb0.cpp; sed 's#^// Leaf: .*#// Leaf: ?Push@?$PKCStaticQueue@K@@UAEJPBK@Z#' $T/compiled/00/c4/*_00c4bb20.cpp > $R/compiled/00/c4/PKCStaticQueue_Push_00c4bb20.cpp
sed "s#^S=.*#S=$S; L=$L; source \$L/ht.sh >/dev/null; S=$S; L=$L; W=$L/n2/vw; export S L W FABLE_EXE; K=\$1; A=\$L/\$2; X=\$A/out/vt6; rm -rf \$X; mkdir -p \$X; cd \$L/tree#" $L/tools/vt6.sh > $L/n2/out/vt6k.sh; bash $L/n2/out/vt6k.sh C_NSOUND_2 n2
