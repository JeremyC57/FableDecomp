#!/usr/bin/env bash
# NF504 chain 7 (serial): hs definer-link census objects (the table binders of the new names) and the hs definer link
: ${S:?}; W=$S/w22/agentNF516; cd $W; source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1
bash tools/tcensus504.sh hsd 00aebc90 006e0fc0 006e05f0
D=$(for a in 00aebc90 006e0fc0 006e05f0; do ls work/tc_hsd/wd/*/*/$a/$a.obj; done)
b() { for a in $(cat batches/hs/rows.txt); do ls work/wd_hs$1/*/*/$a/$a.obj; done; }
bash tools/deflink504.sh hs 'CParticleEmitter' $(ls work/tc_hsd/wd/*/*/00aebc90/00aebc90.obj) $(b h) $D -- $(b n) $D
echo done > work/chain7.done
