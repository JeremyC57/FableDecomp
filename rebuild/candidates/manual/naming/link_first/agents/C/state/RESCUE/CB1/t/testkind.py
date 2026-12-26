"""testkind.py KIT HEADTREE KITTREE: rows of pm/pt_KIT.lst whose SOURCE the kit's patch edits: does the test (kit tree, else head tree) include a file of src/compiled (itself or through another test)? Prints the others with the names in them."""
import os,re,sys
L=os.environ['L']; K,H,T=sys.argv[1:]; t=open(H+'/rebuild/build_candidates.ps1',encoding='utf-8-sig').read().replace('\r',''); P=set(re.findall(r'(?m)^\+\+\+ b/(\S+)',open(L+'/k/%s.patch'%K).read()))
def rd(p):
    for r in (T,H):
        if os.path.exists(r+'/'+p): return open(r+'/'+p,encoding='latin-1').read()
    return ''
def full(p,seen):
    if p in seen: return ''
    seen.add(p); x=rd(p); o=x
    for i in re.findall(r'(?m)^\s*#\s*include\s+"([^"]+)"',x):
        for b in (os.path.normpath(os.path.dirname(p)+'/'+i),os.path.normpath('rebuild/tests/'+i)):
            if rd(b): o+=full(b,seen); break
    return o
n=e=0
for r in open(L+'/pm/pt_%s.lst'%K).read().split():
    i=t.find("Address = '%s'"%r); b=t[i:t.index('\n    }',i)]; s='rebuild/src/compiled/'+re.search(r"\bSource = '([^']*)'",b)[1]; m=re.search(r"TestSource = '([^']*)'",b); q='rebuild/tests/'+m[1] if m else ''
    if s not in P: continue
    e+=1; seen=set(); x=full(q,seen)
    if any(z.startswith('rebuild/src/compiled') for z in seen): continue
    n+=1; print(r,'test in patch' if q in P else 'HEAD test','|',os.path.basename(s)[:60],'| headers',','.join(re.findall(r'#include "(\w+/[^"]+)"',x))[:80],'| classes',','.join(re.findall(r'(?m)^\s*(?:class|struct)\s+(\w+)\s*[:{]?',x))[:110])
print(K,'edited rows',e,'tests that do not include a row source',n)
