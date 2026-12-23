"""mutants.py : every wrong body must FAIL the row's test (trial tree root; FABLE_ROOT). The row's source is put into the test text with one change; no tree file is written"""
import os,re,sys,glob,subprocess,tempfile
from pathlib import Path
A=os.environ['FABLE_ROOT']; os.chdir(A); sys.path[:0]=[A+'/tools/decomp_pipeline']; a_=sys.argv; sys.argv=['x']; import verify_and_land as V; sys.argv=a_
e=V.env(); R=[]
def m(a,*L): R.extend((a,x,y) for x,y in L)
m('009944a0',('    File = &file;\n',''),('    BufferSize = bufferSize;\n',''),('new unsigned char[bufferSize]','new unsigned char[bufferSize + 1]'),('    BufferDataSize = 0;\n',''),('    DataStartFilePtr = 0;\n',''),('    FileSize = file.GetPosition();\n    FilePos = FileSize;','    FileSize = file.GetPosition();\n    FilePos = file.GetPosition();'),('    FilePos = FileSize;\n',''),('file.GetPosition()','file.GetLength()'),('    : NewLine("\\r\\n")','    : NewLine("\\n")'))
m('00994510',('FilePos;','FileSize;'))
m('00994870',('size > bufferSize','size >= bufferSize'),('offset + size > bufferSize','offset + size >= bufferSize'),('FilePos < DataStartFilePtr || ',''),(' || offset > BufferDataSize',''),('offset + size > bufferSize || ',''),('        Flush();\n        File->SetPosition(FilePos);','        File->SetPosition(FilePos);'),('        File->SetPosition(FilePos);\n',''),('        File->SetPosition(FileSize);\n',''),('data, size, 0)','data, size, (CASuspendableProcess*)1)'),('        if (FileSize < FilePos)\n            FileSize = FilePos;\n',''),('        if (FileSize < FilePos)\n','') ,('        Flush();\n        offset = FilePos - DataStartFilePtr;','        Flush();'),('    if (BufferDataSize < offset + size)\n',''),('    if (FileSize < FilePos)\n        FileSize = FilePos;\n}','}'),('    if (FileSize < FilePos)\n        FileSize = FilePos;\n}','    FileSize = FilePos;\n}'),('Buffer + offset, data','Buffer, data'))
m('00995fb0',('if (size > 0)','if (size > 1)'),('if (size > 0)','if (size != 0)'),('compressedSize == -1','compressedSize < 0'),('compressedSize = ReadSLONG();',';'),('compressedSize > 0','compressedSize >= 0'),('written = size','written = size - 3'),('size - 3))','size))'),('data + size - 3, 3','data + size - 3, 2'),('Read(data, size)','Read(data, size - 1)'),('compressedSize, (unsigned char*)data','compressedSize - 1, (unsigned char*)data'),('&written, 0);','&written, data);'),('CAFile::DoErrorCallback();',';'),('ReadSWORD()','ReadUWORD()'))
m('00994d20',('Read(&c, 2)','Read(&c, 1)'),('c == 0','c == 65'),('text += c;',';'),('if (c == 0)\n            break;\n        text += c;','text += c;\n        if (c == 0)\n            break;'))
m('00994a40',('endOfStream = false','endOfStream = true'),('dest, size','dest, size - 1'),('!= (unsigned long)size','== (unsigned long)size'),('!= (unsigned long)size','> (unsigned long)size'),('CAFile::DoErrorCallback();',';'),('unsigned long)size)','unsigned long)size + 1)'))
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
