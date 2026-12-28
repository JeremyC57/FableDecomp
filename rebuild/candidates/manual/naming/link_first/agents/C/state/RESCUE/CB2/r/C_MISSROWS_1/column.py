"""column.py : the bytes of a new row for NEW_ROWS.tsv, out of the row's own compiled object. The addresses of the calls and the data come from our tables (rebuild/oracles/self_symbols.tsv, reloc_bindings.tsv
of the tree). This file does not open Fable.exe; the comparison with it is made by raw.py and by the row proof of the kit check, and if that differs the C++ is mended, not this column (main, 2026-12-27)."""
import struct,sys,os,collections
def tables(W):
    t=collections.defaultdict(set)
    for f,s,a in (('self_symbols',1,0),('reloc_bindings',0,1)):
        for l in open(W+'/rebuild/oracles/%s.tsv'%f,encoding='latin-1'):
            q=l.rstrip('\r\n').split('\t')
            if len(q)>1 and q[s][:1] in '?_@' and len(q[a].replace('0x',''))==8:
                try: t[q[s]].add(int(q[a],16))
                except ValueError: pass
    return t
def column(obj,sym,va,t):
    d=open(obj,'rb').read(); ps,nn=struct.unpack_from('<II',d,8); st=ps+18*nn; oh=struct.unpack_from('<H',d,16)[0]
    nm=lambda b:b.rstrip(b'\0').decode('latin-1') if b[:4]!=b'\0\0\0\0' else d[st+struct.unpack_from('<I',b,4)[0]:d.index(b'\0',st+struct.unpack_from('<I',b,4)[0])].decode('latin-1')
    sy={}; i=0
    while i<nn: e=d[ps+18*i:ps+18*i+18]; v,s,ty,c,x=struct.unpack_from('<IhHBB',e,8); sy[i]=(nm(e[:8]),v,s,ty,c); i+=1+x
    H=[y for y in sy.values() if y[0]==sym and y[2]>0]
    if len(H)!=1: sys.exit('%s: %d definitions in %s'%(sym,len(H),obj))
    _,v,s,_,_=H[0]; h=20+oh+40*(s-1); sz,rp,rl,_,nr=struct.unpack_from('<IIIIH',d,h+16); end=min([y[1] for y in sy.values() if y[2]==s and y[3]==0x20 and y[1]>v]+[sz]); b=bytearray(d[rp+v:rp+end])
    while b and b[-1] in (0xcc,0x90): b.pop()
    used=[]
    for k in range(nr):
        o,si,ty=struct.unpack_from('<IIH',d,rl+10*k)
        if not v<=o<v+len(b): continue
        n=sy[si][0]; a=t.get(n,())
        if len(a)!=1: sys.exit('%s: %s has %d addresses in our tables'%(sym,n,len(a)))
        a=next(iter(a)); w=struct.unpack_from('<I',b,o-v)[0]
        if ty==0x14: w=w+a-(va+o-v+4)
        elif ty==6: w=w+a
        else: sys.exit('%s: relocation type %x'%(sym,ty))
        struct.pack_into('<I',b,o-v,w&0xffffffff); used.append((n,a))
    return bytes(b),used
if __name__=='__main__':
    K=os.environ['L']+'/r/C_MISSROWS_1/'; t=tables(sys.argv[1])
    for l in open(K+'newrows.tsv'):
        q=l.rstrip('\n').split('\t'); b,u=column(K+'o/%s.obj'%(q[3] or q[0]),q[6],int(q[0],16),t); print(q[0],len(b),'length as in the row text' if len(b)==int(q[1]) else 'OTHER LENGTH '+q[1],b.hex(),' '.join('%s=%08x'%(n[:40],a) for n,a in u))
