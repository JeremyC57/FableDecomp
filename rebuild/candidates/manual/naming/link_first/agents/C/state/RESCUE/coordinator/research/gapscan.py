# read-only: code in Fable.exe's .text that no known function covers (no bytes are written anywhere)
import os,struct,sys,bisect,re,glob
S=os.environ['S']; W=S+'/wt_coord'
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; o=pe+24+struct.unpack_from('<H',d,pe+20)[0]
secs=[]
for i in range(n):
    b=d[o+40*i:o+40*i+40]; vs,va,rs,rp=struct.unpack_from('<4I',b,8); secs.append((b[:8].rstrip(b'\0').decode(),0x400000+va,min(vs,rs),rp,struct.unpack_from('<I',b,36)[0]))
print(secs)
iv=[]; src=[W+'/rebuild/oracles/auto-re-candidates.tsv']
for f in src:
    for l in open(f,encoding='latin1'):
        p=l.rstrip('\n').split('\t')
        try: iv.append((int(p[0],16),int(p[0],16)+int(p[2])))
        except Exception: pass
selfs={int(l.split('\t')[0],16) for l in open(W+'/rebuild/oracles/self_symbols.tsv') if re.match(r'[0-9a-f]{8}\t',l)}
iv.sort(); print('candidates',len(iv),'landed',len(selfs),'landed without candidate',len(selfs-{a for a,b in iv}))
nm,va,sz,rp,fl=[s for s in secs if s[0]=='.text'][0]; t=d[rp:rp+sz]; cov=bytearray(sz)
for a,b in iv:
    if va<=a<va+sz: cov[a-va:b-va]=b'\1'*(min(b,va+sz)-a)
gaps=[];i=0
while i<sz:
    if cov[i]: i=cov.find(b'\0',i); 
    if i<0: break
    j=cov.find(b'\1',i); j=sz if j<0 else j
    k=i
    for m in re.finditer(rb'(?:[^\xcc]|\xcc(?!\xcc|$))+',t[i:j]):
        a=i+m.start(); x=t[a:i+m.end()].strip(b'\xcc\x90')
        if len(x)>=3: gaps.append((va+a,len(x)))
    i=j
import collections
print('pieces of code outside rows',len(gaps),'bytes',sum(g[1] for g in gaps)); 
al=[g for g in gaps if g[0]%16==0]; print('on a multiple of 16',len(al),'bytes',sum(g[1] for g in al))
print('size classes',collections.Counter('<=16' if g[1]<=16 else '<=64' if g[1]<=64 else '<=256' if g[1]<=256 else '>256' for g in gaps))
print('by region',collections.Counter('%03x'%(g[0]>>20) for g in gaps))
open(S+'/tmp1/gaps.tsv','w').write(''.join('%08x\t%d\n'%g for g in gaps))
