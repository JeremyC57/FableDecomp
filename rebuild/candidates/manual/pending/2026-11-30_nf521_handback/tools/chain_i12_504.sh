#!/usr/bin/env bash
# NF504: i1 then i2 gate chains, serially (one heavy job at a time); every vland inside carries timeout 900
: ${S:?}; W=$S/w22/agentNF521; cd $W
python3 tools/gen504.py gates i1 > work/g_i1/gates.out 2>&1
python3 tools/gen504.py gates i2 > work/g_i2/gates.out 2>&1
echo done > work/chain_i12.done
