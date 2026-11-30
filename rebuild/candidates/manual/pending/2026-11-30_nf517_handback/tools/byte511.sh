#!/usr/bin/env bash
# byte511.sh <batch>: NF515 item 3 byte work: runpair510 (vland HEAD v new of the batch rows) then pkgate438 (pk_all --leaf + pvr on both
# objects of every row). Serial; launch with nohup.
: ${S:?}; W=$S/w22/agentNF517; b=$1; cd $W
source $S/wine/env.sh >/dev/null 2>&1; export S; unset TMPDIR TMP; export PYTHONDONTWRITEBYTECODE=1
bash tools/runpair510.sh $b > work/runpair_$b.out 2>&1
timeout 900 python3 tools/pkgate438.py $b $b > work/pk_$b.out 2>&1
echo done > work/byte_$b.done
