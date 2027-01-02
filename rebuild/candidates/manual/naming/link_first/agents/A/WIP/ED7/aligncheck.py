"""aligncheck.py DIR NEWLEAF.tsv [thin:parent...] : alignment of the section of each row's own function, DIR/h_<row>.obj (head) against DIR/<row>.obj (new).
Two reasons to print DIFFERS: the new one is not the head's, or the address is not a multiple of the new one. NEWLEAF.tsv: row, leaf. Head leaf: the function of the same size that is EQ is not looked up; every code section of the head object's size is listed."""
import sys,struct
def secs(o):
    b=open(o,'rb').read(); n,=struct.unpack_from('<H',b,2); so,ns=struct.unpack_from('<II',b,8); st=so+18*ns; r={}; i=0
    while i<ns:
        e=b[so+18*i:so+18*i+18]; nm=e[:8].rstrip(b'\0').decode('latin1') if e[:4]!=b'\0'*4 else b[st+struct.unpack_from('<I',e,4)[0]:].split(b'\0')[0].decode(); v,s,t,c,a=struct.unpack_from('<IhHBB',e,8)
        if s>0 and t==0x20:
            h=b[20+40*(s-1):60+40*(s-1)]; r[nm]=(1<<((struct.unpack_from('<I',h,36)[0]>>20&15)-1),struct.unpack_from('<I',h,16)[0],v)
        i+=1+a
    return r
D=sys.argv[1]; P=dict(x.split(':') for x in sys.argv[3:]); bad=0; rows=[l.split() for l in open(sys.argv[2]) if l.strip()]
for a,leaf in rows:
    n=secs('%s/%s.obj'%(D,P.get(a,a))).get(leaf); h=secs('%s/h_%s.obj'%(D,a)); q=sorted({x[0] for x in h.values() if n and x[1]==n[1]}) or sorted({x[0] for x in h.values()})
    ok=n is not None and n[0] in q and int(a,16)%n[0]==0; bad+=not ok; print(a,'new',n and n[0],'head',q,'ok' if ok else 'DIFFERS')
print('alignment: %d rows, %d differ'%(len(rows),bad)); sys.exit(bad>0)
