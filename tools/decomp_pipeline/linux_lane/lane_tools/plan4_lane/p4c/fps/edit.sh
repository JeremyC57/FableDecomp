set -e
C=rebuild/src/compiled
for f in $C/00/57/*_0057cb7e.cpp $C/00/6d/*_006d8580.cpp $C/00/75/*_0075aec0.cpp $C/00/8c/*_008c6db0.cpp; do
  python3 - "$f" <<'PY'
import re,sys
p=sys.argv[1]; t=open(p,encoding='utf-8').read(); n0=t
t,k=re.subn(r'^extern long g_[Ff]ramesPerSecond;[^\n]*$', '#include "engine/CMainGameComponent.h"   // ?ConstantFPS@CMainGameComponent@@1JA 0x01375550 (protected static; Ego_r / FableWin), read through the inline GetConstantFPS()', t, count=1, flags=re.M)
assert k==1, p
parts=t.split('\n'); out=[]
for line in parts:
    code,sep,com=line.partition('//')
    code=re.sub(r'\bg_[Ff]ramesPerSecond\b','CMainGameComponent::GetConstantFPS()',code)
    out.append(code+sep+com)
open(p,'w',encoding='utf-8').write('\n'.join(out))
PY
done
