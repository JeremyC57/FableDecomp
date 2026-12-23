#!/bin/bash
# overlap.sh [OLDCOMMIT] : rows, tests, headers of my waiting kits that changed on FullDecomp since OLDCOMMIT (default: hw.commit); homes among their targets that were renamed there
B=LANEROOT/p9_b7; cd $B; H=${1:-$(cat hw.commit)}; git -C wt2 fetch -q origin FullDecomp; git -C wt2 log --oneline -1 origin/FullDecomp
git -C wt2 diff --name-only $H origin/FullDecomp -- rebuild/src rebuild/include rebuild/tests > tmpk/nl; git -C wt2 diff $H origin/FullDecomp -- rebuild/oracles/self_symbols.tsv | grep "^+[0-9a-f]" | cut -c2-9 | sort -u > tmpk/chg_homes
for k in kc4 k7ab khn k9m kfl kx kip k35s kms kre kc2 kst ksm kcc; do for a in $(cat $k/A.txt); do grep "_$a\.cpp\|_${a}_test" tmpk/nl | sed "s/^/$k /"; done; [ -s $k/headers.patch ] && for h in $(grep "^+++" $k/headers.patch | grep -o "rebuild/include[^	 ]*"); do grep "^$h$" tmpk/nl | sed "s/^/$k HEADER /"; done
 cut -f4 $k/HAND.tsv | sort -u | comm -12 - tmpk/chg_homes | sed "s/^/$k target renamed upstream: /"; done
