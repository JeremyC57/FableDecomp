#!/bin/bash
# one.sh ROW...: gen, compile, own bytes, tables, copies
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; D=$L/v12/u3; cd $W
for a in "$@"; do python3 -c "
import sys;sys.path.insert(0,'$D');import gen;sys.exit(0 if '$a' in gen.R else 1)" && python3 $D/gen.py $a; bash $D/comp.sh $a | grep -v " ok"; PYTHONPATH=$L/t python3 $D/own.py $a 2>&1 | tail -1| cut -c1-400; echo $a > $D/try/one.lst; bash $D/cmpcopies.sh $D/try/one.lst | grep NEWNEQ | sed 's/.*| NEWNEQ/   NEWNEQ/' | cut -c1-900; bash $D/vt.sh $a | cut -c1-200; done
