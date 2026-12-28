#!/bin/bash
# try_all.sh went on: the three kits of the late drafts first, then what has no result yet
cd "$(dirname "$(readlink -f "$0")")"
for k in C_WCURE_9 C_WCURE_16 C_NCURE_20 C_WHDR_ENG $(awk -F'\t' 'NR>1 && $4!="open kit" && $4!="header switches"{print $3}' ORDER.tsv); do
  [ $k = C_WHDR_ENG ] && { echo "LATE DONE $(date +%H:%M:%S)"; continue; }
  [ -s tc/$k.ready ] && grep -q "rows with names that do not fit" tc/$k.ready && continue
  nice python3 trycheck.py $k --ready > tc/$k.ready 2>&1
done
cat tc/*.ready > tc/ALL.txt; python3 faults.py; echo "ALL14 DONE $(date +%H:%M:%S)"
