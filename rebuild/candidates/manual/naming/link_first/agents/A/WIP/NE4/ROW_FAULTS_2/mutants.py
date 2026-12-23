"""mutants.py : every wrong body must FAIL the row's test (trial tree root; FABLE_ROOT). The row's source is put into the test text with one change; no tree file is written"""
import os,re,sys,glob,subprocess,tempfile
from pathlib import Path
A=os.environ['FABLE_ROOT']; os.chdir(A); sys.path[:0]=[A+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
e=V.env(); R=[]
def m(a,*L): R.extend((a,x,y) for x,y in L)
m('005da680',('thing == 0','thing != 0 && false'),('if (thing->IsDead()) return;',''),('if (thing->IsDead())','if (!thing->IsDead())'),('0x8','0x4'),('0x8','0xff'),('    if (!(thing->GetTypeFlags() & 0x8)) return;\n',''),('++NumThingsKilled','--NumThingsKilled'),('++NumThingsKilled','++TimeWielded'),('++NumThingsKilled','NumThingsKilled = 1'))
m('009e90c0',('position > Length','position >= Length'),('position > Length','position > Position'),('BAD_SEEK','BAD_PATH'),('throw CBBBFileException(message, CBBBFileException::BAD_SEEK)','throw 11'),('        throw CBBBFileException(message, CBBBFileException::BAD_SEEK);\n',''),('"Cannot seek past end of file"','"Cannot seek"'),('"", -1','"", 0'),('Position = position','Length = position'))
m('00a5b020',('position > PDiskFile','position >= PDiskFile'),('BAD_SEEK','BAD_PATH'),('throw CBBBFileException(message, CBBBFileException::BAD_SEEK)','throw 11'),('        throw CBBBFileException(message, CBBBFileException::BAD_SEEK);\n',''),('"Cannot seek past end of file"','"Cannot seek"'),('    Position = position','    BufferStartPosition = position'))
m('00a5b370',('destination == 0','false'),('BAD_PARAMETERS','GENERIC'),('END_OF_FILE','BAD_SEEK'),('"Null dst parameter"','"Null"'),('"Cannot read past end of file"','"Cannot read"'),('throw CBBBFileException(message, CBBBFileException::BAD_PARAMETERS)','throw 1'),('throw CBBBFileException(message, CBBBFileException::END_OF_FILE)','throw 3'),('Position + size > ','Position + size >= '),('Position + size > ','size > '),('if (size == 0)\n        return;',''),('BufferValid = true','BufferValid = false'),('++Position','Position += 2'),('-PDiskFile->GetPosition() + PDiskFile->GetLength()','PDiskFile->GetLength()'),('PDiskFile->GetLength() - PDiskFile->GetPosition()','PDiskFile->GetLength()'),('a < b ? a : b','a < b ? b : a'),('*out++','*out'))
m('00a44740',('unused, timesliceLength)\n{','timesliceLength, unused)\n{'),('CreateMicroThread(MicrothreadEntry, this)','CreateMicroThread(MicrothreadEntry, 0)'),('CreateMicroThread(MicrothreadEntry, this)','CreateMicroThread(0, this)'),('PMicrothread == 0','false'),('throw CGenericException("Failed to create fibre")','throw 1'),('"Failed to create fibre"','"Failed"'),('g_NumMicrothreads + 1','g_NumMicrothreads + 2'))
m('00a447d0',('    if (PMicrothread)\n',''),('        DeleteMicroThread(PMicrothread);\n','        ;\n'),('CreateMicroThread(MicrothreadEntry, this)','CreateMicroThread(MicrothreadEntry, 0)'),('StopRunning = false','Running = false'),('PMicrothread == 0','false'),('throw CGenericException("Failed to create Microthread")','throw 1'),('"Failed to create Microthread"','"Failed"'))
m('00c0e0f0',('"m_pchData != NULL\\n"','"Null object pointer"'),('"m_pchData != NULL\\n"','"m_pchData != NULL"'),('            if (g_pfnAssertHook)\n',''),('            CDebugBreak();\n',''),('nCount < 0','nCount < -5'),('nCount = 0;','nCount = 1;'),('nCount >= GetData()','nCount > GetData()'),('GetData()->nDataLength - nCount','0'),('nDataLength - nCount, 0)','nDataLength - nCount, 1)'))
m('00c48860',('"the queue is out of step with the mailbox handler"','"MESSAGE TEXT"'),('63L','64L'),('    m_semaphore.Wait();\n',''),('Count() > 0','Count() > 1'),('Count() > 0','Count() < 1'),('        CDebugBreak();\n',''),('            if (g_pfnLogSink_0143bb2c)\n',''),('<< "\\n"',''),('(PKCCriticalSection*)this','0'),('m_pQueue->Pop()','(m_pQueue->Slot4(), m_pQueue->Pop())'))
m('00c064d0',('76, 66','201, 196'),('76, 66','66, 76'),('16, 76','17, 76'),('258, 0, 0','257, 0, 0'),('258, 0, 0','258, 1, 0'),('8193, 12289, 16385, 24577','8193, 12289, 16385, 24576'))
m('0055ad30',('StateBeforeRightClicked','StateBeforeLeftClicked'),('UI_EVENT_RIGHT_MOUSE_RELEASE','UI_EVENT_LEFT_MOUSE_RELEASE'),('    ChangeState(StateBeforeRightClicked);\n',''),('    IgnoreEvent(UI_EVENT_RIGHT_MOUSE_RELEASE);\n',''))
m('0055af30',('    CHoverable::OnDeactivate();\n',''),('    WasLeftClicked = false;\n',''),('    WasRightClicked = false;\n',''),('WasRightClicked = false','WasHovered = false'),('    IgnoreEvent(UI_EVENT_LEFT_MOUSE_RELEASE);\n',''),('    IgnoreEvent(UI_EVENT_RIGHT_MOUSE_RELEASE);\n',''))
bad=0; rows=sys.argv[1:]
def run(a,x,y,k):
    s=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read(); t=open(glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]).read()
    if x is not None:
        n=s.count(x); code=re.sub(r'//[^\n]*',lambda q:' '*len(q[0]),s); i=code.find(x) if x in code else -1
        if i<0: return 'NOT APPLIED'
        j=i
        s=s[:j]+y+s[j+len(x):]
        if 'SOther' in y: s=s.replace('void CDiskFileWin32::Open(','struct SOther { long type; SOther(CCharString text, long t) : type(t) { static_cast<const char*>(text); } };\nvoid CDiskFileWin32::Open(',1)
    inc=re.search(r'#include "\.\./src/[^"]+"[^\n]*\n',t); t=t.replace(inc[0],s+'\n',1)
    d=Path(tempfile.mkdtemp(dir=os.environ['L']+'/mut2')); (d/'t.cpp').write_text(t); c=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%(d/'t.obj'),str(d/'t.cpp')],e)
    if c.returncode: return 'NOT COMPILED '+' '.join(l for l in (c.stdout+c.stderr).splitlines() if 'error' in l)[:200]
    l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%(d/'t.exe'),str(d/'t.obj')],V.toolset_env(e))
    if l.returncode: return 'NOT LINKED '+l.stdout[:200]
    try: r=subprocess.run([V.WINE,str(d/'t.exe')],capture_output=True,text=True,errors='replace',env=e,timeout=25)
    except subprocess.TimeoutExpired: return 'HANGS'
    return 'PASSED' if r.returncode==0 else 'fails: '+(r.stdout.strip().split('\n')[-1][:110] or 'crash')
os.makedirs(os.environ['L']+'/mut2',exist_ok=True)
for a in dict.fromkeys(x[0] for x in R):
    if rows and a not in rows: continue
    r=run(a,None,None,0); print(a,'unchanged row:',r)
    bad+=r!='PASSED'
for k,(a,x,y) in enumerate(R):
    if rows and a not in rows: continue
    r=run(a,x,y,k); ok=r.startswith('fails') or r=='HANGS'; bad+=not ok; print('ok ' if ok else 'BAD',a,repr(x)[:70],'->',repr(y)[:60],'|',r,flush=True)
print(len(R),'wrong bodies;',bad,'not caught')
