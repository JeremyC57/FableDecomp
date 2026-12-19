#!/bin/bash
D=$(cd $(dirname $0); pwd); K=$FABLE_KITS_OUT/LF2_WEATHERMASK_1
cat $D/self_base.tsv >> $K/SELF_SYMBOLS.tsv; [ -s $D/residual_ok.tsv ] && cp $D/residual_ok.tsv $K/RESIDUAL_OK.tsv
cp $D/head_leaf.tsv $K/HEAD_LEAF.tsv; cat $D/renamed.tsv >> $K/RENAMED.tsv
