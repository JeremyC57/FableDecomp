"""rs3_dpb.py ROW... : RS3 text with the row's own CDefPointeeBase replaced by engine/CDefPointeeBase.h, read in the command line's optimize state (??_G = home 0x0042D9A0) -> $L/rs3/dpb/ROW.cpp"""
import os,sys,re
L=os.environ['L']+'/rs3/'; os.makedirs(L+'dpb',exist_ok=True)
for a in sys.argv[1:]:
    s=open(L+'text/%s.cpp'%a,errors='surrogateescape').read(); m=re.search(r'(?m)^(?:class|struct) CDefPointeeBase\s*:[^;{]*\{',s)
    if not m: print(a,'no class text'); continue
    d=0
    for k in range(m.end()-1,len(s)):
        d+=(s[k]=='{')-(s[k]=='}')
        if not d: break
    e=s.index('\n',k)+1; pr=''.join(x+'\n' for x in re.findall(r'(?m)^#pragma optimize\(.*?\)',s[:m.start()])); body=s[m.start():e]
    new='#pragma optimize("", on)   // the deleting destructor of CDefPointeeBase has the command line\'s state, as at 0x0042D9A0\n#include "engine/CDefPointeeBase.h"\n'+pr
    t=s[:m.start()]+(new if pr else '#include "engine/CDefPointeeBase.h"\n')+s[e:]; open(L+'dpb/%s.cpp'%a,'w',errors='surrogateescape').write(t); print(a,len(body),pr.replace('\n','|'))
