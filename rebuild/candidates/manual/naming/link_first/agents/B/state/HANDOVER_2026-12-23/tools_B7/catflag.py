"""catflag.py ADDR SRC : puts the catalog's CompilerFlags as the // Flags: line of SRC when it has none (try_hw reads that line)"""
import sys,re,os
a,p=sys.argv[1:3]; t=open(p,encoding='utf-8',errors='surrogateescape',newline='').read(); ps=open(os.environ['W']+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read()
m=re.search(r"Address = '%s'(.*?)\n    \}"%a,ps,re.S); f=re.search(r"CompilerFlags = '([^']*)'",m[1]) if m else None
x=' '.join(q for q in (f[1].split() if f else []) if q not in ('/O2','/Oy','/W3','/nologo','/c'))
if x and not re.search(r'^// Flags:',t,re.M): open(p,'w',encoding='utf-8',errors='surrogateescape',newline='').write('// Flags: %s\n'%x+t); print(a,'flags',x)
