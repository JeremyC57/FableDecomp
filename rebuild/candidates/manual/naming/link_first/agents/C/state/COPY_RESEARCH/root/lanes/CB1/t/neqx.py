# neqx.py OBJDIR ROW...: every function copy in ROW.obj whose name has a home (bind()): bytes with relocated fields masked against Fable.exe at the home, call targets by name; prints the differing ones, used (referenced by code/data of the object) or not
from lib import *
import struct
def read(o):
    d=open(o,'rb').read(); ns,_,sp,n=struct.unpack_from('<HIII',d,2); st=sp+18*n; N={}; Y=[]; J=0
    while J<n:
        r=d[sp+18*J:sp+18*J+18]; N[J]=(d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0'*4 else r[:8].rstrip(b'\0')).decode('latin1'); v,s,ty,c,x=struct.unpack_from('<IhHBB',r,8); Y.append((N[J],v,s,c)); J+=1+x
    S={}
    for i in range(ns):
        q=struct.unpack_from('<8sIIIIIIHHI',d,20+40*i); b=bytearray(d[q[4]:q[4]+q[3]]) if q[4] else bytearray(); S[i+1]=(q[0].rstrip(b'\0').decode(),b,[(struct.unpack_from('<I',d,q[5]+10*j)[0],N[struct.unpack_from('<I',d,q[5]+10*j+4)[0]],struct.unpack_from('<H',d,q[5]+10*j+8)[0]) for j in range(q[7])] if q[5] else [])
    return S,Y
if __name__=='__main__':
    t,u=bind(); D=sys.argv[1]
    for a_,n_ in selfs().items():
        if n_[:1]=='?' and not t.get(n_): t[n_].add(a_)   # homes that only self_symbols.tsv names
    for a in sys.argv[2:]:
        if not os.path.exists(D+"/%s.obj"%a): print(a,"NOOBJ"); continue
        S,Y=read(D+"/%s.obj"%a); eq=0
        for nm,v,s,c in Y:
            if s<=0 or c!=2 or not S[s][0].startswith('.text') or nm.startswith('.text'): continue
            h=sorted(t.get(nm,[]))
            if not h: continue
            b=bytearray(S[s][1][v:]); R=S[s][2]; res=[]
            for hh in h:
                e=bytearray(rd(int(hh,16),len(b))); bb=bytearray(b); bad=''
                for k,sn,ty in R:
                    k-=v; tg=struct.unpack_from('<I',e,k)[0]; tg=(tg+int(hh,16)+k+4)&0xffffffff if ty==20 else tg
                    if sn in t and '%08x'%tg not in t[sn] and ty==20: bad+=' TARGET %s=%08x'%(sn[:40],tg)
                    bb[k:k+4]=e[k:k+4]=b'\0'*4
                res.append('EQ' if bb==e and not bad else ('DIFF at %x'%next((i for i in range(len(b)) if bb[i]!=e[i]),-1))+bad)
            if 'EQ' in res: eq+=1; continue
            usd=[y[0] for y in Y for s2 in [y[2]] if s2>0 and y[3]==2 and s2!=s and S[s2][0][:5] in('.text','.rdat','.data') and any(r[1]==nm or (nm[:4]=='??_G' and r[1]=='??_E'+nm[4:]) for r in S[s2][2])]
            print(a,h,'%d bytes'%len(b),res,'USED by '+', '.join(x[:60] for x in usd[:4]) if usd else 'unused',nm[:150])
        print(a,'equal',eq)
