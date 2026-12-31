#!/bin/bash
# own7b.sh KITDIR OUT : gate step 7b (owner ports) ahead of the full gate, with the text of land_check.sh itself (functions and the block are cut out of it at run time).
# Run in the tree with the kit applied; needs OUT/lv and OUT/own_head. The object folders are links to copies, because the step deletes the head objects.
NR=$(realpath --relative-to="$PWD" "$1"); O=$2; KT=$LT/coordinator/kit; F=$KT/land_check.sh; GATE_JOBS=2; set -u
L=$O/s7b; rm -rf "${L:?}"; mkdir -p $L; cp -r $O/own_head $L/own_head; ln -s $O/lv $L/lv; [ -f $O/NEXTFIX_SYMBOLS.txt ] && cp $O/NEXTFIX_SYMBOLS.txt $L/ || : > $L/NEXTFIX_SYMBOLS.txt
stop() { echo "7B STOP $*"; exit 1; }; step() { :; }
owners=$(awk -F'\t' 'NR>1 && $1!=""{print $1}' $NR/OWNERS.tsv 2>/dev/null | tr '\n' ' ')
awk '/^plan\(\) /{p=1} /^ccpre\(\) /{print; next} /^onetu\(\) /{p=1} /^gained\(\) /{print; next} p{print} p&&/^}/{p=0}' $F > $L/fn.sh
grep -E '^ccone\(\)' $F > $L/one.sh; source $L/fn.sh; source $L/one.sh
awk '/^step 7b$/{p=1; next} p&&/^fi   # LAND_/{exit} p{print}' $F > $L/block.sh; bash -n $L/block.sh || stop 'the text cut out of land_check.sh is not whole'; [ -s $L/block.sh ] || stop 'the text of step 7b was not found in land_check.sh'; source $L/block.sh; [ -z "$owners" ] || [ -s $L/LINK_owners_new.txt ] || stop 'nothing was linked'   # 2026-12-26: the line 'fi   # LAND_PRE (3d)' ended the cut before step 7b, the step said OK without a link
echo "7b: $(head -c 400 $L/LINK_owners_gained.txt 2>/dev/null) OK"
