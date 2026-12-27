"""undef.py OBJ: undefined external symbols, demangled"""
import struct,sys,subprocess
f=open(sys.argv[1],'rb').read(); _,_,ps,n=struct.unpack_from('<HIII',f,2); st=ps+18*n; i=0; o=[]
while i<n:
    r=f[ps+18*i:ps+18*i+18]; v,sec,ty,cl,na=struct.unpack_from('<IhHBB',r,8)
    nm=r[:8].rstrip(b'\0') if r[:4]!=b'\0\0\0\0' else f[st+struct.unpack_from('<I',r,4)[0]:].split(b'\0',1)[0]
    if sec==0 and cl==2 and v==0: o.append(nm.decode())
    i+=1+na
for s in o: print(subprocess.run(['llvm-undname',s],capture_output=True,text=True).stdout.strip().split('\n')[-1][:230])
