"""plant.py: writes the planted faults (folders pN) beside this file, from C_GETSUBDEF_1 0072f170 (COPIES_ONLY) and C_NSOUND_1 00c088d0 (NAME_ONLY). Edits objects in place, compiles nothing"""
import os,shutil,struct,glob
S='SCRATCH/';T=S+'swarm/copiesonly_test/';K=S+'lanes/CB3/in/C_GETSUBDEF_1/';B=S+'lanes/CB3/sh2/bo_C_GETSUBDEF_1/'
class O:
    def __init__(s,p):
        d=s.d=bytearray(open(p,'rb').read());s.ns,_,s.sp,s.n=struct.unpack_from('<HIII',d,2);s.st=s.sp+18*s.n;s.Y={};J=0
        while J<s.n:
            q=s.sp+18*J;nm=(d[s.st+struct.unpack_from('<I',d,q+4)[0]:].split(b'\0',1)[0] if d[q:q+4]==b'\0'*4 else bytes(d[q:q+8]).rstrip(b'\0')).decode('latin1');v,sc,ty,cl,x=struct.unpack_from('<IhHBB',d,q+8);s.Y[J]=(nm,v,sc,ty,cl);J+=1+x
    def find(s,n):return max((j for j,y in s.Y.items() if y[0]==n),key=lambda j:s.Y[j][2])
    def sec(s,n):
        k=s.Y[s.find(n)][2];return struct.unpack_from('<8sIIIIIIHHI',s.d,20+40*(k-1))
    def rel(s,n):q=s.sec(n);return [(q[5]+10*i,)+struct.unpack_from('<IIH',s.d,q[5]+10*i) for i in range(q[7])]
def case(name,row,ho,no,hs,ks,obj=None,src=None,cat=None):
    d=T+name+'/';shutil.rmtree(d,ignore_errors=True)
    for x in('h','n','src','head'):os.makedirs(d+x)
    shutil.copy(ho,d+'h/%s.obj'%row);shutil.copy(hs,d+'head/%s.cpp'%row);x=open(ks,newline='').read();open(d+'src/%s.cpp'%row,'w',newline='').write(src(x) if src else x);o=O(no)
    if obj:print(name,obj(o))
    open(d+'n/%s.obj'%row,'wb').write(o.d);open(d+'cat.tsv','w').write('address\tfield\told\tnew\n'+(cat or ''));open(d+'rows.txt','w').write(row+'\n')
