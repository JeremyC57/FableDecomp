"""dz.py ROW HOME OFF [N] : disassembly of the copy round an offset"""
import sys,os; S=os.environ['S']; sys.argv,A=['x','0','zz'],sys.argv[1:]
src=open(S+'/keep/ED6/U3/objmut.py').read(); exec(src[:src.index("random.seed(11)")].replace("P=[p for p in P","P=[] and [p for p in P"))
a,h,o=A[0],A[1],int(A[2],16); n=int(A[3]) if len(A)>3 else 6; b=open(st+'on/obj/%s.obj'%a,'rb').read(); at,sz,R=sect(b,SY[a,h]); L=list(md.disasm(bytes(b[at:at+sz]),0)); k=next(i for i,x in enumerate(L) if x.address>=o)
print('==',a,h,A[2]); [print('  >' if i==k else '   ','%x'%x.address,x.mnemonic,x.op_str) for i,x in list(enumerate(L))[max(0,k-n):k+n+1]]
