"""gapscan.py: code in Fable.exe's .text that no landed row covers. Row sizes: the landed objects (coff.tsv: address, D, name, section, ?, size) by the row's self name."""
import os,re,struct,collections as C
S=os.environ['S']; X=open(S+'/dl/game/Fable The Lost Chapters/Fable.exe','rb').read(); pe=struct.unpack_from('<I',X,60)[0]; so=pe+24+struct.unpack_from('<H',X,pe+20)[0]
vs,v,rs,rp=struct.unpack_from('<IIII',X,so+8); base=v+0x400000; T=X[rp:rp+min(rs,vs) if vs else rp+rs]
P=S+'/lanes/LK2/lp4/'; slf={}
for l in open(P+'self.tsv'): 
    a,n=l.rstrip('\n').split('\t')[:2]; slf[a]=n
size={}
for l in open(P+'coff.tsv',errors='replace'):
    q=l.rstrip('\n').split('\t')
    if q[1]=='D' and slf.get(q[0])==q[2]:
        try: size[q[0]]=int(q[5])
        except (ValueError,IndexError): pass
rows=sorted({l.split('\t')[0] for l in open(P+'rows.tsv') if re.match('[0-9a-f]{8}\t',l)}); ra=[int(a,16) for a in rows]
cov=bytearray(len(T))
nosize=0
for i,a in enumerate(ra):
    o=a-base
    if not 0<=o<len(T): continue
    n=size.get(rows[i])
    if n is None: nosize+=1; n=(ra[i+1]-a) if i+1<len(ra) else 1   # unknown size: up to the next row (never reported)
    cov[o:o+n]=b'\1'*min(n,len(T)-o)
gaps=[]; i=0; N=len(T)
while i<N:
    if cov[i]: i+=1; continue
    j=i
    while j<N and not cov[j]: j+=1
    d=T[i:j]; k=0
    while k<len(d) and d[k] in (0xcc,0x90,0): k+=1
    if k<len(d) and len(d[k:].rstrip(b'\xcc\x90\0'))>=3: gaps.append((base+i+k,d[k:].rstrip(b'\xcc\x90\0')))
    i=j
print('.text %x-%x rows %d without size %d; uncovered pieces %d, bytes %d'%(base,base+N,len(ra),nosize,len(gaps),sum(len(g[1]) for g in gaps)))
def kind(a,d):
    w=[struct.unpack_from('<I',d,4*q)[0] for q in range(len(d)//4)]
    if w and sum(base<=x<base+N for x in w)>=.8*len(w): return 'jump table'
    if len(d)>=4 and max(d)<64: return 'index table'
    return 'code?'
c=C.Counter(); o=open(S+'/names/gaps.tsv','w')
for a,d in gaps:
    k=kind(a,d); c[k]+=1; o.write('%08x\t%d\t%s\t%s\n'%(a,len(d),k,d[:24].hex()))
print(c)
