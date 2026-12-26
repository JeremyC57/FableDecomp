import os
CTORS=not os.path.exists('/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_STREAMTAB_1/no_ctors')   # main, 2026-12-26: file no_ctors = 00994930 00995ee0 00995f50 leave the kit
import re,subprocess
S='/tmp/claude-0/s/912842151751/scratchpad/'; K='C_STREAMTAB_1'; R=S+'lanes/CB2/r/%s/'%K; W=S+'wt_cb2_h/'
def head(a):
    f=[l for l in subprocess.run(['git','-C',W,'ls-files','rebuild/src/compiled/%s/%s'%(a[:2],a[2:4])],capture_output=True,text=True).stdout.split() if l.endswith(a+'.cpp')][0]
    return f,open(W+f).read()
w=lambda a,t: open(R+'e/%s.cpp'%a,'w').write(t)
D=lambda s: ''.join('#define FABLE_RETAIL_%s\n'%x for x in s.split())
def rep(t,a,b):
    assert t.count(a)==1,(a,t.count(a)); return t.replace(a,b)
f,t=head('00993b50')
t=rep(t,'#include "engine/CCompressorZlib.h"\n',D('CDATAINPUTSTREAM_OPENSTREAM CCOMPRESSEDMEMORYDATAINPUTSTREAM_OPENMEMORYSOURCE CCOMPRESSORZLIB_STREAM_INPUT CMEMORYDATAINPUTSTREAM CMEMORYDATAINPUTSTREAM_CHARSTRING CMEMORYDATAINPUTSTREAM_OPENSTRINGSOURCE WAD_ADD_FILE_PASS24 CFILEDATAINPUTSTREAM FILE_DATA_OUTPUT_STREAM')+'#include "engine/CCompressorZlib.h"\n')
t=rep(t,'#include "engine/CMemoryDataOutputStream.h"\n','#include "engine/CMemoryDataOutputStream.h"\n#include "engine/CMemoryDataInputStream.h"\n#include "engine/CFileDataInputStream.h"\n#include "engine/CFileDataOutputStream.h"\n')
a='// 0x00993E00 (proc 14):'
t=rep(t,a,'''// proc 11: expanded at every call, Fable.exe keeps no copy.
inline void CDataInputStream::OpenStream(const unsigned char* source, long size, long chunk_bytes_remaining)
{
    StreamPos = 0;
    SourceChunkStreamPos = 0;
    CurrentSourcePtr = source;
    StreamSize = size;
    SourceChunkBytesRemaining = chunk_bytes_remaining;
}

'''+a)
a='// 0x009944A0: CDataOutputStream() inlined'
t=rep(t,a,'''// 0x00994400 (proc 41): CDataOutputStream() inlined.
CFileDataOutputStream::CFileDataOutputStream(CAFile& file)
    : File(&file)
{
}

// 0x00994430 (proc 42)
CFileDataOutputStream::~CFileDataOutputStream()
{
}

'''+a)
a='// 0x00995DC0: the two scalars'
t=rep(t,a,'''// 0x00994570 (proc 51)
void CMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long size)
{
    OpenStream(static_cast<const unsigned char*>(source), size, size);
    StreamSource = static_cast<const unsigned char*>(source);
}

// 0x00994700 (proc 58): the buffer is filled at the first read; the stream starts at the position of the file.
CFileDataInputStream::CFileDataInputStream(CAFile& file, unsigned long bufferSize)
    : File(&file)
{
    if (bufferSize > 0) {
        Buffer = new unsigned char[bufferSize];
        BufferSize = bufferSize;
        OpenStream(Buffer, file.GetLength(), 0);
        SetPosition(file.GetPosition());
    }
}

// 0x00994780 (proc 59)
CFileDataInputStream::~CFileDataInputStream()
{
    Close();
}

// 0x00994930 (proc 63)
CMemoryDataInputStream::CMemoryDataInputStream(const void* source, unsigned long size)
    : CDataInputStream(static_cast<const unsigned char*>(source), size, size), StreamSource(static_cast<const unsigned char*>(source))
{
}

// 0x00994B40 (proc 69)
unsigned long CMemoryDataOutputStream::GetLength() const
{
    return Data.size();
}

'''+a)
a='// 0x00996AF0 (proc 92)'
t=rep(t,a,'''// proc 89: expanded in 0x00995F50, Fable.exe keeps no copy.
inline void CMemoryDataInputStream::OpenStringSource(const CCharString& text)
{
    OpenMemorySource(text.GetAsCharArray(), text.GetLength());
}

// 0x00995F50 (proc 90)
CMemoryDataInputStream::CMemoryDataInputStream(const CCharString& text)
{
    OpenStringSource(text);
}

'''+a)
a='// 0x00996BE0 (proc 111)'
t=rep(t,a,'''// 0x00995EE0 (proc 97)
CMemoryDataInputStream::CMemoryDataInputStream(const CMemoryDataOutputStream& stream)
    : CDataInputStream(static_cast<const unsigned char*>(stream.PeekData()), stream.GetLength(), stream.GetLength()),
      StreamSource(static_cast<const unsigned char*>(stream.PeekData()))
{
}

// 0x00996990 (proc 98)
CCompressedMemoryDataInputStream::CCompressedMemoryDataInputStream(const void* source, unsigned long source_size, long buffer_size)
{
    Compressor.reset(new CCompressorZlib);
    Compressor->SetStreamInput(source, source_size);
    Buffer = new unsigned char[buffer_size];
    BufferSize = buffer_size;
    OpenStream(0, -1, 0);
}

// 0x00996A40 (proc 99)
void CCompressedMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long source_size, long buffer_size)
{
    if (!Compressor.get())
        Compressor.reset(new CCompressorZlib);
    if (Buffer && BufferSize != buffer_size) {
        delete[] Buffer;
        Buffer = 0;
    }
    if (!Buffer) {
        Buffer = new unsigned char[buffer_size];
        BufferSize = buffer_size;
    }
    Compressor->SetStreamInput(source, source_size);
    OpenStream(0, -1, 0);
}

'''+a)
if not CTORS:
    for x,y in (('// 0x00994930 (proc 63)\n','// 0x00994B40 (proc 69)\n'),('// proc 89: expanded in 0x00995F50','// 0x00996AF0 (proc 92)'),('// 0x00995EE0 (proc 97)\n','// 0x00996990 (proc 98)\n')):
        i=t.index(x); t=t[:i]+t[t.index(y,i):]
    t=rep(t,'CTOR_OFF','') if 'CTOR_OFF' in t else t.replace('#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_OPENSTRINGSOURCE\n','').replace('#define FABLE_RETAIL_CMEMORYDATAINPUTSTREAM_CHARSTRING\n','').replace('#define FABLE_RETAIL_WAD_ADD_FILE_PASS24\n','')
