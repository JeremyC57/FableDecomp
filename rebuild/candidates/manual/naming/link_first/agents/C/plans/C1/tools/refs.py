"""refs.py VARIANT ADDR SYMBOL: who in the object refers to SYMBOL (function or data), one line per referrer; follows referrers that are themselves COMDATs, to the row's own function."""
import sys; sys.path.insert(0,__file__.rsplit('/',1)[0])
from rig import *
def allrefs(p):
    out=subprocess.run(['objdump','-r',p],capture_output=True,text=True).stdout
    syms=subprocess.run(['objdump','-t',p],capture_output=True,text=True).stdout
    b=open(p,'rb').read(); ns,_,ps,n=struct.unpack_from('<HIII',b,2); st=ps+18*n
    nm=lambda x: b[st+struct.unpack('<I',x[4:])[0]:].split(b'\0',1)[0].decode('latin1') if x[:4]==b'\0\0\0\0' else x.rstrip(b'\0').decode('latin1')
    N={};own={};i=0
    while i<n:
        o=ps+18*i;v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8);m=nm(b[o:o+8]);N[i]=(m,s,c)
        if s>0 and c in(2,3) and not m.startswith('.') : own.setdefault(s,m if not a else m)
        elif s>0 and c==3: own.setdefault(-s,m)
        i+=1+a
    R={}
    for s in range(1,ns+1):
        h=20+40*(s-1);rl,_,nr=struct.unpack_from('<IIH',b,h+24);sn=b[h:h+8].rstrip(b'\0').decode('latin1')
        for k in range(nr):
            a,si,ty=struct.unpack_from('<IIH',b,rl+10*k); R.setdefault(N[si][0],set()).add(own.get(s,'')+' ['+sn+']')
    # weak externals: ??_E -> ??_G
    i=0
    while i<n:
        o=ps+18*i;v,s,t,c,a=struct.unpack_from('<IhHBB',b,o+8)
        if c==105: ti=struct.unpack_from('<I',b,o+18)[0]; R.setdefault(N[ti][0],set()).add(N[i][0]+' [weak]')
        i+=1+a
    return R
if __name__=='__main__':
    R=allrefs(opath(sys.argv[2],sys.argv[1])); seen=set(); 
    def go(s,d):
        for x in sorted(R.get(s,())):
            if 'debug' in x: continue
            print('  '*d+x[:140])
            y=x.rsplit(' [',1)[0]
            if y not in seen and d<6: seen.add(y); go(y,d+1)
    print(sys.argv[3]); go(sys.argv[3],1)
