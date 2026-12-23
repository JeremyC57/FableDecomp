"""mutants.py : every wrong body must FAIL the row's test (trial tree root; FABLE_ROOT). The row's source is put into the test text with one change; no tree file is written"""
import os,re,sys,glob,subprocess,tempfile
from pathlib import Path
A=os.environ['FABLE_ROOT']; os.chdir(A); sys.path[:0]=[A+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
e=V.env(); R=[]
def m(a,*L): R.extend((a,x,y) for x,y in L)
m('00c18a40',('return 0;','return 1;'),('return 0;','PAllocator = 0; return 0;')); m('00c18a50',('return 1;','return 0;'),('return 1;','Root = 0; return 1;'))
m('00c18a60',('{\n}','{\n    Root = 0;\n}'),('{\n}','{\n    *(long*)comparator = 0;\n}')); m('00c18a70',('{\n}','{\n    LastFound = (PKCTRRedblackNode*)count;\n}'))
m('00c32130',('return 1;','return 0;'),('return 1;','Count = 0; return 1;')); m('00c32140',('return 0;','return 1;'),('return 0;','Count = 0; return 0;'))
m('00c32150',('{\n}','{\n    Entries = 0;\n}'),('{\n}','{\n    *(long*)comparator = 0;\n}')); m('00c325e0',('return Count;','return Capacity;'),('return Count;','return Count++;'))
m('00c32b80',('<= Capacity','<= Count'),('<= Capacity','< Capacity'),('(unsigned long)count <= Capacity','count <= (long)Capacity'),('count - Capacity','count'),('count - Capacity','count - Count'),('        return;\n','        ;\n'))
m('00c32ba0',('    Reserve(capacity);\n',''),('Reserve(capacity)','Reserve(0)'),('Entries(0), ',''),('Capacity(0), ',''),(', Count(0)',''),('    Reserve(capacity);\n','    Reserve(capacity);\n    Capacity = 0;\n'))
m('00c194f0',('PAllocator(allocator)','PAllocator(0)'),('Root(&Sentinel)','Root(0)'),(', LastFound(0)',''),('if (allocator == 0)','if (allocator != 0)'),('        PAllocator = POwnedAllocator;\n',''),('35L','36L'),('            CDebugBreak();\n',''),('    Sentinel.Right = &Sentinel;\n',''),('    Sentinel.Left = &Sentinel;\n',''),('Sentinel.Parent = 0','Sentinel.Parent = &Sentinel'),('Sentinel.Colour = 0','Sentinel.Colour = 1'),('Sentinel.Key = 0','Sentinel.Key = this'),('POwnedAllocator(0), ','POwnedAllocator(allocator), '))
for a in('00c32bf0','00c32f10'): m(a,('        operator delete(Entries);\n',''),('        Entries = 0;\n',''),('if (Entries)','if (!Entries)'),('        Entries = 0;\n','        Entries = 0;\n        operator delete(this);\n'))
m('00c32bf0',('if (Count)','if (Capacity)'),('if (Count)','if (!Count)'),('59L','60L'),('        CDebugBreak();\n',''),('still has items','has items'))
bad=0; rows=sys.argv[1:]
def run(a,x,y,k):
    s=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%('00c32bf0' if a=='00c32f10' else a))[0]).read(); t=open(glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]).read()
    if x is not None:
        n=s.count(x); code=re.sub(r'//[^\n]*',lambda q:' '*len(q[0]),s); i=code.find(x) if x in code else -1
        if i<0: return 'NOT APPLIED'
        j=i
        s=s[:j]+y+s[j+len(x):]
        if 'SOther' in y: s=s.replace('void CDiskFileWin32::Open(','struct SOther { long type; SOther(CCharString text, long t) : type(t) { static_cast<const char*>(text); } };\nvoid CDiskFileWin32::Open(',1)
    inc=re.search(r'#include "\.\./src/[^"]+"[^\n]*\n',t); t=t.replace(inc[0],s+'\n',1)
    d=Path(tempfile.mkdtemp(dir=os.environ['L']+'/mut5')); (d/'t.cpp').write_text(t); c=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%(d/'t.obj'),str(d/'t.cpp')],e)
    if c.returncode: return 'NOT COMPILED '+' '.join(l for l in (c.stdout+c.stderr).splitlines() if 'error' in l)[:200]
    l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%(d/'t.exe'),str(d/'t.obj')],V.toolset_env(e))
    if l.returncode: return 'NOT LINKED '+l.stdout[:200]
    try: r=subprocess.run([V.WINE,str(d/'t.exe')],capture_output=True,text=True,errors='replace',env=e,timeout=25)
    except subprocess.TimeoutExpired: return 'HANGS'
    return 'PASSED' if r.returncode==0 else 'fails: '+(r.stdout.strip().split('\n')[-1][:110] or 'crash')
os.makedirs(os.environ['L']+'/mut5',exist_ok=True)
for a in dict.fromkeys(x[0] for x in R):
    if rows and a not in rows: continue
    r=run(a,None,None,0); print(a,'unchanged row:',r)
    bad+=r!='PASSED'
for k,(a,x,y) in enumerate(R):
    if rows and a not in rows: continue
    r=run(a,x,y,k); ok=r.startswith('fails') or r=='HANGS'; bad+=not ok; print('ok ' if ok else 'BAD',a,repr(x)[:70],'->',repr(y)[:60],'|',r,flush=True)
print(len(R),'wrong bodies;',bad,'not caught')
