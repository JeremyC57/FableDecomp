#!/bin/bash
# evid_ns.sh <run> <headlvw> <newlvw>: per row from existing objects: .drectve v HEAD, strong definers, 0x013B8A98 reloc symbols (gpsreloc)
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
A=$S/w23/agentDEF4; R=$A/runs/$1; HL=$2; NL=$3; K=$A/runwork/$1_work; E=$R/evidence; mkdir -p $E
python3 $A/gen/gpsreloc.py $NL $K/head/oracle.tsv $K/new/payload.json 13b8a98 > $E/gps_relocs_new.txt
python3 $A/gen/gpsreloc.py $HL $K/head/oracle.tsv $K/head/payload.json 13b8a98 > $E/gps_relocs_head.txt
for a in $(cat $R/rows.txt); do o=$(find $NL -name "$a.obj"|head -1); h=$(find $HL -name "$a.obj"|head -1)
  dn=$(objdump -s -j .drectve $o 2>/dev/null | tail -n +5 | md5sum | cut -c1-8); dh=$(objdump -s -j .drectve $h 2>/dev/null | tail -n +5 | md5sum | cut -c1-8)
  { echo "$a drectve head=$dh new=$dn $([ "$dh" = "$dn" ] && echo EQUAL || echo DIFFERENT)"; objdump -s -j .drectve $o | tail -n +5; } > $E/drectve_$a.txt
  python3 $A/gen/comdatsel.py $o | awk -F'\t' '$3=="sel=1" || $3=="sel=-"' > $E/definers_$a.txt
  objdump -t $o | grep -c 'GPreviousSelected' > /dev/null
  echo "$a $(head -1 $E/drectve_$a.txt | cut -d' ' -f5) strong=$(cut -f1 $E/definers_$a.txt | tr '\n' ' ' | cut -c1-120) syms13b8a98: head=$(grep "^$a" $E/gps_relocs_head.txt | cut -d' ' -f2 | cut -c1-40) new=$(grep "^$a" $E/gps_relocs_new.txt | cut -d' ' -f2 | cut -c1-40)"
done
