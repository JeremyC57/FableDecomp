# locindex.py : one compile-free index of every landed object's symbols, from the shared orphan cache (newest entry per row): loc/defs.tsv and loc/refs.tsv (symbol <tab> rows), ?A0x hashes stripped
import os,re,collections
C='/opt/fable_lane/orphan_cache/'; O='/opt/fable_lane/sr/loc/'; os.makedirs(O,exist_ok=True); new={}
for e in os.scandir(C):
    a=e.name[:8]
    if e.name.endswith('.tsv') and re.fullmatch(r'[0-9a-f]{8}',a):
        t=e.stat().st_mtime
        if a not in new or t>new[a][0]: new[a]=(t,e.path)
H=re.compile(r'\?A0x[0-9a-f]{8}'); D=collections.defaultdict(list); U=collections.defaultdict(list)
for a in sorted(new):
    for l in open(new[a][1],errors='replace'):
        k,_,s=l.rstrip('\n').partition('\t')
        if s[:1] in '?_@' : (D if k=='D' else U)[H.sub('?A0x',s)].append(a)
for n,T in (('defs',D),('refs',U)):
    with open(O+n+'.tsv.tmp','w') as o: o.writelines(f"{s}\t{' '.join(T[s])}\n" for s in sorted(T))
    os.replace(O+n+'.tsv.tmp',O+n+'.tsv')
open(O+'rows.txt','w').write('\n'.join(sorted(new))+'\n'); print('rows',len(new),'defined names',len(D),'referenced names',len(U))
