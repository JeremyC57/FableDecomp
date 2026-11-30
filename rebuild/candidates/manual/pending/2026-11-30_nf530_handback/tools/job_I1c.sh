#!/usr/bin/env bash
# job_I1c.sh: I1 run 3 gates + link + name_gate, then the old-spelling object census (HEAD objects of every landed source naming
# CSubDefInfoMap, plus 0x00458C66's AssassinRush stand-in emitters: none besides the row), UND / DEF grep, pk_all --leaf on each emitter.
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; source $S/wine/env.sh >/dev/null 2>&1
unset TMPDIR TMP FABLE_HDR_OVERLAY; export PYTHONDONTWRITEBYTECODE=1; A=$S/w22/agentNF530; W=$A/work; cd /home/user/FableDecomp; R=rebuild/src/compiled
bash $A/tools/job_bat.sh I1 > $W/bat_I1.log 2>&1
bash $A/tools/job_link.sh I1 009ad4a0 > $W/link_I1.log 2>&1
bash $A/tools/job_ng.sh I1 > $W/ng_I1.log 2>&1
CA=""; for x in 006250b0 0046ee98 00630350 009b0200 009b0170 0067d610 0067c6d0 0067c9f0 0067ca70 00f28f90; do CA="$CA $x=$(ls $R/*/*/*_$x.cpp | head -1)"; done
bash $A/hptools/job_obj.sh $W/cen_I1 - $CA
E=$A/batches/I1/evidence; mkdir -p $E/census
for o in $W/cen_I1/*.obj; do x=$(basename $o .obj); llvm-nm $o 2>/dev/null | grep -F 'LowerBound' | sed "s|^|$x |"; done > $E/census/lowerbound_nm.txt
for x in $(grep -F 'CSubDefInfoMap' $E/census/lowerbound_nm.txt | awk '{print $1}' | sort -u); do lf=$(python3 -c "import json;print(json.load(open('$W/trk/base1/status/rec.json'))['$x'].get('self_leaf',''))")
  timeout 900 python3 -I -B $A/hptools/pk_all.py $W/cen_I1/$x.obj $x "--leaf=$lf" --addrs=$W/addrs.tsv > $E/census/pk_$x.txt 2>&1; done
echo JOBDONE > $W/jobI1c.done
