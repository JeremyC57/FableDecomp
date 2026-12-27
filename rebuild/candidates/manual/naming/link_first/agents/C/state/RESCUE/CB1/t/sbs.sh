#!/bin/bash
# sbs.sh FOLDER ADDR SYMBOL LEN: Fable.exe beside the draft object, line by line
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; cd $S/wt_coord; X=$(mktemp -d); python3 $L/t/disa.py $2 $4 > $X/r; python3 $L/t/odis.py $L/v12/$1/obj/$2.obj "$3" > $X/m
n() { sed -E 's/^ *[0-9a-f]+:?[ \t]+//; s/[ \t]+/ /g; s/^ //; s/ *$//; s/0x0+/0x/g' $1; }; diff --side-by-side -W 170 <(n $X/r) <(n $X/m); rm -r $X
