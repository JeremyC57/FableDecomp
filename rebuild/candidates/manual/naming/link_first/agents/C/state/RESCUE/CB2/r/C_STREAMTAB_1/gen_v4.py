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
t=rep(t,'#include "engine/CMemoryDataOutputStream.h"\n','#include "engine/CMemoryDataOutputStream.h"\n#include "engine/CFileDataInputStream.h"\n#include "engine/CFileDataOutputStream.h"\n')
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
t=rep(t,a,'''// 0x00994700 (proc 58): the buffer is filled at the first read; the stream starts at the position of the file.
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

// The deleting destructor of CMemoryDataInputStream takes the setting at the class: the copy in Fable.exe (0x00485420) calls ~CDataStream.
#pragma inline_depth(2)
#include "engine/CMemoryDataInputStream.h"
namespace {
void DestroyOne(CMemoryDataInputStream* stream) { stream->CMemoryDataInputStream::~CMemoryDataInputStream(); }   // Fidelity: scaffolding, not retail; it makes the compiler write the destructor under this setting
}
#pragma inline_depth()

// 0x00994570 (proc 51)
void CMemoryDataInputStream::OpenMemorySource(const void* source, unsigned long size)
{
    OpenStream(static_cast<const unsigned char*>(source), size, size);
    StreamSource = static_cast<const unsigned char*>(source);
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
w('00993b50',t)
