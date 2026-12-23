import glob
def row(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1,(a,g); return g[0]
def edit(p,*L):
    t=open(p).read()
    for a,b in L: assert t.count(a)==1,(p,a[:60],t.count(a)); t=t.replace(a,b)
    open(p,'w').write(t)

edit('rebuild/include/engine/CBufferedFileDataOutputStream.h',('class CBufferedFileDataOutputStream : public CDataOutputStream {\npublic:\n','''class CBufferedFileDataOutputStream : public CDataOutputStream {
public:
#ifdef FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_CTOR
    // Opt-in (kit NE3_STREAM_UNIT_1, the lib_data_stream unit): Ego_r.pdb / FableWin.pdb ??0CBufferedFileDataOutputStream@@QAE@AAVCAFile@@J@Z and
    // ??1CBufferedFileDataOutputStream@@UAE@XZ. Declarations only.
    CBufferedFileDataOutputStream(CAFile& file, long bufferSize);         // 0x009944A0
    virtual ~CBufferedFileDataOutputStream();                             // 0x009947A0
#endif
'''))
edit(row('00993b50'),('#include "engine/CMemoryDataOutputStream.h"\n','''#include "engine/CMemoryDataOutputStream.h"
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_VIRTUAL_MODEL
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_CTOR
#include "engine/CBufferedFileDataOutputStream.h"
#include "engine/CAFile.h"
'''),('void __cdecl operator delete[](void* block);                  // MSVCR71 import thunk 0x00BFEB1C (the lane <new> lacks it)\n','''void __cdecl operator delete[](void* block);                  // MSVCR71 import thunk 0x00BFEB1C (the lane <new> lacks it)
void* __cdecl operator new[](unsigned int size);              // MSVCR71 import thunk 0x00BFEB22
'''),('// 0x00995DC0: the two scalars are stored before the vtable store;','''// 0x009944A0: CDataOutputStream() inlined, the own vtable 0x0129A710, then the members in declaration order. File and BufferSize are stored
//   before the allocation; the position of the file (CAFile::GetPosition, virtual slot 7) is asked once.
CBufferedFileDataOutputStream::CBufferedFileDataOutputStream(CAFile& file, long bufferSize)
{
    File = &file;
    BufferSize = bufferSize;
    Buffer = new unsigned char[bufferSize];
    BufferDataSize = 0;
    DataStartFilePtr = 0;
    FileSize = file.GetPosition();
    FilePos = FileSize;
}

// 0x00995DC0: the two scalars are stored before the vtable store;'''))
edit(row('00993b50'),('//     proc 87  CCompressedMemoryDataInputStream::CCompressedMemoryDataInputStream()   0x00995DC0','//     proc 47  CBufferedFileDataOutputStream::CBufferedFileDataOutputStream(CAFile&, long)   0x009944A0 (90 B: CDataOutputStream() inlined)\n//     proc 87  CCompressedMemoryDataInputStream::CCompressedMemoryDataInputStream()   0x00995DC0'),
 ('bodies of five more thin rows:','bodies of six more thin rows:'),('??_GCMemoryDataOutputStream@@UAEPAXI@Z 0x009973C0 (68 B), each\n//   with the destructor above inlined.','??_GCMemoryDataOutputStream@@UAEPAXI@Z 0x009973C0 (68 B), each\n//   with the destructor above inlined; and ??_GCBufferedFileDataOutputStream@@UAEPAXI@Z 0x009971E0 (30 B), which calls ~CBufferedFileDataOutputStream 0x009947A0.'))
U='#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"\n'
open(row('009944a0'),'w').write('''// CBufferedFileDataOutputStream::CBufferedFileDataOutputStream(CAFile& file, long bufferSize) -- the stream base with its line end, the file, a fresh buffer, positions from the file's own position
// Leaf: ??0CBufferedFileDataOutputStream@@QAE@AAVCAFile@@J@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x009944A0, length 90 bytes (+ int3 padding).
// Identity: Ego_r.pdb and FableWin.pdb ??0CBufferedFileDataOutputStream@@QAE@AAVCAFile@@J@Z, lib_data_stream.obj Release proc 47 (92 bytes) / Debug proc 83.
// Callees: CBaseClassNonCopyable() 0x0099A2F0, CCharString(const char*, long) 0x0099EBF0 for the line end NewLine at +0x04 (the text at 0x012397F8 is
//   CR LF, length -1), operator new[] 0x00BFEB22, CAFile::GetPosition (virtual slot 7, +0x1c) on the file.
// Vtables: 0x0129A6E0 CDataOutputStream (base, stored before NewLine is built), 0x0129A710 CBufferedFileDataOutputStream.
// TU: Option S thin row of 0x00993B50 CDataInputStream::CDataInputStream(const unsigned char*, long, long), the lib_data_stream unit, which defines it
//   out of line as proc 47 (engine/CBufferedFileDataOutputStream.h FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_CTOR). Kit NE3_STREAM_UNIT_1 moved the
//   body from a row-local model into the unit. Included below with no code of its own.
'''+U)
open(row('009971e0'),'w').write('''// CBufferedFileDataOutputStream::`scalar deleting destructor'(unsigned int flags) -- run the destructor, then free the object when bit 0 of flags is set
// Leaf: ??_GCBufferedFileDataOutputStream@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009971E0, 30 bytes, thiscall, `ret 4`; slot 0 of vtable 0x0129A710.
// Identity: Ego_r.pdb and FableWin.pdb, lib_data_stream.obj Release proc 118 (30 bytes) / Debug proc 84.
// Callees: CBufferedFileDataOutputStream::~CBufferedFileDataOutputStream 0x009947A0 (??1CBufferedFileDataOutputStream@@UAE@XZ), operator delete 0x00BFE9BC.
// TU: Option S thin row of 0x00993B50, the lib_data_stream unit, which emits it pick-any through the vtable that the constructor 0x009944A0 stores. Kit
//   NE3_STREAM_UNIT_1 retires the empty stand-in constructor that emitted the table here. Included below with no code of its own.
'''+U)
# the two slots of the class table 0x0129A710 whose rows had stand-in names
edit('rebuild/include/engine/CBufferedFileDataOutputStream.h',('    virtual ~CBufferedFileDataOutputStream();                             // 0x009947A0\n#endif\n','''    virtual ~CBufferedFileDataOutputStream();                             // 0x009947A0
#endif
#ifdef FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_FLUSH
    void Flush();                                                         // 0x00994520 ?Flush@CBufferedFileDataOutputStream@@QAEXXZ (both PDBs)
#endif
'''))
open(row('00994510'),'w').write('''// CBufferedFileDataOutputStream::GetPosition() const -- the stream's position in the file
// Leaf: ?GetPosition@CBufferedFileDataOutputStream@@UBEKXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00994510, 4 bytes; slot 2 of vtable 0x0129A710, its only reference.
// Identity: Ego_r.pdb and FableWin.pdb, lib_data_stream.obj Release proc 49 (4 bytes) / Debug proc 87. On the shared class (kit NE3_STREAM_UNIT_1), as
//   SetPosition 0x00994500; was a free function on a byte pointer.
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_VIRTUAL_MODEL
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#include "engine/CBufferedFileDataOutputStream.h"

unsigned long CBufferedFileDataOutputStream::GetPosition() const
{
    return FilePos;
}
''')
p=row('00994870'); t=open(p).read(); i=t.index('#include <string.h>'); j=t.index('void CBufferedFileDataOutputStream_Methods::Write(')
t=t[:i]+'''#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CAFILE
#define FABLE_RETAIL_CAFILE_NOVTABLE
#define FABLE_RETAIL_CDATAOUTPUTSTREAM
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_VIRTUAL_MODEL
#define FABLE_RETAIL_CBUFFEREDFILEDATAOUTPUTSTREAM_FLUSH
#include <string.h>
#include "engine/CBufferedFileDataOutputStream.h"
#include "engine/CAFile.h"

'''+t[j:].replace('CBufferedFileDataOutputStream_Methods::','CBufferedFileDataOutputStream::').replace('FlushBuffer();','Flush();').replace('File->Seek(','File->SetPosition(')
t=t.replace('// Leaf: Write\n','// Leaf: ?Write@CBufferedFileDataOutputStream@@UAEXPBXJ@Z\n')
a='// Callees: FlushBuffer @ 0x00994520 (thiscall, this already in ecx); CAFile virtuals Write (slot 4, `data, size, 0`)\n//          and Seek (slot 5).\n'; assert t.count(a)==1
t=t.replace(a,'''// Identity: Ego_r.pdb and FableWin.pdb, lib_data_stream.obj Release proc 62 / Debug proc 89; slot 4 of vtable 0x0129A710, its only reference.
// Callees: Flush 0x00994520 (thiscall, this already in ecx); CAFile::Write (slot 4, no process) and CAFile::SetPosition (slot 5).
''')
open(p,'w').write(t)
