"""selall.py KIT [HEADDIR NEWDIR HSUF NSUF]: selection of every defined function / datum in the new objects against HEAD's object of the same row (section flag COMDAT, selection byte); prints changes, and new pick-any or strong symbols whose name another census row defines"""
import sys,os,struct,collections
L='SDIR/lanes/CB3/'; K=sys.argv[1]; V=L+f'nv/vtp/{K}/'; A=sys.argv[2:] or [V+'h',V+'n','.obj','.obj']
t=open(L+'d1/census.py').read(); exec(t[t.index('def defs(p)'):t.index('for K in sys.argv')])
def sel(p):
    d=open(p,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; ch={k+1:struct.unpack_from('<I',d,20+40*k+36)[0] for k in range(ns)}; r=defs(p); o={}
    po,m=struct.unpack_from('<II',d,8); st=po+18*m; i=0
    while i<m:
        b=d[po+18*i:po+18*i+18]; nm=(d[st+struct.unpack_from('<I',b,4)[0]:].split(b'\0',1)[0] if b[:4]==b'\0\0\0\0' else b[:8].rstrip(b'\0')).decode('latin1'); sc=struct.unpack_from('<h',b,12)[0]
        if b[16]==2 and sc>0: o[nm]='pickany' if ch[sc]&0x1000 and r.get(nm) not in(0,1) else 'strong'
        i+=1+b[17]
    return o
R=open(L+f'in/{K}/rows.txt').read().split(); C=collections.defaultdict(list); n=0
for r in R:
    h,x=sel(f'{A[0]}/{r}{A[2]}'),sel(f'{A[1]}/{r}{A[3]}')
    for s in set(h)&set(x):
        n+=1
        if h[s]!=x[s]: C[s,h[s]+' -> '+x[s]].append(r)
print(K,n,'symbols in both objects,',len(C),'change'); 
for (s,w),v in sorted(C.items()): print('  ',w,s[:120],' '.join(v))
