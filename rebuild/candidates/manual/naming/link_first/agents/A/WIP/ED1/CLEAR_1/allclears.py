"""allclears.py : for every _M_erase called by a row of the kit: ALL functions in Fable.exe with the 51-byte (speed) or 41-byte (size) clear() shape over it, with the name each has at HEAD and in the kit"""
import os,re,sys,struct
sys.argv=['x']; exec(open(os.environ['KEEP']+'/twins.py').read())
import glob,collections
L_=os.environ['L']; T_=L_+'/tree6/rebuild/src/compiled/'; new={}
for f in glob.glob(T_+'*/*/*.cpp'): new[int(f[-12:-4],16)]=re.search(r'// Leaf: (\S+)',open(f,errors='replace').read())[1]
f51=body(0x0047c880,51); f41=body(0x0043027a,41)
def sh(a):
    for L,(b0,t0) in((51,f51),(41,f41)):
        b,t=body(a,L)
        if b==b0 and len(t)==1: return L,t[0][1]
S_={}
for a in new:
    s=sh(a)
    if s: S_.setdefault(s[1],set())
for e in S_:
    for c in C[e]:
        for i0 in (f51[1][0][0],f41[1][0][0]):
            x=sh(c-i0)
            if x and x[1]==e: S_[e].add((c-i0,x[0]))
sn=lambda n:(re.match(r'\?clear@\?\$(\w+)@',n) or [0,n[:28]])[1]
for e,v in sorted(S_.items()):
    l=sorted(v); print('%08x'%e,'|',' '.join('%08x(%d)%s%s'%(a,z,sn(new.get(a,nm(a))),'' if a in new else '[HEAD]') for a,z in l),'' if len(l)==2 else '<-- %d'%len(l))
