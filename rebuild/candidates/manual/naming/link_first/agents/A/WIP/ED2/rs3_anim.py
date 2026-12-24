"""rs3_anim.py ROW... : RS3 text with the row's own CAnimFilterBase replaced by engine/CAnimFilterBase.h (size opt-in: ??_G = home 0x0041CCE4) -> $L/rs3/anim/ROW.cpp"""
import os,sys,re
L=os.environ['L']+'/rs3/'; os.makedirs(L+'anim',exist_ok=True)
for a in sys.argv[1:]:
    s=open(L+'text/%s.cpp'%a,errors='surrogateescape').read(); m=re.search(r'(?m)^(?:class|struct) CAnimFilterBase\s*(?://[^\n]*\n\s*)?\{',s)
    if m:
        d=0
        for k in range(m.end()-1,len(s)):
            d+=(s[k]=='{')-(s[k]=='}')
            if not d: break
        e=s.index('\n',k)+1; m=re.compile(re.escape(s[m.start():e])).search(s) if s[k+1]==';' else None
    if not m: print(a,'no class text'); continue
    pr=''.join(x+'\n' for x in re.findall(r'(?m)^#pragma optimize\(.*?\)',s[:m.start()])[-2:]); n=s[:m.start()]+'#define FABLE_RETAIL_CANIMFILTERBASE_SIZE_PASS27\n#include "engine/CAnimFilterBase.h"\n'+pr+s[m.end():]
    n=re.sub(r'(?m)^class CAnimFilterBase;\n','',n,count=1); open(L+'anim/%s.cpp'%a,'w',errors='surrogateescape').write(n); print(a,len(m[0]),pr.replace('\n','|'))
