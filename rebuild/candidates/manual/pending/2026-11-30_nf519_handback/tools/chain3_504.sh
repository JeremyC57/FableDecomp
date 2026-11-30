#!/usr/bin/env bash
# NF504 chain 3 (serial; every vland carries timeout 900): the 0x01229400 precedent object, the d1 regrade (test edit + COMDAT renames)
: ${S:?}; W=$S/w22/agentNF519; cd $W; source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1
bash tools/tcensus504.sh ref 01229400
python3 tools/gen504.py gates d1 > work/g_d1/gates.out 2>&1
echo done > work/chain3.done
