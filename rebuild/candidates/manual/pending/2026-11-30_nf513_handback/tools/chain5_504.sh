#!/usr/bin/env bash
# NF504 chain 5 (serial): the RHP8-6 definer links of i1, i2, d1, tp with absolute paths and planted strong copies
: ${S:?}; W=$S/w22/agentNF513; cd $W; source $S/wine/env.sh >/dev/null 2>&1; export S PYTHONDONTWRITEBYTECODE=1
o() { for a in "$@"; do ls work/tc_defl/wd/*/*/$a/$a.obj work/tc_defl2/wd/*/*/$a/$a.obj work/tc_i2n/wd/*/*/$a/$a.obj 2>/dev/null | head -1; done; }
b() { for a in $(cat batches/$1/rows.txt); do ls work/wd_$1$2/*/*/$a/$a.obj; done; }
D1="$(o 00e80f10)"; bash tools/deflink504.sh i1 'CheckFor' $D1 $(b i1 h) $D1 -- $(b i1 n) $D1
D2="$(o 00aef1f0 00aefaa0)"; bash tools/deflink504.sh i2 'DeleteData' $(o 00aef1f0) $(b i2 h) $D2 -- $(b i2 n) $D2
D3="$(o 012244b0 01224080 00aeb790 00aebe20 009bcef0 00aeb600 004174f1 006e0730 00aeaae0 00aeabe0 00aebea0)"
bash tools/deflink504.sh d1 'PEmitterDatabase|PFont|g_ParticleEmitterDatabase|g_pSubtitleFont|GetEmitterTemplate|CEmitterPointer|Insert@CParticleEmitterList' $(o 00aeb790) $(b d1 h) $D3 -- $(b d1 n) $D3
TH=""; TO=""; for l in $(cut -f1,2 work/spec_tp.tsv | tr '\t' ':'); do ow=${l%%:*}; th=${l##*:}; TH="$TH $(ls work/th_tp/ph/wd/*/*/$ow/$ow.obj) $(ls work/th_tp/ph/wd/*/*/$th/$th.obj)"; TO="$TO $(ls work/th_tp/pn/wd/*/*/$ow/$ow.obj)"; done
D4="$(o $(cat work/tp_deflink_rows.txt))"; bash tools/deflink504.sh tp 'PClass' $(o 009bcf70) $TH $D4 -- $TO $D4
echo done > work/chain5.done
