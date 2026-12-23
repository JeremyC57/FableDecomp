"""mutants.py : every wrong body must FAIL the row's test (trial tree root; FABLE_ROOT). The row's source is put into the test text with one change; no tree file is written"""
import os,re,sys,glob,subprocess,tempfile
from pathlib import Path
A=os.environ['FABLE_ROOT']; os.chdir(A); sys.path[:0]=[A+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
e=V.env(); R=[]
def m(a,*L): R.extend((a,x,y) for x,y in L)
m('005da680',('thing == 0','thing != 0 && false'),('if (thing->IsDead()) return;',''),('if (thing->IsDead())','if (!thing->IsDead())'),('0x8','0x4'),('0x8','0xff'),('    if (!(thing->GetTypeFlags() & 0x8)) return;\n',''),('++NumThingsKilled','--NumThingsKilled'),('++NumThingsKilled','++TimeWielded'),('++NumThingsKilled','NumThingsKilled = 1'))
m('009944a0',('"\\r\\n"','"CBufferedFileDataOutputStream"'),('"\\r\\n"','"\\n"'),('"\\r\\n"','"\\r\\n", 2'),('File = &file','File = 0'),('BufferSize = bufferSize','BufferSize = 0'),('char[bufferSize]','char[bufferSize + 1]'),('BufferDataSize = 0','BufferDataSize = 1'),('DataStartFilePtr = 0','DataStartFilePtr = file.GetPosition()'),('file.GetPosition()','file.GetLength()'),('FilePos = FileSize','FilePos = 0'),('FilePos = FileSize','FilePos = file.GetPosition()'))
m('00cb09a0',('"AMUnblock"','"AXWaitDispatchingMessages"'),('"AMUnblock"','"AMUnblocK"'),('? 2 : 1','? 1 : 1'),('hObjects, FALSE, 0)','hObjects, TRUE, 0)'),('dwTimeOut > 10','dwTimeOut > 100'),('dwTimeOut = 10','dwTimeOut = 20'),('QS_SENDMESSAGE + QS_POSTMESSAGE)','QS_SENDMESSAGE)'),('hwnd == NULL ? QS_SENDMESSAGE :','hwnd != NULL ? QS_SENDMESSAGE :'),('uMsg, uMsg, PM_REMOVE','uMsg, uMsg, PM_NOREMOVE'),('DispatchMessage(&msg);',';'),('bPeeked = 1','bPeeked = 0'),('        SetThreadPriority(GetCurrentThread(), dwThreadPriority);\n',''),('GetQueueStatus(QS_POSTMESSAGE)) & QS_POSTMESSAGE','GetQueueStatus(QS_POSTMESSAGE)) & 1'),('if (uMsgId == 0)','if (true)'),('uMsgId, uMsgId, PM_REMOVE','uMsgId, uMsgId, PM_NOREMOVE'),('PostThreadMessage(GetCurrentThreadId(), uMsgId','PostThreadMessage(GetCurrentThreadId(), 0'),('            PostThreadMessage(GetCurrentThreadId(), uMsgId, 0, 0);\n',''),('dwTimeOut != dwWait','true'))
m('0099a6a0',('flags & 2','flags & 1'),('0x08000000','0x04000000'),('    Pathname = pathname;\n',''),('    WinFileHandle = 0;\n',''),('GetLength() <= 0','GetLength() < 0'),('BAD_PARAMETERS','FILE_NOT_FOUND'),('FILE_NOT_FOUND','BAD_PARAMETERS'),('throw CBBBFileException(message, CBBBFileException::FILE_NOT_FOUND)','throw SOther(message, 2)'),('throw CBBBFileException(message, CBBBFileException::BAD_PARAMETERS)','throw SOther(message, 1)'),
 ('0x80000000, 1, 0, 3','0x80000000, 0, 0, 3'),('0xC0000000, 1, 0, 3','0xC0000000, 1, 0, 4'),('0xC0000000, 0, 0, 4','0xC0000000, 0, 0, 2'),('0xC0000000, 0, 0, 2','0xC0000000, 0, 0, 4'),('        CAFile::CreateDirectoryForFile(fullPath);\n',''),('"Bad filename "','"Bad filename"'),('"Cannot open file \'"','"Cannot open \'"'),('GFIntToCharString(accessType)','GFIntToCharString(flags)'),('") - "','")"'),('Length = GetFileSize(handle, 0)','Length = 0'),('SetFilePointer(handle, 0, 0, 0);',''),('SetFilePointer(handle, 0, 0, 1);',''),('SetFilePointer(handle, 0, 0, 1);','SetFilePointer(handle, 0, 0, 2);'),('Position = 0','Position = 1'),('Opened = true','Opened = false'),('WinFileHandle = handle','WinFileHandle = 0'))
bad=0; rows=sys.argv[1:]
def run(a,x,y,k):
    s=open(glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a)[0]).read(); t=open(glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a)[0]).read()
    if x is not None:
        n=s.count(x); code=re.sub(r'//[^\n]*',lambda q:' '*len(q[0]),s); i=code.find(x) if x in code else -1
        if i<0: return 'NOT APPLIED'
        j=i
        s=s[:j]+y+s[j+len(x):]
        if 'SOther' in y: s=s.replace('void CDiskFileWin32::Open(','struct SOther { long type; SOther(CCharString text, long t) : type(t) { static_cast<const char*>(text); } };\nvoid CDiskFileWin32::Open(',1)
    inc=re.search(r'#include "\.\./src/[^"]+"\n',t); t=t.replace(inc[0],s+'\n',1)
    d=Path(tempfile.mkdtemp(dir=os.environ['L']+'/mut1')); (d/'t.cpp').write_text(t); c=V.cl(['/nologo','/c','/Od','/W3','/Fo%s'%(d/'t.obj'),str(d/'t.cpp')],e)
    if c.returncode: return 'NOT COMPILED '+' '.join(l for l in (c.stdout+c.stderr).splitlines() if 'error' in l)[:200]
    l=V.run_tool(V.VC/'bin'/'link.exe',['/nologo','/out:%s'%(d/'t.exe'),str(d/'t.obj')],V.toolset_env(e))
    if l.returncode: return 'NOT LINKED '+l.stdout[:200]
    try: r=subprocess.run([V.WINE,str(d/'t.exe')],capture_output=True,text=True,errors='replace',env=e,timeout=25)
    except subprocess.TimeoutExpired: return 'HANGS'
    return 'PASSED' if r.returncode==0 else 'fails: '+(r.stdout.strip().split('\n')[-1][:110] or 'crash')
os.makedirs(os.environ['L']+'/mut1',exist_ok=True)
for a in dict.fromkeys(x[0] for x in R):
    if rows and a not in rows: continue
    r=run(a,None,None,0); print(a,'unchanged row:',r)
    bad+=r!='PASSED'
for k,(a,x,y) in enumerate(R):
    if rows and a not in rows: continue
    r=run(a,x,y,k); ok=r.startswith('fails') or r=='HANGS'; bad+=not ok; print('ok ' if ok else 'BAD',a,repr(x)[:70],'->',repr(y)[:60],'|',r,flush=True)
print(len(R),'wrong bodies;',bad,'not caught')
