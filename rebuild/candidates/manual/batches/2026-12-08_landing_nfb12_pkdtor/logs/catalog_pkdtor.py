import re
p='rebuild/build_candidates.ps1'; t=open(p,newline='').read(); nl='\r\n' if '\r\n' in t else '\n'
for a in ['00c2c700','00c2cd90','00c147d0','00c2d0a0','00c2d080']:
    m=re.search(r"        Address = '%s'\r?\n(.*?)        PassPattern = "%a,t,re.S); assert m, a
    body=re.sub(r"        CompilerFlags = '[^']*'\r?\n","",m.group(1))+"        CompilerFlags = '/O2 /Oy /W3 /EHsc'"+nl
    t=t[:m.start(1)]+body+t[m.end(1):]
open(p,'w',newline='').write(t); print('catalog ok')
