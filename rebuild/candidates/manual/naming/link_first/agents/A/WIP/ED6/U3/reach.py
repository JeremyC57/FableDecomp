"""reach.py DIR : for each differing copy of DIR/own.txt: can a strong (external, not pick-any) function or any data of the object reach it? All sections, all relocations."""
import struct,sys,os
def obj(p):
    b=open(p,'rb').read(); m,n,_,sp,ns,oh,_=struct.unpack_from('<HHIIIHH',b,0); st=sp+18*ns
    nm=lambda r:(b[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0\0\0\0' else r[:8].rstrip(b'\0')).decode('latin1')
    sec=[]; 
    for i in range(n):
        h=b[20+oh+40*i:60+oh+40*i]; f=struct.unpack_from('<IIIIIIHHI',h,8); sec.append([h[:8].rstrip(b'\0').decode('latin1'),f[4],f[6],f[8]])
    sy={}; i=0; defs={}; sel={}
    while i<ns:
        r=b[sp+18*i:sp+18*i+18]; v,s,t,c,a=struct.unpack_from('<IhHBB',r,8); k=nm(r); sy[i]=(k,s,c)
        if c==3 and a and v==0 and s>0 and s not in sel: sel[s]=(b[sp+18*i+18+14],struct.unpack_from('<H',b,sp+18*i+18+12)[0])
        elif s>0 and c in(2,3): defs.setdefault(k,s)
        i+=1+a
    R={}
    for i,(x,rp,nr,ch) in enumerate(sec,1):
        q=[struct.unpack_from('<IIH',b,rp+10*j)[1] for j in range(nr)]; R[i]=set((sy[y][1] if sy[y][1]>0 else 0) for y in q if y in sy)-{0}
    return sec,defs,sel,R
if __name__=='__main__':
    D=sys.argv[1]
    for l in open(D+'/own.txt'):
        f=l.split()
        if len(f)<6 or f[1] not in('copy','strong') or ('DIFFERS' not in l and len(sys.argv)<3): continue
        k=f[-1]; sec,defs,sel,R=obj('%s/on/obj/%s.obj'%(D,f[0]))
        root=[i for i,s in enumerate(sec,1) if (not s[3]&0x1000 or sel.get(i,(0,0))[0]==1) and not s[0].startswith(('.debug','.drectve'))]; seen=set(root); w=list(root)   # /Gy: a strong function is a COMDAT of selection 1
        while w:
            z=w.pop()
            for y in R[z]|{i for i,v in sel.items() if v[0]==5 and v[1]==z}:
                if y not in seen: seen.add(y); w.append(y)
        by=[n for n,s in defs.items() if n!=k and defs.get(k) in R[s]]
        print(f[0],f[4],f[2],'REACHED' if defs.get(k) in seen else 'not reached','| referred to by',len(by),[x[:60] for x in by[:2]],'' if k in defs else 'NO DEF')
