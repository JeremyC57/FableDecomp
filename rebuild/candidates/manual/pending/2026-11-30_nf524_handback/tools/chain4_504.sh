#!/usr/bin/env bash
# NF504 chain 4 (serial): census objects for the definer links, then the RHP8-6 definer links of i1, i2, d1, tp (planted copies)
: ${S:?}; W=$S/w22/agentNF524; cd $W; source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1
bash tools/tcensus504.sh defl2 004174f1 006e0730 00aeaae0 00aeabe0 00aebea0 $(cat work/tp_deflink_rows.txt)
o() { for a in "$@"; do ls work/tc_defl/wd/*/*/$a/$a.obj work/tc_defl2/wd/*/*/$a/$a.obj work/tc_i2n/wd/*/*/$a/$a.obj 2>/dev/null | head -1; done; }
bash tools/deflink504.sh i1 'CheckFor' 00e81ad0 $(o 00e80f10)
bash tools/deflink504.sh i2 'DeleteData' $(ls work/tc_i2n/wd/00/ae/00aef1f0/00aef1f0.obj) $(o 00aef1f0 00aefaa0)
bash tools/deflink504.sh d1 'PEmitterDatabase|PFont|g_ParticleEmitterDatabase|g_pSubtitleFont|GetEmitterTemplate' $(ls work/tc_defl/wd/01/22/012244b0/012244b0.obj) $(o 012244b0 01224080 00aeb790 00aebe20 009bcef0 00aeb600 004174f1 006e0730 00aeaae0 00aeabe0 00aebea0)
echo done > work/chain4.done
