"""unused_check.py KIT_DIR: read DIFFCOPY_OK.txt, count references to each outside copy in its own object (this morning's, or $S/pd/now). Prints used / missing."""
import os,re,struct,sys
S=os.environ['S']; K=sys.argv[1]
self={l.split('\t')[0]:l.split('\t')[1].strip() for l in open(K+'/SELF_SYMBOLS.tsv') if '\t' in l}
def refs(p,sym):
    d=open(p,'rb').read(); ps,ns=struct.unpack_from('<II',d,8); st=ps+18*ns; idx=set(); i=0
    def nm(e):
        if e[:4]!=b'\0\0\0\0': return e[:8].rstrip(b'\0').decode('latin1')
        o=st+struct.unpack_from('<I',e,4)[0]; return d[o:d.index(b'\0',o)].decode('latin1')
    while i<ns:
        e=d[ps+18*i:ps+18*i+18]
        if nm(e)==sym: idx.add(i)
        i+=1+e[17]
    n=0
    for s in range(struct.unpack_from('<H',d,2)[0]):
        h=20+40*s
        if d[h:h+6]==b'.debug': continue
        q=struct.unpack_from('<I',d,h+24)[0]
        for r in range(struct.unpack_from('<H',d,h+32)[0]): n+=struct.unpack_from('<I',d,q+10*r+4)[0] in idx
    return bool(idx),n
c={'unused':0,'USED':0,'missing':0}
for l in open(K+'/DIFFCOPY_OK.txt'):
    if not l.startswith('- home'): continue
    m=re.findall(r'0x([0-9A-Fa-f]{8})',l.split('(thin row of')[0]); h=m[0].lower(); sym=l.split()[3].rstrip(':')
    for a in m[1:]:
        a=a.lower(); ps=[q for q in (f'{S}/pd/now/lanes/LK2/lp4/obj/{a}.obj',f'{S}/lanes/LK2/lp4/obj/{a}.obj') if os.path.exists(q)]
        d,n=refs(ps[0],sym) if ps else (False,0)
        k='missing' if not d else 'USED' if n else 'unused'; c[k]+=1
        if k!='unused': print(k,h,a,n)
print(c)
