import re,sys
t=open('rebuild/build_candidates.ps1').read(); i=t.index("Address = '%s'"%sys.argv[1]); b=t[i:t.index('}',i)]; m=re.search(r"CompilerFlags = '([^']*)'",b); print(m[1] if m else '/O2 /Oy /W3')
