#!/bin/bash
# census_orm.sh: NF532-4 census of the four map pick-any COMDATs (x/orm_syms.txt) over x/census_orm_list.txt
export S=/tmp/claude-0/-home-user-FableDecomp/5221bbec-fb18-575f-8649-a32d96bb1c2d/scratchpad; export A=$S/w23/agentDEF32
run1(){ f=$1; t=$(basename $f .cpp); case $f in */runs/*) t="RUN_$t";; esac; bash $A/gen/scan1.sh $f $t $(cat $A/x/orm_syms.txt); }
export -f run1
cat $A/x/census_orm_list.txt | xargs -P 3 -I{} bash -c 'run1 {}' > $A/x/census_orm_out.txt 2>&1
echo CENSUS_DONE >> $A/x/census_orm_out.txt
