"""mutants.py : every wrong body must FAIL the row's test (trial tree root; FABLE_ROOT). The row's source is put into the test text with one change; no tree file is written"""
import os,re,sys,glob,subprocess,tempfile
from pathlib import Path
A=os.environ['FABLE_ROOT']; os.chdir(A); sys.path[:0]=[A+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
e=V.env(); R=[]
def m(a,*L): R.extend((a,x,y) for x,y in L)
m('00c102b0',('    ForEach(&keyed);\n',''),('    m_names.ForEach(&hashed);\n',''),('    ForEach(&keyed);','    m_names.ForEach(&keyed);'),('m_names.ForEach(&hashed)','ForEach(&hashed)'),('CValidateKeyedItems keyed;','CValidateHashedItems keyed;'),('CValidateHashedItems hashed;','CValidateKeyedItems hashed;'),('    m_names.ForEach(&hashed);','    m_names.ForEach(&keyed);'),('m_names.ForEach(&hashed)','m_names.Remove(reinterpret_cast<CItem*>(&hashed))'))
for a in ('00c10790','00c107c0'): m(a,('->Validate();','->GetKeyType();'),('->Validate();','->GetTable();'),('    reinterpret_cast<CItem*>(item)->Validate();\n',''),('->Validate();','->Validate(); reinterpret_cast<CItem*>(item)->Validate();'),('reinterpret_cast<CItem*>(item)','reinterpret_cast<CItem*>(this)'))
bad=0; rows=sys.argv[1:]
def run(a,x,y,k):
    s=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%('00993b50' if a=='009944a0' else a))[0]).read(); t=open(glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]).read()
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
