# flags of the three rows in the trial tree's build list
p='rebuild/build_candidates.ps1'; t=open(p,encoding='utf-8-sig').read(); import re
for a in('00ef87d0','00ef5cb0','00ef4320'):
    i=t.index("Address = '%s'"%a); j=t.index('    }',i); s=t[i:j]; t=t[:i]+re.sub(r"CompilerFlags = '[^']*'","CompilerFlags = '/O2 /Oy /W3'",s)+t[j:]
open(p,'w',encoding='utf-8-sig').write(t)
