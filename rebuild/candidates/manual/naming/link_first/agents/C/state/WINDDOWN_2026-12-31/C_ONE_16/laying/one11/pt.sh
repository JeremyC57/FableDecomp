#!/bin/bash
source /tmp/claude-0/s/912842151751/scratchpad/lanes/CB1.env >/dev/null 2>&1; export S L W; export BASEREF=a1bb2df79495c0ecc0e7ce4471fc14c6f6467998; D=$L/v12/one11; K=C_ONE_11
(flock 9; bash $D/t/trial6.sh $K $D/all.lst $D/obj_old $D/obj; python3 $D/t/trial6b.py $K $D/all.lst $D/src $D/obj; bash $D/t/pretrial.sh $K $D/all.lst; echo PTEND) 9> $S/lanes/CB1_pretrial.lock > $L/pm/pt_$K.out 2>&1
