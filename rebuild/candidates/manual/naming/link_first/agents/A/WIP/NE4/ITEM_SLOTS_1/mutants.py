"""mutants.py : every wrong body must FAIL the row's test (trial tree root; FABLE_ROOT). The row's source is put into the test text with one change; no tree file is written"""
import os,re,sys,glob,subprocess,tempfile
from pathlib import Path
A=os.environ['FABLE_ROOT']; os.chdir(A); sys.path[:0]=[A+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
e=V.env(); R=[]
def m(a,*L): R.extend((a,x,y) for x,y in L)
sys.path.insert(0,os.environ['KEEP']+'/ITEM_SLOTS_1'); from spec import C,R as SLOT
KD={c[0]:c[4] for c in C}
for a,(c,s) in sorted(SLOT.items()):
    k=KD[c]; key='m_key' if k==1 else 'm_hash'
    if s in(0,1): m(a,('&'+key,'&m_table'),('return &'+key,'return *(void**)&'+key))
    elif s==2: m(a,('return m_name','return reinterpret_cast<const CString&>(m_table)'),('return m_name','return **reinterpret_cast<const CString**>(&m_table)'))
    elif s==3: m(a,('GetTable()->Validate();','GetTable();'),('GetTable()->Validate();','GetTable()->Validate(); GetTable()->Validate();'),('GetTable()->Validate();',''),('GetTable()->Validate();','GetTable()->GetRowCount();'))
    elif s==4: m(a,('return %d'%k,'return %d'%(k%3+1)),('return %d'%k,'return reinterpret_cast<const unsigned long*>(this)[1]'))
    elif s==5: m(a,('return &m_table','return 0'),('return &m_table','return reinterpret_cast<CItemTable*>(this)'))
    else:
        f,o=('Add','Remove') if s==6 else ('Remove','Add'); q='dispatcher->'+('' if k==1 else 'm_names.')+f+'(this);'; z='dispatcher->'+('m_names.' if k==1 else '')+f+'(this);'
        m(a,(q,q.replace(f,o)),(q,z),(q,''),(q,q+' '+q),(q,q.replace('(this)','(reinterpret_cast<CItem*>(dispatcher))')))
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
