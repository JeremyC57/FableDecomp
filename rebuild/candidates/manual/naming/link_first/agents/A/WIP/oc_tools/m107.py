import re,glob,sys,collections
S,M=sys.argv[1:3]
src=open('tools/decomp_pipeline/linux_lane/lane_tools/coordinator/kit/home_change.py').read()
out=[l for l in open(S+'/oc/m107.out',encoding='latin1')]
rows=[l.rstrip('\r\n').split('\t') for l in open(M)][1:]
self={}
for l in open('rebuild/oracles/self_symbols.tsv',encoding='latin1'):
    p=l.rstrip('\r\n').split('\t'); self.setdefault(p[0].lower().replace('0x',''),[]).append(p[1:])
pub=set(l.strip().split()[-1] for l in open(S+'/oc/pub.txt',encoding='latin1') if l.strip())
c=collections.Counter(); seen=set()
for a,n,form,kit,fn,place in rows:
    if a in seen: print('DUP',a)
    seen.add(a)
    f=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); t=open(f[0],encoding='latin1').read() if f else ''
    leaf=re.search(r'(?m)^// Leaf: (\S+)',t); lf=leaf[1] if leaf else None
    L=[l for l in out if n in l or fn.replace('::','::') in l]
    ln=[l for l in out if n in l]
    hdr=[l for l in ln if re.search(r'\.hpp|\.h\b',l)]
    rec=self.get(a); ns=rec and any(n in x for x in rec)
    pl=place.split(': ')[1].split(' ')
    okp=any(pl[0].lower() in l.lower() and re.search(r'\b%s\b'%pl[1].split('-')[0],l) for l in hdr)
    st=('may' if "'%s'"%a in src else '')
    k=(bool(f),lf==n if lf else 'noleaf',bool(ns),n in pub,bool(hdr),okp,st,form); c[k]+=1
    if not(f and (lf==n or ns) and n in pub and hdr and okp): print(a,n,k,lf,rec and rec[0][:3])
for k,v in c.items(): print(v,k)
