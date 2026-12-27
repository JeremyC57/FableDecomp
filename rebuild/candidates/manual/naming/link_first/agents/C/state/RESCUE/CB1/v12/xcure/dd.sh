#!/bin/bash
# dd.sh ADDR LEN: side by side, Fable.exe and the draft object
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; O=$L/v12/xcure; python3 $L/t/xdis.py $1 $2 | cut -d' ' -f2- | expand -t 9 > $L/pm/x.txt; s=$(strings -n 8 $O/obj/$1.obj | grep -m1 -F "${3:-$(sed -n 's/^\/\/ Leaf: //p' $O/src/$1.cpp | cut -c1-60)}"); python3 $L/t/odis.py $O/obj/$1.obj "$s" | sed 's/^ *[0-9a-f]* //; s/  */ /g' > $L/pm/o.txt; diff -y -W 130 $L/pm/x.txt $L/pm/o.txt
