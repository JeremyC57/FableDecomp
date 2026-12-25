# varuse.py: for each exit row of C_ATEXIT_1: variable address (mov ecx, imm), every place in .text of Fable.exe that holds it, and the catalog row there
import sys,os,re,struct,bisect; sys.path.insert(0,os.environ['L']+'/t')
from lib import *
P=open(os.environ['L']+'/k/C_ATEXIT_1.patch').read(); pr={}
for m in re.finditer(r'^diff --git a/\S+src/compiled\S+_([0-9a-f]{8})\.cpp.*?(?=^diff|\Z)',P,re.M|re.S):
    i=re.search(r'^\+#include "\S+_([0-9a-f]{8})\.cpp"',m[0],re.M); pr[m[1]]=i[1]
d=open(os.environ['FABLE_EXE'],'rb').read(); pe=struct.unpack_from('<I',d,60)[0]; n=struct.unpack_from('<H',d,pe+6)[0]; so=pe+24+struct.unpack_from('<H',d,pe+20)[0]
S_=[struct.unpack_from('<8sIIII',d,so+40*i) for i in range(n)]
def off(va):
    for s in S_:
        if s[2]<=va-0x400000<s[2]+s[3]: return va-0x400000-s[2]+s[4]
C=sorted(int(a,16) for a in cat()); 
t=[s for s in S_ if s[0].startswith(b'.text')][0]; code=d[t[4]:t[4]+t[3]]; base=0x400000+t[2]
for e,i in sorted(pr.items()):
    b=d[off(int(e,16)):][:10]; assert b[0]==0xb9; v=struct.unpack_from('<I',b,1)[0]; out=[]
    for m in re.finditer(re.escape(struct.pack('<I',v)),code):
        a=base+m.start(); r='%08x'%C[bisect.bisect_right(C,a)-1]
        if r not in(e,i): out.append((r,a-int(r,16)))
    print(e,i,'%08x'%v,' '.join('%s+%x'%x for x in out) or '-')
