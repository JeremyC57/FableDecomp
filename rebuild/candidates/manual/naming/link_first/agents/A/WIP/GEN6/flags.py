import re,sys,os
PS=open(os.environ['W']+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read(); b=PS[PS.index("Address = '%s'"%sys.argv[1]):]; b=b[:b.index('    }')]
m=re.search(r"CompilerFlags = '([^']*)'",b); print(' '.join(x for x in (m[1] if m else '').split() if x not in('/O2','/Oy','/W3')))