w('00993b50',t)
Z=D('CACOMPRESSOR CCOMPRESSORZLIB')
def cut(t,a,b,new):
    i=t.index(a); j=t.index(b,i); return t[:i]+new+t[j:]
# 0052ada0
f,t=head('0052ada0')
t=cut(t,'class CACompressor { public:','namespace {',Z+'#include "engine/CCompressorZlib.h"\n\n')
t=rep(t,'    Local model like the landed 0x00996990 (no engine header).','') if '    Local model like the landed 0x00996990 (no engine header).' in t else t.replace(' Local model like the landed 0x00996990 (no engine header).',' The class is engine/CCompressorZlib.h.')
w('0052ada0',t)
# 009967e0
f,t=head('009967e0')
t=cut(t,'#include "fable_compiler.h"','void CDataOutputStream::WriteZlibCompressed',D('CARRAY CARRAY_SIZE_CTOR_OUTOFLINE CCHARSTRING CACOMPRESSOR CCOMPRESSORZLIB CCOMPRESSORZLIB_STREAM_INPUT CCOMPRESSORZLIB_STREAM_OUTPUT CDATAOUTPUTSTREAM CDATAOUTPUTSTREAM_ZLIB')+'#include "engine/CArray.h"\n#include "engine/CCompressorZlib.h"\n#include "engine/CDataOutputStream.h"\n\n')
t=rep(t,'bufferSize, &finished)','bufferSize, finished)'); t=rep(t,'WriteLong(0)','WriteSLONG(0)'); t=rep(t,'WriteLong(endPosition - dataPosition)','WriteSLONG(endPosition - dataPosition)')
t=rep(t,'void CDataOutputStream::WriteZlib','// 0x00993EB0, of the same source file: expanded at both calls.\nvoid CDataOutputStream::WriteSLONG(long value)\n{\n    Write(&value, 4);\n}\n\nvoid CDataOutputStream::WriteZlib')
t=t.replace('WriteData(','Write(')
w('009967e0',t)
# 009c7060
f,t=head('009c7060')
t=cut(t,'#include "engine/CCompressorZlib.h"','CCompressorZlib_Retail::CCompressorZlib_Retail(',Z+D('CACOMPRESSOR_IMPLICIT_DTOR_PASS33 STLP_VECTOR_COPY_CTOR_OUTOFLINE')+'#include <new>\n#include "engine/CCompressorZlib.h"\n\n')
t=t[:t.index('CCompressorZlib_Retail::CCompressorZlib_Retail(')]+'''namespace {
void CopyOne(void* place, const CCompressorZlib& other) { new (place) CCompressorZlib(other); }   // Fidelity: scaffolding, not retail; it makes the compiler write its copy constructor
}
'''
w('009c7060',t)
# 00a3acc0
f,t=head('00a3acc0')
i=t.index('extern "C" void __cdecl free'); j=t.index('void CCompressorZlib::SetupStream(')
t=t[:i]+D('CACOMPRESSOR CACOMPRESSOR_IMPLICIT_DTOR_PASS33 CCOMPRESSORZLIB CCOMPRESSORZLIB_STREAM_INPUT CCOMPRESSORZLIB_STREAM_OUTPUT')+'''#include "engine/CCompressorZlib.h"

typedef z_stream_s* z_streamp;
extern "C" int __cdecl z_deflateEnd(z_streamp strm);        // 0x00C00AE0
extern "C" int __cdecl z_inflateEnd(z_streamp strm);        // 0x00C038D0

'''+t[j:]
w('00a3acc0',t)
# homes
for a in ('00a3a7f0','00a3a8c0'):
    f,t=head(a)
    t=cut(t,'#include "engine/CCompressorZlib.h"','#define ZLIB_VERSION' if a=='00a3a8c0' else 'extern "C" int __cdecl z_deflateInit_',Z+D('CCOMPRESSORZLIB_STREAM_OUTPUT')+'#include "engine/CCompressorZlib.h"\n\n')
    t=cut(t,'struct CCompressorZlib_Retail {','unsigned long CCompressorZlib_Retail::','').replace('CCompressorZlib_Retail::','CCompressorZlib::')
    t=t.replace('bool* finished)\n{','bool& finished)\n{').replace('*finished =','finished =')
    w(a,t)
