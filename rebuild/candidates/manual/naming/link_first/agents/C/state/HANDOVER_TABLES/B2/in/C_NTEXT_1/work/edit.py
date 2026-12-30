"""edit.py: lanes/CD2/in/C_NTEXT_1 from the accepted input (lane 3, left as it is) plus what was decided afterwards. Everything else stays letter for letter"""
import os,shutil,hashlib,glob,re
S='SCRATCH/'; L=S+'lanes/CD2/'; X=L+'nt1/'; A=S+'lanes/CB3/aside_in_C_NTEXT_1/'; I=L+'in/C_NTEXT_1/'; T=X+'ov/t/'
rd=lambda p:open(p,encoding='utf-8',newline='').read()
def w(p,t): open(p,'w',encoding='utf-8',newline='').write(t)
for d in('src','tests','hdr'): shutil.rmtree(I+d,1)
for d in('src','tests'): shutil.copytree(A+d,I+d)
shutil.copytree(X+'hdr_laid',I+'hdr')
for f in sorted(os.listdir(A)):
    if os.path.isfile(A+f) and f not in('BINDINGS_FOR_A.tsv','hand_fix.py'): shutil.copy(A+f,I)
for f in('BINDINGS_FOR_A.tsv','hand_fix.py'):
    if os.path.exists(I+f): os.remove(I+f)
def ed(p,*r):
    t=rd(p)
    for a,b in r: assert t.count(a)==1,(p,a,t.count(a)); t=t.replace(a,b)
    w(p,t)
g=lambda l:(l,'#ifdef _MSC_VER\n'+l+'\n#endif')   # new pragmas guarded (rule of 29 Dec 19:07)
ed(I+'src/004d4033.cpp',g('#pragma optimize("", on)')); ed(I+'src/0057a5a5.cpp',g('#pragma optimize("s", on)')); ed(I+'src/005ba81b.cpp',('#pragma optimize("y", off)\n',''))   # 005ba81b: the same object code without it
t=rd(I+'src/004aa610.cpp').split('\n'); t.insert(1,'// Flags: /Gr'); w(I+'src/004aa610.cpp','\n'.join(t))   # HEAD's line, lost in the prepared text; the catalog has /Gr
# inline controls: the one that is not needed goes, the others get their line with what was measured
F='#define FABLE_RETAIL_STLP_UNINIT_%s_FORCEINLINE\n'; ed(I+'src/004e8bff.cpp',(F%'FILL_N',''))
def ib(a,l): t=rd(I+'src/%s.cpp'%a).split('\n'); k=[i for i,x in enumerate(t) if x.startswith('// Leaf:')]; assert len(k)==1; t.insert(k[0]+1,'// Inline-budget: '+l); w(I+'src/%s.cpp'%a,'\n'.join(t))
for a in('0046b30c','0046c5f8'): ib(a,'__uninitialized_copy and __uninitialized_fill_n are __forceinline (switches of the shared header) -- Fable.exe has both expanded at every site; with plain inline the size unit calls them: 198 bytes without the first switch, 221 without the second, 232 in Fable.exe.')
ib('0046bd11','__uninitialized_fill_n is __forceinline (switch of the shared header) -- Fable.exe has it expanded; with plain inline the size unit calls it: 19 bytes instead of 32.')
ib('00479c94','__uninitialized_fill_n is __forceinline (switch of the shared header) -- Fable.exe has it expanded; with plain inline the size unit calls it: 19 bytes instead of 38.')
# needless: a cast and a variable that only held the address of the emitting helper
ed(I+'src/00a5b260.cpp',('static_cast<const char*>(message)','message')); ed(I+'src/0048bc40.cpp',('TScanTest (*const s_emit)() = GetScanTest;\n',''))
shutil.copy(X+'own/DIFFCOPY_OK.txt',I)   # the 80 old copies outside that step 6b lists
w(I+'BINDINGS_FOR_A.tsv','\n'.join(l for l in rd(A+'BINDINGS_FOR_A.tsv').split('\n') if l.startswith(('file\t','rebuild/oracles/data_vas.tsv')))+'\n')   # the other two lines are the kit's own table changes
rows=rd(I+'rows.txt').split(); w(I+'MODEL.tsv','row\n'+'\n'.join(rows)+'\n')
n=lambda p:open(p,'rb').read().replace(b'\r\n',b'\n'); h=lambda p:hashlib.sha1(open(p,'rb').read()).hexdigest(); out=[]; B=[]
for f in sorted(os.listdir(I+'hdr')):
    p=T+'rebuild/include/engine/'+f
    if os.path.exists(p): B.append('/rebuild/include/engine/%s\t%s'%(f,h(p))); assert n(p)!=n(I+'hdr/'+f),f
for r in rows:
    s=glob.glob(T+'rebuild/src/compiled/%s/%s/*_%s.cpp'%(r[:2],r[2:4],r)); q=glob.glob(T+'rebuild/tests/%s/%s/*_%s_test.cpp'%(r[:2],r[2:4],r)); assert len(s)==1 and len(q)==1,(r,s,q); B.append(r+'\t'+h(s[0]))
    for d,z in(('src',s[0]),('tests',q[0])):
        f=I+d+'/%s.cpp'%r
        if os.path.exists(f) and n(f)==n(z): os.remove(f); out.append(d+' '+r)
        elif not os.path.exists(f): print('no file in the accepted input',d,r)
w(I+'BASE.tsv','\n'.join(B)+'\n'); print(len(rows),'rows; out, equal to HEAD:',len(out),out,'src',len(os.listdir(I+'src')),'tests',len(os.listdir(I+'tests')))
