#!/bin/bash
S=/tmp/claude-0/s/912842151751/scratchpad; L=$S/lanes/CB2; . $L/e_g.sh; export L FABLE_EXE; unset X2
bash $L/tools/hk.sh C_IPTR_3 2>&1 | tail -2; bash $L/r/trn19.sh C_IPTR_3 try7.out 006f83c0; grep "^0" $L/r/C_IPTR_3/try7.out; bash $L/r/mini.sh C_IPTR_3 > $L/r/C_IPTR_3/mini.log 2>&1
for K in C_CAMTAB_1 C_NYMPH_1 C_IPTR_1 C_ACTION_3 C_ACTION_2 C_ACTION_11; do [ -d $L/r/$K/inc ] && export X2="-IZ:$L/r/$K/inc" || unset X2; rows=$(cd $L/r/$K/e; for f in *.cpp; do [ $f -nt ${f%.cpp}.obj ] && echo ${f%.cpp}; done); echo "$K $(echo $rows)"; [ -n "$rows" ] && { [ -d $L/r/$K/ov ] && echo "OV $K"; bash $L/r/trn19.sh $K fid.out $rows; grep "^0" $L/r/$K/fid.out | cut -c1-120; }; done; echo RETR_DONE
