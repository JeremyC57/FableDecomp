"""mutants.py : every wrong body must FAIL the row's test (trial tree root; FABLE_ROOT). The row's source is put into the test text with one change; no tree file is written"""
import os,re,sys,glob,subprocess,tempfile
from pathlib import Path
A=os.environ['FABLE_ROOT']; os.chdir(A); sys.path[:0]=[A+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
e=V.env(); R=[]
def m(a,*L): R.extend((a,x,y) for x,y in L)
I='rebuild/include/libpk/'; c0=open(I+'PKCTRList.h').read(); H=open(I+'PKCTRMorphable.h').read(); X='#include "libpk/PKCTRMorphable.h"'
def base(b): return H.replace('#include "libpk/PKCTRList.h"',c0.replace('~PKCContainer_00c17b70() { }','~PKCContainer_00c17b70() { %s }'%b))
D=(('        delete Implementation;\n',''),('        Implementation = 0;\n',''),('    if (Implementation) {','    if (!Implementation) {'),('        delete Implementation;\n','        ::operator delete(Implementation);\n'),('        delete Implementation;\n','        Implementation->~PKCContainer_00c17b70();\n'))
m('00c17b10',*D); m('00c18a20',*D)
m('00c17b10',('        Implementation = 0;\n','        Implementation = 0;\n        ::operator delete(this);\n')); m('00c18a20',('        Implementation = 0;\n','        Implementation = 0;\n        ::operator delete(this);\n'))
for a in('00c17ad0','00c17af0'): m(a,(X,base('::operator delete(this);')),(X,H.replace('#include "libpk/PKCTRList.h"',c0.replace(' = 0;',' { return 0; }',1).replace('~PKCContainer_00c17b70() { }','~PKCContainer_00c17b70() { ::operator delete(0); ::operator delete(this); }'))))
m('00c17ad0',(X,base('reinterpret_cast<long*>(this)[0] = 0;')),(X,H.replace('#include "libpk/PKCTRList.h"',c0.replace('IsTree() = 0;','IsTree() { return 0; }'))))
m('00c17af0',(X,base('reinterpret_cast<long*>(this)[0] = 0;')))
m('00c185b0',('mode ? (','!mode ? ('),('new PKCTRRedblackTree(0)','new PKCTRRedblackTree((PKCTRAllocator*)4)'),('new PKCTRArray(0)','new PKCTRArray(1)'),('12L','13L'),('if (Implementation == 0)','if (Implementation != 0)'),('            if (g_pfnAssertHook)\n',''),('        CDebugBreak();\n',''),('g_pfnAssertHook(line.m_pchData);',';'),('Error: EMEM','Error'),('(PKCContainer_00c17b70*)new PKCTRArray(0)','(PKCContainer_00c17b70*)new PKCTRRedblackTree(0)'))
bad=0; rows=sys.argv[1:]
def run(a,x,y,k):
    s=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%('00c185b0' if a=='00c185b0' else '00c17b10'))[0]).read(); t=open(glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]).read()
    if x is not None:
        n=s.count(x); code=re.sub(r'//[^\n]*',lambda q:' '*len(q[0]),s); i=code.find(x) if x in code else -1
        if i<0: return 'NOT APPLIED'
        j=i
        s=s[:j]+y+s[j+len(x):]
        if 'SOther' in y: s=s.replace('void CDiskFileWin32::Open(','struct SOther { long type; SOther(CCharString text, long t) : type(t) { static_cast<const char*>(text); } };\nvoid CDiskFileWin32::Open(',1)
    inc=re.search(r'#include "\.\./src/[^"]+"[^\n]*\n',t); t=t.replace(inc[0],s+'\n',1)
    d=Path(tempfile.mkdtemp(dir=os.environ['L']+'/mut4')); (d/'t.cpp').write_text(t); c=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%(d/'t.obj'),str(d/'t.cpp')],e)
    if c.returncode: return 'NOT COMPILED '+' '.join(l for l in (c.stdout+c.stderr).splitlines() if 'error' in l)[:200]
    l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%(d/'t.exe'),str(d/'t.obj')],V.toolset_env(e))
    if l.returncode: return 'NOT LINKED '+l.stdout[:200]
    try: r=subprocess.run([V.WINE,str(d/'t.exe')],capture_output=True,text=True,errors='replace',env=e,timeout=25)
    except subprocess.TimeoutExpired: return 'HANGS'
    return 'PASSED' if r.returncode==0 else 'fails: '+(r.stdout.strip().split('\n')[-1][:110] or 'crash')
os.makedirs(os.environ['L']+'/mut4',exist_ok=True)
for a in dict.fromkeys(x[0] for x in R):
    if rows and a not in rows: continue
    r=run(a,None,None,0); print(a,'unchanged row:',r)
    bad+=r!='PASSED'
for k,(a,x,y) in enumerate(R):
    if rows and a not in rows: continue
    r=run(a,x,y,k); ok=r.startswith('fails') or r=='HANGS'; bad+=not ok; print('ok ' if ok else 'BAD',a,repr(x)[:70],'->',repr(y)[:60],'|',r,flush=True)
print(len(R),'wrong bodies;',bad,'not caught')
