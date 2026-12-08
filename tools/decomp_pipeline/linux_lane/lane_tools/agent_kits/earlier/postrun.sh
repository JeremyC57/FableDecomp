#!/bin/bash
# postrun.sh <run> <addr:leaf>...: after grade_run2: copy strict grades, pk HEAD v new, relsym, vtgate (every ??_7) into runs/<run>/evidence
S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export S; A=$S/w23/agentDEF32; r=$1; shift
R=$A/runs/$r; K=$A/runwork/${r}_work; E=$R/evidence; mkdir -p $E
for g in head_st new_st new_ns; do grep -vE '^\s*$' $K/grade_$g.txt | grep -E 'MATCH|DIFFER|PASS|FAIL|WARN|EXIT|ERROR' > $E/grade_$g.txt; done
echo "== grades"; cat $E/grade_new_st.txt | cut -c1-150
echo "== pk"; bash $A/gen/pkcmp.sh ${PKH:-$K/lvw_head_st} ${PKN:-$K/lvw_new_st} $E "$@" 2>&1 | tee $E/PK.txt | head -20
printf 'address\tmodule\tname\tlength\n' > $K/rows.tsv; for x in "$@"; do printf '%s\tm\t%s\t0\n' ${x%%:*} ${x#*:} >> $K/rows.tsv; done
echo "== relsym"; python3 $A/gen/relsym.py ${PKN:-$K/lvw_new_st} $K/rows.tsv 2>&1 | tail -6 | tee $E/RELSYM.txt
echo "== vtgate"; python3 $A/gen/vtgate.py $(find ${PKN:-$K/lvw_new_st} -name '*.obj' | grep -v '_test\|\.t\.obj') 2>&1 | tee $E/VTGATE.txt | cut -c1-200 | head
