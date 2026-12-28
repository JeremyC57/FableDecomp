#!/bin/bash
# try_all.sh [-w]: every row that needs no hand any more, kit after kit, one compile at a time (niced; start it in the background). With -w also the kits of W cures only. Result: tc/ALL.txt, tc/FAULTS.tsv
cd "$(dirname "$(readlink -f "$0")")" || exit 1
mkdir -p tc; rm -f tc/*.ready; : > tc/ALL.txt
for k in $(awk -F'\t' -v w="$1" 'NR>1 && $4!="open kit" && $4!="header switches" && ($5!="-" || w=="-w"){print $3}' ORDER.tsv); do
  python3 trycheck.py $k --ready > tc/$k.ready 2>&1; { cat tc/$k.ready; echo; } >> tc/ALL.txt
done
python3 faults.py
