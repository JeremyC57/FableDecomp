#!/usr/bin/env bash
# NF504 chain 2 (serial, one heavy job at a time; every vland carries timeout 900): definer-link census objects, d1 gate chain, tp grade
: ${S:?}; W=$S/w22/agentNF518; cd $W; source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1
bash tools/tcensus504.sh defl 00e80f10 012244b0 01224080 00aeb790 00aebe20 009bcef0 00aeb600
python3 tools/gen504.py gates d1 > work/g_d1/gates.out 2>&1
python3 tools/thunk504.py grade tp > work/tp_grade.out 2>&1
echo done > work/chain2.done
