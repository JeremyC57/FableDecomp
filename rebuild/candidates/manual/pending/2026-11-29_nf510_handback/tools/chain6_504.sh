#!/usr/bin/env bash
# NF504 chain 6 (serial): hs gate chain (gen504 gates = chain491), then the tp definer link with a planted copy of a set member
: ${S:?}; W=$S/w22/agentNF510; cd $W; source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1
python3 tools/gen504.py gates hs > work/g_hs/gates.out 2>&1
bash work/chain5b.sh
echo done > work/chain6.done
