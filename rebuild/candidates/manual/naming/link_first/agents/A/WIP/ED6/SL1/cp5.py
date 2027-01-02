"""cp5.py : C_SLOT_4, second part"""
import glob,os,re
W=os.environ['W']+'/rebuild/src/compiled/'
def P(a): return glob.glob(W+'*/*/*_%s.cpp'%a)[0]
def R(a): return open(P(a)).read()
def w(a,s): open(P(a),'w',newline='\n').write(s); print(a,len(s))
def sub(s,o,n,c=1):
    assert s.count(o)==c,(o[:60],s.count(o)); return s.replace(o,n)
def cut(s,a,b,n):
    i=s.index(a); j=s.index(b,i); return s[:i]+n+s[j:]
s=R('00555eb0')
s=sub(s,'    CActionParam(long type) : Type(type) {}\n    virtual void v00();\n','    CActionParam(long type) : Type(type) {}\n    virtual ~CActionParam() {}                          // slot 0: the deleting destructor 0x0041C88F\n')
s=sub(s,'CActionParam(3), Value(value) {}\n    virtual void v00();\n','CActionParam(3), Value(value) {}\n    virtual ~CActionParamSLONG() {}                     // slot 0: the deleting destructor 0x0047CEBD\n')
w('00555eb0',s)
s=R('009ecd80'); s=sub(s,'class CConsole { public:\n    virtual void v00();\n','class CConsole { public:\n    virtual ~CConsole();                            // 0x009ECF30 (slot 0 is the deleting destructor 0x009F0040)\n'); w('009ecd80',s)
s=R('0055cfb0')
s=cut(s,'// Layout: the local CDiskFileWin32 view','// Shape: the default','// Layout: the classes of engine/CDiskFileWin32.h and engine/CAFile.h (slots 12 and 13 of 0x0122D06C, IsIOFinished 0x00401650 and GetAlignment\n//   0x00401660, are functions of CAFile).\n')
s=s[:s.index('#include "fable_string.h"')]+'''#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CDISKFILEWIN32
#define FABLE_RETAIL_CDISKFILEWIN32_DEFAULTCTOR
#include "engine/CDiskFileWin32.h"
'''+s[s.index('\nclass CTCPhotojournalCapture {'):]
w('0055cfb0',s)
s=R('00418c3b'); s=sub(s,'    virtual void Write(const void* data, long size);   // slot 0 (0x00418EF7)\n','    virtual bool Write(const void* data, unsigned long size);   // slot 0 (0x00418EF7)\n'); w('00418c3b',s)
s=R('00a3d330'); s=sub(s,'    virtual void Destroy(int flags);\n    virtual void Delete();\n','    virtual ~CIVCountedPointeeBase() { }        // slot 0: the deleting destructor 0x004664E0\n    virtual void Delete() const;                // slot 1: 0x0042D930\n')
s=sub(s,'        virtual void Destroy(int flags);\n','        virtual ~CSharedData();                                        // slot 0: the deleting destructor 0x00A3D440\n'); w('00a3d330',s)
for a in ('00abefa0','00ac6210'):
    s=R(a); s=sub(s,'    virtual void DeleteThis();                               // slot 1 (+4)\n','    virtual void Delete() const;                             // slot 1 (+4) 0x0042D930\n')
    s=re.sub(r'(// Leaf: \?\?1)(CFilenames|CMapFilenames)\n',lambda m:m[1]+{'CFilenames':'CFilenames@C3DMeshMaterial@@UAE@XZ','CMapFilenames':'CMapFilenames@C3DMeshFileEngineMaterialChunk@@UAE@XZ'}[m[2]]+'\n',s); w(a,s)
s=R('00b9c660'); s=sub(s,'    virtual void Delete();                         // slot 1\n','    virtual void Delete() const;                   // slot 1 0x0042D930\n'); w('00b9c660',s)
s=R('00bc5f50'); s=sub(s,'    virtual void OnLastReference();         // slot 1 (+0x04): called when IVRefCount drops to zero\n','    virtual void Delete() const;            // slot 1 (+0x04) 0x0042D930: called when IVRefCount drops to zero\n'); s=sub(s,'            OnLastReference();\n','            Delete();\n')
s=sub(s,'// Leaf: ??1CEngineInternalPrimitiveChanger\n','// Leaf: ??1CEngineInternalPrimitiveChanger@@UAE@XZ\n'); w('00bc5f50',s)
s=R('00d2c530'); s=sub(s,' virtual void Validate()const; //1 7E72C0\n','protected: virtual void Validate()const; //1 7E72C0\npublic:\n'); w('00d2c530',s)
s=R('00aa7510'); s=sub(s,'    virtual void VSlot0();\n','    virtual ~CChunkedFileLoader();              // slot 0 is the deleting destructor 0x00AA8D10\n'); w('00aa7510',s)
s=R('00b493c0'); s=sub(s,'        virtual void Render();                         // the class is polymorphic (vtable 0x012A2120)\n','        virtual void Delete();                         // slot 0 of 0x012A2120: 0x00B49A70\n'); w('00b493c0',s)
s=R('00bca4d0'); s=sub(s,'    virtual long GetTotalBytesAllocated() const;        // vtable 0x012A69EC\n',''); s=sub(s,'''        // vtable 0x012A69DC (three slots)''','''        // slot 0: 0x00BCA100, in the base table 0x012A69DC and in 0x012A69EC'''); w('00bca4d0',s)
