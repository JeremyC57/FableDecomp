# atcmp.py: compile every $L/atx row, compare _$E2 with Fable.exe, take the static's symbol; append KIT/HAND lines of C_ATEXIT_1
import sys,os,struct,re; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
import subprocess
rows=open(L+'/r_AT25.txt').read().split(); H=[];KT=[]
for a in rows:
    o=L+'/atx/%s.obj'%a; k,m=cc(os.path.relpath(L+'/atx/%s.cpp'%a,W),o,flags(a))
    if k: print(a,'CC',m[-300:]); continue
    d=open(o,'rb').read(); ns=struct.unpack_from('<H',d,2)[0]; sp,n=struct.unpack_from('<II',d,8); st=sp+18*n; i=0; S={}
    while i<n:
        r=d[sp+18*i:sp+18*i+18]; nm=(d[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0] if r[:4]==b'\0'*4 else r[:8].rstrip(b'\0')).decode('latin1'); v,sec,t,c,x=struct.unpack_from('<IhHBB',r,8); S[i]=(nm,v,sec); i+=1+x
    e=[x for x in S.values() if x[0]=='_$E2'][0]; q=struct.unpack_from('<8sIIIIIIHHI',d,20+40*(e[2]-1)); b=d[q[4]:q[4]+q[3]]
    R=[(struct.unpack_from('<IIH',d,q[5]+10*j)[0],S[struct.unpack_from('<IIH',d,q[5]+10*j)[1]][0]) for j in range(q[7])]
    t=open(L+'/atx/%s.cpp'%a).read(); w=bytes.fromhex(re.search(r'10 bytes: ([0-9a-f ]{29})',t)[1]); ok=len(b)==10 and b[0]==w[0] and b[5]==w[5] and [x[0] for x in R]==[1,6]
    obj='%08x'%struct.unpack_from('<I',w,1)[0]; sy=R[0][1]
    print(a,'EQUAL' if ok else 'DIFF',obj,R)
    if '--write' in sys.argv:
        old=head(src(a)); g=re.search(r'g_AutoTinyThunkObject_\w+',old)[0]
        H+=['%s\t?GlobalMethodTailThunk_%s@@YIXXZ\t_$E2\t%s'%(a,a,a),'%s\t?Invoke@AutoTinyThunkTarget@@QAEXXZ\t??1CCharString@@QAE@XZ\t0099eae0'%a,'%s\t?%s@@3UAutoTinyThunkTarget@@A\t%s\t%s'%(a,g,sy,obj)]
        KT+=['%s\tC_ATEXIT_1\trespell\tself\thand_port\t_$E2\t%s\t'%(a,a),'%s\tC_ATEXIT_1\trespell\tcallee\thand_port\t%s\t%s\t'%(obj,sy,a)]
if H:
    D=L+'/k/C_ATEXIT_1/'
    h=open(D+'HAND.tsv').read().rstrip('\n')+'\n'; open(D+'HAND.tsv','w').write(h+'\n'.join(H)+'\n')
    k=open(D+'KIT.tsv').read().rstrip('\n').split('\n'); k=[re.sub(r'\t([0-9a-f,]+)\t$',lambda m:'\t'+m[1]+','+','.join(rows)+'\t',l) if l.startswith('0099eae0') else l for l in k]
    open(D+'KIT.tsv','w').write('\n'.join(k+KT)+'\n')
