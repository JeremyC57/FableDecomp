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
t=rep(t,'#include "engine/CCompressorZlib.h"\n',D('CDATAINPUTSTREAM_OPENSTREAM CCOMPRESSEDMEMORYDATAINPUTSTREAM_OPENMEMORYSOURCE CCOMPRESSORZLIB_STREAM_INPUT CMEMORYDATAINPUTSTREAM CFILEDATAINPUTSTREAM FILE_DATA_OUTPUT_STREAM')+'#include "engine/CCompressorZlib.h"\n')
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

// 0x00994B40 (proc 69)
unsigned long CMemoryDataOutputStream::GetLength() const
{
    return Data.size();
}

'''+a)
a='// 0x00996BE0 (proc 111)'
t=rep(t,a,'''// 0x00996990 (proc 98)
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
w('00993b50',t)
f,o=head('00994930')
c=[l for l in o.split('\n') if l.startswith('//')][:6]
w('00994930',"""// CMemoryDataInputStream::CMemoryDataInputStream(const void* source, unsigned long size) -- a read stream over a block of memory
// Leaf: ??0CMemoryDataInputStream@@QAE@PBXK@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00994930, 48 bytes.
// Name: Ego_r.pdb and FableWin.pdb ??0CMemoryDataInputStream@@QAE@PBXK@Z, lib_data_stream.obj (Release proc 63). The class table is
//   0x0123675C. The file also holds the two other constructors of the class, 0x00995EE0 (proc 97) and 0x00995F50 (proc 90), thin rows.
// TU: lib_data_stream.cpp, as 0x00993B50. The three constructors stand in a file of their own because every object that writes the
//   class table also holds the compiler-made deleting destructor: Fable.exe keeps the one of 0x00485420, which calls ~CDataStream
//   0x00993B10, while the file of 0x00993B50 sees the body of ~CDataStream and expands it.
"""+D('CCHARSTRING CDATAINPUTSTREAM CDATAINPUTSTREAM_SOURCE_CTOR CDATAINPUTSTREAM_OPENSTREAM CDATAOUTPUTSTREAM CDATAOUTPUTSTREAM_CTOR CMEMORYDATAOUTPUTSTREAM CMEMORYDATAINPUTSTREAM CMEMORYDATAINPUTSTREAM_CHARSTRING CMEMORYDATAINPUTSTREAM_OPENSTRINGSOURCE WAD_ADD_FILE_PASS24')+"""#include "fable_string.h"
#include "engine/CMemoryDataInputStream.h"
#include "engine/CMemoryDataOutputStream.h"

// Functions of lib_data_stream.cpp that Fable.exe expands in the three constructors.
inline CDataInputStream::CDataInputStream()                   // 0x00993B20
    : StreamPos(0), StreamSize(0), CurrentSourcePtr(0), SourceChunkStreamPos(0), SourceChunkBytesRemaining(0)
{
}

inline CDataInputStream::CDataInputStream(const unsigned char* source, long size, long chunk_bytes_remaining)   // 0x00993B50
    : StreamPos(0), StreamSize(size), CurrentSourcePtr(source), SourceChunkStreamPos(0),
      SourceChunkBytesRemaining(chunk_bytes_remaining)
{
}

inline void CDataInputStream::OpenStream(const unsigned char* source, long size, long chunk_bytes_remaining)
{
    StreamPos = 0;
    SourceChunkStreamPos = 0;
    CurrentSourcePtr = source;
    StreamSize = size;
    SourceChunkBytesRemaining = chunk_bytes_remaining;
}

inline void CMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long size)   // 0x00994570
{
    OpenStream(static_cast<const unsigned char*>(source), size, size);
    StreamSource = static_cast<const unsigned char*>(source);
}

inline unsigned long CMemoryDataOutputStream::GetLength() const   // 0x00994B40
{
    return Data.size();
}

inline const void* CMemoryDataOutputStream::PeekData() const   // 0x00995E70
{
    return Data.GetAsCArray();
}

inline void CMemoryDataInputStream::OpenStringSource(const CCharString& text)
{
    OpenMemorySource(text.GetAsCharArray(), text.GetLength());
}

CMemoryDataInputStream::CMemoryDataInputStream(const void* source, unsigned long size)
    : CDataInputStream(static_cast<const unsigned char*>(source), size, size), StreamSource(static_cast<const unsigned char*>(source))
{
}

// 0x00995F50 (proc 90)
CMemoryDataInputStream::CMemoryDataInputStream(const CCharString& text)
{
    OpenStringSource(text);
}

// 0x00995EE0 (proc 97)
CMemoryDataInputStream::CMemoryDataInputStream(const CMemoryDataOutputStream& stream)
    : CDataInputStream(static_cast<const unsigned char*>(stream.PeekData()), stream.GetLength(), stream.GetLength()),
      StreamSource(static_cast<const unsigned char*>(stream.PeekData()))
{
}
""")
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
t=rep(t,'void CDataOutputStream::WriteZlib','// 0x00993EB0, of the same source file: expanded at both calls.\ninline void CDataOutputStream::WriteSLONG(long value)\n{\n    Write(&value, 4);\n}\n\nvoid CDataOutputStream::WriteZlib')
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
