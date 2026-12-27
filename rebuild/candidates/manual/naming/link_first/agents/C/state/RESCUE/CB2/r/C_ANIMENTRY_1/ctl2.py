# ctl2.py : controls of the twelve tests of mkt12.py: one error in the shared header (first place at or behind line N), the row compiled with it, its test must fail by itself
import sys,os,subprocess,shutil
R=sys.argv[1:]; sys.argv=['x','']; sys.path.insert(0,os.environ['L']+'/r/C_ANIMENTRY_1'); import tri
from pathlib import Path
A=tri.A; tl=tri.tl; V=tl.V; e=V.env(); w=Path(A+'cw'); F='stlport/fable_containers.h'; M='engine/CVectorMap.h'; P='engine/CIVCountedPointer.h'
import re
src0=open(A+'tst.py').read(); g={}; exec(src0[src0.index('def src(a)'):src0.index('def one(a)')],{'A':A,'open':open},g); src=lambda a: SRC(a)
def SRC(a):
    t=open(A+'e/%s.cpp'%a,encoding='latin-1').read(); m=re.search(r'#include "\.\./src/compiled/\S+_([0-9a-f]{8})\.cpp"\n?',t)
    return t.replace(m[0],open(A+'e/%s.cpp'%m[1],encoding='latin-1').read()) if m else t
C=[('005e0e20',P,143,'if (Object) Object->AddRef();',''),('005e0e20',P,143,'Release();',''),
('005e1020',F,915,'b=tmp;','b=a;'),('005e1020',F,915,'a=b;',''),
('005e1740',F,713,'n>0','n>1'),('005e1740',F,713,'return cur;','return first;'),
('005e1820',F,234,'++first)','first+=2)'),('005e1820',F,234,'first!=last','false'),
('005e18b0',F,286,'n>0','n>1'),('005e18b0',F,286,'++result;',''),
('005e2100',F,3087,'comp(*first,pivot)','!comp(pivot,*first)'),('005e2100',F,3087,'iter_swap(first,last);','*first=*last;'),
('005e2e50',F,3133,'__first+1','__first+2'),('005e2e50',F,3133,'__i,typename','__first,typename'),
('005e3b50',F,3243,'>__stl_threshold','>__stl_threshold+2'),('005e3b50',F,3243,'--__depth_limit;',''),('005e3b50',F,3243,'__introsort_loop(__cut,__last,(_Tp*)0,__depth_limit,__comp);',''),('005e3b50',F,3243,'/2','/3'),
('005e32f0',F,1816,'elems_after>n)','elems_after>=n+1000)'),('005e32f0',F,1816,'fill(position,position+n,x_copy);','fill(position,position+n,x);'),('005e32f0',F,1816,'fill(position,old_finish,x_copy);',''),('005e32f0',F,1816,'>=n)','>n)'),
('005e38c0',M,'INS','Dirty=true;',''),('005e38c0',M,'INS','(key,value)','(0,value)'),
('005e36b0',F,'OVF','if(fillLength==1) {_Construct(newFinish,x);++newFinish;}','if(fillLength==1) {++newFinish;}'),('005e36b0',F,1275,'!=','=='),
('005e3c60',F,1430,'_Tp()','*this->_M_start'),('005e3c60',F,1390,'n<size()','n+1<size()')]
n=c=0
for x in C:
    a,h=x[:2]; 
    if R and a not in R: continue
    q=A+'inc/'+h; q=q if os.path.exists(q) else tl.W+'/rebuild/include/'+h; t=open(q,encoding='latin-1').read(); L=t.split('\n')
    if isinstance(x[2],int): i=len('\n'.join(L[:x[2]-1])); old,new=x[3:]
    elif x[2]=='COPY': i=t.index('__declspec(noinline) O __fastcall __copy(I first,I last,O result,const random_access_iterator_tag&,D*)'); old,new=x[3:]
    elif x[2]=='INS': i=t.index('void Insert(const K& key,const V& value) { this->push_back(value_type(key,value))'); old,new=x[3:]
    elif x[2]=='OVF': i=0; old,new=x[3:]
    else: i=0; old,new=x[2:]
    j=t.index(old,i); k=j
    shutil.rmtree(w,ignore_errors=True); (w/'inc'/h).parent.mkdir(parents=True); (w/'inc'/h).write_text(t[:j]+new+t[j+len(old):],encoding='latin-1')
    cpp=w/'u.cpp'; o=w/'u.obj'; tc=w/'t.cpp'; to=w/'t.obj'; exe=w/'x.exe'; cpp.write_text(SRC(a),encoding='latin-1'); I=['-I'+str(w/'inc'),'-I'+A+'inc','-I'+tl.W+'/rebuild/include']
    r=subprocess.run(['timeout','100','python3','-I','tools/decomp_pipeline/linux_lane/lane_tools/c32x/fx/cc.py',str(cpp),str(o)]+tl.flags(a)+(['/Gr'] if a in ('005e1020','005e2100') else [])+I,capture_output=True,text=True)
    n+=1
    if not o.exists(): print('COMPILE',a,x[2:],(r.stdout+r.stderr)[-200:]); continue
    tc.write_text(open(A+'et/%s.cpp'%a).read()); q=V.run_tool(V.VC/'bin'/'cl.exe',['/nologo','/c','/Od','/W3',f'/Fo{to}',str(tc)],V.toolset_env(e))
    V.run_tool(V.VC/'bin'/'link.exe',['/nologo',f'/out:{exe}',str(o),str(to)],V.toolset_env(e))
    if not exe.exists(): print('NO LINK',a,x[2:]); continue
    try: r=subprocess.run([V.WINE,str(exe)],capture_output=True,text=True,errors='replace',env=e,timeout=25); z=(r.returncode,r.stdout.strip()[-70:])
    except subprocess.TimeoutExpired: z=('timeout',)
    c+=z[0]!=0; print('caught' if z[0]!=0 else 'MISSED',a,x[2:],t[:j].count('\n')+1,z,flush=True)
print('CONTROLS',n,'caught',c)
