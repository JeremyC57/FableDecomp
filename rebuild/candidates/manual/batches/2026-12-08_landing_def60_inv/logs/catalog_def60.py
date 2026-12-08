import re
p='rebuild/build_candidates.ps1'; t=open(p,newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
want={'00c28e50':('/O2 /Oy /W3 /EHsc /Gr /MD','rtm-vs2003'),'00c28fc0':('/O2 /Oy /W3 /EHsc /Gr',None),
      '01213470':('/O2 /Oy /W3 /EHsc /Gr /MD','rtm-vs2003'),'01213479':('/O2 /Oy /W3 /EHsc /Gr /MD','rtm-vs2003')}
for a,(fl,comp) in want.items():
    m=re.search(r"        Address = '%s'\r?\n(.*?)        PassPattern = "%a,t,re.S); assert m, a
    body=m.group(1)
    body=re.sub(r"        CompilerFlags = '[^']*'\r?\n","",body); body=re.sub(r"        Compiler = '[^']*'\r?\n","",body)
    body+=f"        CompilerFlags = '{fl}'"+nl+(f"        Compiler = '{comp}'"+nl if comp else "")
    t=t[:m.start(1)]+body+t[m.end(1):]
open(p,'w',newline='').write(t); print('ok')
