"""cutobj.py OBJ SYMBOL HOMEOBJ OUT : an object with SYMBOL of OBJ and the helpers it reaches there, except what HOMEOBJ (the object that the landed test links) leaves undefined: that stays undefined too, for the test's stand-ins. A helper that OBJ only declares comes from HOMEOBJ.
runtest.py links it with the landed test of the home."""
import sys,struct; from lib7 import *
def cut(obj,sym,home,out):
    Y,sec=parse(obj); D={n:s for n,v,s,c,i in Y if s>0 and v==0 and c in(2,3) and not n.startswith('.')}; HY,_=parse(home); HU={n for n,v,s,c,i in HY if s==0 and c==2}; HD={n:s for n,v,s,c,i in HY if s>0 and v==0 and c in(2,3) and not n.startswith('.')}
    G={n:sec[s] for n,s in D.items()}; G.update({n:_[s] for n,s in HD.items() if n not in D}); D={n:n for n in G}; sec=G
    want=[sym]; i=0
    while i<len(want):
        for o,t,m in sec[D[want[i]]][2]:
            if m in D and m not in HU and m not in want: want.append(m)
        i+=1
    names=list(want)+sorted({m for n in want for o,t,m in sec[D[n]][2] if m not in want}); ix={n:k for k,n in enumerate(names)}
    hdr=20+40*len(want); body=b''; sh=b''
    for n in want:
        nm,b,R,_=sec[D[n]]; p=hdr+len(body); body+=b; rp=hdr+len(body); body+=b''.join(struct.pack('<IIH',o,ix[m],t) for o,t,m in R)
        sh+=struct.pack('<8sIIIIIIHHI',nm.encode()[:8],0,0,len(b),p,rp if R else 0,0,len(R),0,0x60500020 if nm.startswith('.text') else 0xC0300040)
    st=b''; sy=b''
    for k,n in enumerate(names):
        sy+=struct.pack('<IIIhHBB',0,4+len(st),0,k+1 if k<len(want) else 0,0x20,2,0); st+=n.encode('latin1')+b'\0'
    open(out,'wb').write(struct.pack('<HHIIIHH',0x14c,len(want),0,hdr+len(body),len(names),0,0)+sh+body+sy+struct.pack('<I',4+len(st))+st); return want,names[len(want):]
if __name__=='__main__':
    w,u=cut(*sys.argv[1:5]); print(len(w),'functions and data:',[x[:70] for x in w][:40]); print('undefined:',len(u))
