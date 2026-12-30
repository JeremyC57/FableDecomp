#!/bin/bash
# drypass.sh KIT INPUT README BASESHA: every list check that needs no build, ALL of them, none stops the others (C, 30 Dec 03:21; owner's review). Prints one line per check, then the details. Last line DRYPASS KIT findings N
S=SCRATCH; K=$1; I=$(cd "$2" && pwd) || exit 1; R=$3; B=$4; T=$S/wt_census; O=$S/swarm/dry/$K; mkdir -p $O; rm -f $O/*
r(){ n=$1; shift; ( "$@" > $O/$n 2>&1; echo "rc $?" >> $O/$n ) & }
r hdrold bash $S/swarm/hdrold.sh $K; r newcommits bash $S/swarm/newcommits.sh $B $I; r stubs bash $S/swarm/stubcheck.sh $K; r claims python3 $S/swarm/claimkit.py $K; wait
r inlpre python3 $S/swarm/tool/inlpre.py $K $I $R; r msvcpre python3 $S/swarm/tool/msvcpre.py $K $I; r namepairs python3 $S/swarm/namepairs.py $I $T; r outpairs python3 $S/swarm/outpairs.py $I; wait
r twicebody python3 $S/swarm/twicebody.py $I $T; r volat python3 $S/swarm/volat.py $I $T
r words grep -rnE '__asm|\bnaked\b|\b_emit\b' $I/src $I/tests $I/hdr
r standin grep -nE 'catalog_standin$' $I/EXPECTED_ADD.tsv
r addheader awk 'NR==1 && $1!~/^[0-9a-f]{8}$/' $I/EXPECTED_ADD.tsv
r queue grep -c 'Queue subject' $R; wait
r notest bash -c "for r in \$(cat $I/rows.txt); do ls $I/tests/\$r* >/dev/null 2>&1 || grep -qi \$r $I/MODEL.tsv $I/MODEL_TESTS.tsv 2>/dev/null || echo no test \$r; done"
r localm bash $S/swarm/localm.sh $K $I
r unwindself python3 $S/swarm/uwinput.py $I; r pairless python3 $S/swarm/pairless.py $I; r testhash python3 $S/swarm/testhash.py $I; r inctests bash $S/swarm/inctests.sh $I
r empty find $I -type f -empty; wait
n=0; for f in hdrold newcommits stubs claims inlpre msvcpre namepairs outpairs twicebody volat words standin addheader queue notest empty localm inctests unwindself pairless testhash; do l=$(grep -v '^rc ' $O/$f | tail -1 | cut -c1-150); printf '%-11s %s\n' $f "$l"; done
echo "read each line: hdrold, newcommits, stubs, claims, inlpre, msvcpre, volat 0; words, standin, addheader, notest, empty blank; queue 1; localm OK (no STOP); details in swarm/dry/$K. By hand in the lane, same round: pk5 on trial objects (0 NEQ-CHANGED), two-names, prekit, slot 0 / class tables with the kit's own lines (st6t.sh), home change, pre-check on the input (simrun.sh), landed tests of all rows that run along (jt.py), access letters, wrongclass, 6b on real files"