R='0072f170';H=glob.glob(S+'wt_cb3_t/rebuild/src/compiled/00/72/*0072f170.cpp')[0];g=lambda n,**k:case(n,R,B+'h/%s.obj'%R,B+'n/%s.obj'%R,H,K+'src/%s.cpp'%R,**k)
import re
OWN=re.search(r'^// Leaf:\s*(\S+)',open(K+'src/%s.cpp'%R).read(),re.M)[1];N=O(B+'n/%s.obj'%R);HO=O(B+'h/%s.obj'%R)
def raw(o,n):q=o.sec(n);return bytes(o.d[q[4]:q[4]+q[3]])
NAMES={y[0] for y in HO.Y.values()}
fn=[y[0] for y in N.Y.values() if y[2]>0 and y[4]==2 and y[3]==32 and y[0]!=OWN]
chg=[n for n in fn if n not in NAMES or HO.Y[HO.find(n)][2]<=0 or raw(HO,n)!=raw(N,n)];same=[n for n in fn if n not in chg];print('changed copies',chg);C=max(chg,key=lambda n:len(raw(N,n)))
def flip(n,at=None):
    def f(o):
        q=o.sec(n);R={i for _,a,_,_ in o.rel(n) for i in range(a,a+4)};a=next(i for i in range(len(raw(o,n))//2,q[3]) if i not in R);o.d[q[4]+a]^=1;return 'byte %x of %s'%(a,n)
    return f
def retarget(n):
    def f(o):
        L=[r for r in o.rel(n) if r[3]==20];r=L[0];old=o.Y[r[2]][0];new=next(x for x in L if o.Y[x[2]][0]!=old);struct.pack_into('<I',o.d,r[0]+4,new[2]);return 'field %x of %s: %s -> %s'%(r[1],n,old,o.Y[new[2]][0])
    return f
def rename(n,to):
    def f(o):
        a=o.st+struct.unpack_from('<I',o.d,o.sp+18*o.find(n)+4)[0];assert len(n)==len(to);o.d[a:a+len(n)]=to.encode();return n+' -> '+to
    return f
def strong(n):
    def f(o):k=o.Y[o.find(n)][2];j=next(j for j,y in o.Y.items() if y[2]==k and y[4]==3);o.d[o.sp+18*(j+1)+14]=1;return 'selection of %s -> no duplicates'%n
    return f
def strdata(o):
    n=next(o.Y[r[2]][0] for c in [OWN]+chg for r in o.rel(c) if o.Y[r[2]][0][:5]=='??_C@');q=o.sec(n);o.d[q[4]]^=1;return 'first byte of '+n
def cls(t):       # the row has no class of its own: HEAD's text gets one, the kit's text the same with another member type of the same size
    def f(x):
        i=x.index('\n',x.rindex('\n#include')+1);return x[:i]+'\nstruct SPlanted { %s A; };'%t+x[i:]
    return f
def newname(old,new):
    def f(o):
        q=o.sp+18*o.find(old);n=struct.unpack_from('<I',o.d,o.st)[0];assert o.st+n==len(o.d);o.d+=new.encode()+b'\0';struct.pack_into('<I',o.d,o.st,n+len(new)+1);struct.pack_into('<II',o.d,q,0,n);return old+' -> '+new
    return f
g('p0_none')
g('p0_crlf dir',src=lambda x:x.replace('\r\n','\n').replace('\n','\r\n'))
g('p1_ownbyte',obj=flip(OWN));g('p1_owntarget',obj=retarget(OWN));g('p2_class',src=cls('int'));open(T+'p2_class/head/%s.cpp'%R,'w').write(cls('long')(open(H).read()));g('p2_class_same',src=cls('long'));open(T+'p2_class_same/head/%s.cpp'%R,'w').write(cls('long')(open(H).read()));g('p3_flag',cat=R+'\tCompilerFlags\t-\t/O2 /Oy /W3 /Ob1\n')
g('p4_copybyte',obj=flip(C));g('p4_nohome',obj=rename(C,C.replace('Def','Dfe',1)));g('p4_copytarget',obj=retarget(next(c for c in chg if len({N.Y[r[2]][0] for r in N.rel(c) if r[3]==20})>1)))
g('p4_strong',obj=strong(C))
try:g('p4_string',obj=strdata)
except StopIteration:print('p4_string: no string in this row')
M=S+'lanes/CD2/n1/';A='00c08940'
case('p5_names_target',A,M+'obj/h/%s.obj'%A,M+'obj/n/%s.obj'%A,M+'head/%s.cpp'%A,M+'src/%s.cpp'%A,obj=lambda o:retarget(re.search(r'^// Leaf:\s*(\S+)',open(M+'src/%s.cpp'%A).read(),re.M)[1])(o))
shutil.copy(S+'lanes/CD2/in/C_NSOUND_1/HAND.tsv',T+'p5_names_target/HAND.tsv')
case('p6_names_all',A,M+'obj/h/%s.obj'%A,M+'obj/n/%s.obj'%A,M+'head/%s.cpp'%A,M+'src/%s.cpp'%A,obj=newname('??0PKCProtectionInstance@@QAE@PAVPKCCriticalSection@@@Z','?DeleteAllBanks@CSoundSystem@@QAEXXZ'))
shutil.copy(S+'lanes/CD2/in/C_NSOUND_1/HAND.tsv',T+'p6_names_all/HAND.tsv')
case('p6_names_unknown',A,M+'obj/h/%s.obj'%A,M+'obj/n/%s.obj'%A,M+'head/%s.cpp'%A,M+'src/%s.cpp'%A,obj=newname('??0PKCProtectionInstance@@QAE@PAVPKCCriticalSection@@@Z','?Nowhere@CSoundSystem@@QAEXXZ'))
shutil.copy(S+'lanes/CD2/in/C_NSOUND_1/HAND.tsv',T+'p6_names_unknown/HAND.tsv')
def eh(o):
    k=next(k for k in range(o.ns) if bytes(o.d[20+40*k:28+40*k])==b'.xdata$x');q=struct.unpack_from('<8sIIIIIIHHI',o.d,20+40*k);o.d[q[4]+8]^=1;return 'byte 8 of the first .xdata$x'
A='00c088d0';case('p7_eh_table',A,M+'obj/h/%s.obj'%A,M+'obj/n/%s.obj'%A,M+'head/%s.cpp'%A,M+'src/%s.cpp'%A,obj=eh)
shutil.copy(S+'lanes/CD2/in/C_NSOUND_1/HAND.tsv',T+'p7_eh_table/HAND.tsv')
# later faults: HEAD's and the kit's text are given, objects are the untouched ones of the base row
def two(name,fh,fk):
    g(name,src=fk);open(T+name+'/head/%s.cpp'%R,'w').write(fh(open(H).read()))
def put(t):
    def f(x):i=x.index('\n',x.rindex('\n#include')+1);return x[:i]+'\n'+t+x[i:]
    return f
C1='struct SPlanted { char A; long B; };'
two('p2_pack',put(C1),put('#pragma pack(1)\n'+C1+'\n#pragma pack()'))
SW='#ifdef FABLE_RETAIL_PLANTED\nstruct SPlanted { long A; };\n#else\nstruct SPlanted { int A; };\n#endif'
two('p2_switch',put(SW),lambda x:'#define FABLE_RETAIL_PLANTED\n'+put(SW)(x))
two('p2_class_to_header',put(C1),put('#include "engine/SPlanted.h"'))
g('p3_no_table');os.unlink(T+'p3_no_table/cat.tsv')
