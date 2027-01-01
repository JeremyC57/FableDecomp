"""names.py HEADOBJDIR NEWOBJDIR OUT : symbols of each row's own function before (C++) and after (C): its own name, and the names it refers to; and the public names the callers in the tree use"""
import sys,os; K=os.path.dirname(os.path.abspath(__file__)); A=sys.argv[1:]; sys.argv=sys.argv[:1]; sys.path.insert(0,os.environ['KEEP']); from lib7 import *; import struct
def rel(p,leaf):
    b=open(p,'rb').read(); ns,_,sp,nsy=struct.unpack_from('<HIII',b,2); st=sp+18*nsy
    nm=lambda r: b[r:r+8].rstrip(b'\0').decode() if b[r:r+4]!=b'\0\0\0\0' else b[st+struct.unpack_from('<I',b,r+4)[0]:].split(b'\0',1)[0].decode()
    S={};i=0
    while i<nsy: r=sp+18*i; v,s,t,c,a=struct.unpack_from('<IhHBB',b,r+8); S[i]=(nm(r),v,s,c); i+=1+a
    x=[q for q in S.values() if q[0]==leaf and q[2]>0]
    if not x: return None
    h=20+40*(x[0][2]-1); rr=struct.unpack_from('<I',b,h+24)[0]; nr=struct.unpack_from('<H',b,h+32)[0]; return sorted({S[struct.unpack_from('<I',b,rr+10*k+4)[0]][0] for k in range(nr)})
O=[]; bad=0
for a in open(K+'/rows').read().split():
    src=subprocess.run(['git','show','HEAD:rebuild/src/compiled/'+C()[a]['Source']],cwd=W,capture_output=True).stdout.decode(); leaf=re.search(r'^// Leaf: (\S+)',src,re.M).group(1)
    h=[p for p in A[0].split(',') for p in [p.replace('@',a)] if os.path.exists(p)][0]; x,y=rel(h,leaf),rel(A[1]+'/%s.obj'%a,leaf); f=lambda z:[re.sub(r'^\$L\d+$','$L (label)',q) for q in z or []]; s=sorted(set(f(x)))==sorted(set(f(y))) and x is not None; bad+=not s
    O.append('%s\t%s\t%s\t%s'%(a,leaf,'same' if s else 'DIFFERENT',' '.join(sorted(set(f(y))))+('' if s else '   HEAD: '+' '.join(sorted(set(f(x)))))))
open(A[2],'w').write('row\tname of the function, before and after\tnames it refers to\tthe names\n'+'\n'.join(O)+'\n'); print(open(A[2]).read(),'different:',bad)
