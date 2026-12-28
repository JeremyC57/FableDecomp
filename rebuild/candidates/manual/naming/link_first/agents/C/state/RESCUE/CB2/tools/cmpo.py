# cmpo.py NEW.obj REF.obj.. : every function of REF.obj that NEW.obj also has: bytes, relocations and names compared
import sys,struct
def secs(f):
    d=open(f,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; st,k=struct.unpack_from('<II',d,8); sb=st+18*k; opt=struct.unpack_from('<H',d,16)[0]
    nm=lambda i:(d[sb+struct.unpack_from('<I',d,st+18*i+4)[0]:].split(b'\0',1)[0] if d[st+18*i:st+18*i+4]==b'\0\0\0\0' else d[st+18*i:st+18*i+8].rstrip(b'\0')).decode()
    i=0; out={}
    while i<k:
        o=st+18*i; v,se,t,c,a=struct.unpack_from('<IhHBB',d,o+8)
        if c==2 and se>0:
            q=20+opt+40*(se-1); sz,rp,rl=struct.unpack_from('<III',d,q+16); nr=struct.unpack_from('<H',d,q+32)[0]; ch=struct.unpack_from('<I',d,q+36)[0]
            if ch&0x20: out[nm(i)]=(d[rp:rp+sz],[(struct.unpack_from('<I',d,rl+10*j)[0],nm(struct.unpack_from('<I',d,rl+10*j+4)[0]),struct.unpack_from('<H',d,rl+10*j+8)[0]) for j in range(nr)])
        i+=1+a
    return out
n=secs(sys.argv[1])
for r in sys.argv[2:]:
    for k,(b,x) in secs(r).items():
        if k not in n: print('  absent',k[:70],len(b)); continue
        B,X=n[k]; f=lambda y:[(o,('$' if s.startswith('$') else s),t) for o,s,t in y]
        if B==b and f(X)==f(x): same=globals().get('same',0)+1; continue
        print('DIFF',k[:70],len(b),len(B),'' if len(B)!=len(b) else 'bytes %d relocs %s'%(sum(p!=q for p,q in zip(B,b)),[(p,q) for p,q in zip(f(X),f(x)) if p!=q][:3]) if B!=b or f(X)!=f(x) else '')
print('same',globals().get('same',0))