# 00994c80
f,t=head('00994c80')
t=cut(t,'#include "fable_compiler.h"','CCharString CDataInputStreamReader::ReadNull',D('CCHARSTRING CCHARSTRING_APPEND_CHAR CDATAINPUTSTREAM CDATAINPUTSTREAM_READ_ISVALIDPOSITION')+'#include "fable_string.h"\n#include "engine/CDataInputStream.h"\n\n').replace('CDataInputStreamReader::','CDataInputStream::')
w('00994c80',t)
# ---- head comment of the unit, and the thin rows (2026-12-26)
p=R+'e/00993b50.cpp'; t=open(p).read()
i=t.index('//   ??1CDataOutputStream, and 0x00996BE0'); j=t.index('#define FABLE_RETAIL_CDATAINPUTSTREAM\n',i)
t=t[:i]+'''//   ??1CDataOutputStream, and 0x00996BE0 / 0x00996B30 store no 0x0129A6E0 on destruction. Its one out-of-line body, 0x00996D80 (25 B, name in
//   FableWin.pdb and Ego_d.pdb), is a thin row of this file too.
//   Further functions of the same source file (kit C_STREAMTAB_1), in proc order: the constructors, destructors and deleting destructors of
//   CFileDataOutputStream (0x00994400, 0x00994430, 0x00996F30) and CFileDataInputStream (0x00994700, 0x00994780, 0x009971A0),
//   CMemoryDataInputStream::OpenMemorySource 0x00994570, CMemoryDataOutputStream::GetLength 0x00994B40'''+(''',
//   the three constructors of CMemoryDataInputStream (0x00994930, 0x00995F50, 0x00995EE0)''' if CTORS else '')+''' and
//   CCompressedMemoryDataInputStream (0x00996990, 0x00996A40).
'''+t[j:]
open(p,'w').write(t)
U='#include "../src/compiled/00/99/CDataInputStream_CDataInputStream_00993b50.cpp"\n'
T='''00994400|CFileDataOutputStream::CFileDataOutputStream(CAFile& file)|??0CFileDataOutputStream@@QAE@AAVCAFile@@@Z|45 bytes
00994430|CFileDataOutputStream::~CFileDataOutputStream()|??1CFileDataOutputStream@@UAE@XZ|31 bytes
00994570|CMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long size)|?OpenMemorySource@CMemoryDataInputStream@@QAEXPBXK@Z|31 bytes
00994700|CFileDataInputStream::CFileDataInputStream(CAFile& file, unsigned long bufferSize)|??0CFileDataInputStream@@QAE@AAVCAFile@@K@Z|113 bytes
00994780|CFileDataInputStream::~CFileDataInputStream()|??1CFileDataInputStream@@UAE@XZ|28 bytes
00994930|CMemoryDataInputStream::CMemoryDataInputStream(const void* source, unsigned long size)|??0CMemoryDataInputStream@@QAE@PBXK@Z|48 bytes
00994b40|CMemoryDataOutputStream::GetLength() const|?GetLength@CMemoryDataOutputStream@@QBEKXZ|7 bytes
00995ee0|CMemoryDataInputStream::CMemoryDataInputStream(const CMemoryDataOutputStream& stream)|??0CMemoryDataInputStream@@QAE@ABVCMemoryDataOutputStream@@@Z|110 bytes
00995f50|CMemoryDataInputStream::CMemoryDataInputStream(const CCharString& text)|??0CMemoryDataInputStream@@QAE@ABVCCharString@@@Z|85 bytes
00996990|CCompressedMemoryDataInputStream::CCompressedMemoryDataInputStream(const void* source, unsigned long source_size, long buffer_size)|??0CCompressedMemoryDataInputStream@@QAE@PBXKJ@Z|162 bytes
00996a40|CCompressedMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long source_size, long buffer_size)|?OpenMemorySource@CCompressedMemoryDataInputStream@@QAEXPBXKJ@Z|167 bytes
00996d80|CDataOutputStream::~CDataOutputStream(), written by the compiler|??1CDataOutputStream@@UAE@XZ|25 bytes
00996f30|CFileDataOutputStream::`scalar deleting destructor'(unsigned int), slot 0 of the class table 0x0129A6F8|??_GCFileDataOutputStream@@UAEPAXI@Z|52 bytes
009971a0|CFileDataInputStream::`scalar deleting destructor'(unsigned int), slot 0 of the class table 0x0129A728|??_GCFileDataInputStream@@UAEPAXI@Z|49 bytes'''
import glob
for l in T.split('\n'):
    a,n,s,b=l.split('|')
    if a in ('00994930','00995ee0','00995f50') and not CTORS:
        for x in glob.glob(R+'e/%s.*'%a): os.remove(x)
        continue
    w(a,'// %s -- Retail: Fable.exe (TLC, VC7.1) function @ 0x%s, %s.\n// Leaf: %s\n// TU: lib_data_stream.cpp, written in the file of 0x00993B50.\n'%(n,a.upper(),b,s)+U)
w('00993eb0','// CDataOutputStream::WriteSLONG(long value) -- Retail: Fable.exe (TLC, VC7.1) function @ 0x00993EB0, 15 bytes.\n// Leaf: ?WriteSLONG@CDataOutputStream@@QAEXJ@Z\n// TU: lib_data_stream.cpp, written in the file of 0x009967E0, which expands it at two calls.\n#include "../src/compiled/00/99/CDataOutputStream_WriteZlibCompressed_009967e0.cpp"\n')
open(R+'in.txt','w').write('\n'.join(sorted(os.path.basename(x)[:8] for x in glob.glob(R+'e/*.cpp')))+'\n')
