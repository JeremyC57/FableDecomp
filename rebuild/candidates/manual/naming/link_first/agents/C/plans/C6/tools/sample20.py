"""sample20.py : 20 random listed copies; retail bytes at the home, the home object and the copy side by side (for the check by hand)."""
import sys,os,random;sys.path.insert(0,os.path.dirname(os.path.abspath(__file__)))
from rig import *
import capstone
EXE=open(os.environ['FABLE_EXE'],'rb').read(); md=capstone.Cs(capstone.CS_ARCH_X86,capstone.CS_MODE_32)
CLS={}
for l in open(ME+'/tmp/clusters.tsv').read().splitlines(): k,n,a,h=l.split('\t'); CLS[(n,a)]=k
FL={}
for l in open(ME+'/tmp/flagtest.tsv').read().splitlines():
    q=l.split('\t'); FL[(q[0],q[2])]=q[3:]
L=[l.split('\t') for l in open(ME+'/tmp/copies.tsv').read().splitlines()[1:]]
random.seed(20261223); S20=random.sample([q for q in L if q[3]!='EQ'],20)
dis=lambda b,a:[(i.address-a,i.mnemonic+' '+i.op_str) for i in md.disasm(bytes(b),a)]
for q in S20:
    n,h,a=q[:3]; H=funcs(opath(h))[n];C=funcs(opath(a))[n]; va=int(h,16); r=bytearray(EXE[va-0x400000:va-0x400000+H.n])
    rr=bytearray(r)
    for x in H.rel: rr[x[0]:x[0]+4]=b'\0\0\0\0'
    same=bytes(rr)==H.masked
    dh=dis(H.masked,0);dc=dis(C.masked,0); i=0
    while i<min(len(dh),len(dc)) and dh[i][1]==dc[i][1]: i+=1
    print('\n##',n[:95],h,'<-',a,'home=retail',same,'len',H.n,C.n,q[3],'|',CLS.get((n,a),'FLAGS '+str(FL.get((n,a)))[:80])[:110])
    if q[3]=='NAMES':
        for x,y in zip(H.rel,C.rel):
            if x!=y:
                w=struct.unpack_from('<I',r,x[0])[0]; print('   +%x retail %08x home %s copy %s'%(x[0],(w+va+x[0]+4)&0xffffffff if x[1]==20 else w,x[2][:60],y[2][:60]))
    else: print('   first diff at',i,'home:',' ; '.join(t for _,t in dh[i:i+5]),'\n        copy:',' ; '.join(t for _,t in dc[i:i+5]))
