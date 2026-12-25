# pkd.py KITDIR SCAN: PKD.tsv (row symbol emitter=thin parent) from the GAINED NEQ unreferenced copies of a scan, and the `// Pick-any:` note of each in the row; prints what is not covered
from lib import *
K,sc=sys.argv[1:3]; a=None; o=['address\tsymbol\temitter']
for l in open(sc).read().split('\n'):
    if re.fullmatch('[0-9a-f]{8}',l): a=l; continue
    m=re.match(r'\s+GAINED (\S+) (\S+) size (\S+) leafref (\w) reach (\w) (\S+)',l)
    if not m: continue
    p=W+'/'+src(a); t=open(p,newline='').read(); inc=re.search(r'#include "\.\./src/compiled/.*_([0-9a-f]{8})\.cpp"',t)
    sys.path.insert(0,LT+'/coordinator'); from objeq_rename import coff
    sy=[x['name'] for x in coff(L+'/obj/%s.new.obj'%a)[1].values() if x['name'].startswith(m[6])]; s=max(set(sy),key=len) if sy else m[6]
    if m[1]=='NEQ' and m[4]=='n' and m[5]=='n' and inc:
        o.append('\t'.join((a,s,inc[1])))
        n='// Pick-any: %s -- unreferenced (only its own .debug$F), the copy of the unit 0x%s, comdat_cmp IDENTICAL to it; home 0x%s differs (EXTRA_RULES, pick-any debt)\n'%(s,inc[1].upper(),m[2].upper())
        if n not in t: t=t.replace('#include "../src',n+'#include "../src',1); open(p,'w',newline='').write(t)
    else: print('OPEN',a,m[1],m[2],'ref',m[4],'reach',m[5],s[:140])
open(K+'/PKD.tsv','w').write('\n'.join(o)+'\n'); print(len(o)-1,'debt lines')
