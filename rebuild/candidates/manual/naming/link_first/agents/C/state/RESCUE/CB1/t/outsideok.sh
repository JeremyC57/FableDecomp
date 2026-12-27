#!/bin/bash
# outsideok.sh KITDIR S56DIR STEP56LOG: for ready.sh: prints 0 when no differing outside copy is listed, or (only with SHIP_UNUSED_OK=1 set by hand) when main's research/outside_ok.py
# allows exactly the listed ones by the kit's DIFFCOPY_OK.txt; else the number of listed copies
K=$1; X=$2; G=$3; n=$(grep -c . $X/OUTSIDE_COPIES.txt)
[ "$n" = 0 ] && { echo 0; exit; }
if [ "$SHIP_UNUSED_OK" = 1 ] && [ ! -e $K/DIFFCOPY_REF.tsv ]; then
  l=$(grep '^new-self check' $G | tail -n 1); d=$(sed -n 's/.*, \([0-9]*\) define the self: .*/\1/p' <<< "$l"); i=$(sed -n 's/.*define the self: \([0-9]*\) identical.*/\1/p' <<< "$l"); t3=$(sed -n 's/.* \([0-9]*\) T3 pick-any debt.*/\1/p' <<< "$l")
  T=$(mktemp -d $S/cb1tmp/ook.XXXX); mkdir $T/logs; cp $X/OUTSIDE_COPIES.txt $T/logs/; cp $K/DIFFCOPY_OK.txt $T/ 2>/dev/null
  if [ -n "$i" ] && [ -n "$d" ] && [ "$t3" = 0 ] && SHIP_UNUSED_OK=1 python3 $S/research/outside_ok.py $T $i $d >&2; then n=0; echo "   allowed by DIFFCOPY_OK.txt (SHIP_UNUSED_OK=1, set by hand): $(cut -c1-120 $X/OUTSIDE_COPIES.txt)" >&2; fi
  rm -r "${T:?}"
fi
echo $n
