// Behaviour test for 0x009967E0 CDataOutputStream::WriteZlibCompressed; runs the row's own code with a stand-in compressor.
#include "../src/compiled/00/99/CDataOutputStream_WriteZlibCompressed_009967e0.cpp"      // the row's own code
#include <cstdio>
#include <cstdlib>
#include <cstring>
// Stand-ins for the functions that the unit calls outside. The compressor copies its input in chunks and ends with two bytes 'Z'.
static const unsigned char* g_source; static unsigned long g_left; static int g_finishes, g_others; static unsigned long g_chunk;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { }
CCharString::CCharString(const char*, long) { }
CCharString::~CCharString() { }
CCharString::CCharString() { }
CDataStream::~CDataStream() { }
CDataOutputStream::~CDataOutputStream() { }
template <> CArray<unsigned char>::CArray(unsigned int count) { *reinterpret_cast<void**>(this) = std::calloc(count, 1); reinterpret_cast<char**>(this)[1] = reinterpret_cast<char**>(this)[2] = *reinterpret_cast<char**>(this) + count; }
CACompressor::CACompressor(long) { }
CACompressor::~CACompressor() { }
void CACompressor::CompressAsImage(void*, unsigned long, void*, unsigned long, long, long, long, CCompressionInfo&) { ++g_others; }
void CACompressor::Compress(void*, unsigned long, void*, unsigned long, CCompressionInfo&) { ++g_others; }
void CACompressor::Decompress(void*, unsigned long, void*, unsigned long, CCompressionInfo&) { ++g_others; }
void CACompressor::SetQuality(float) { ++g_others; }
CCompressorZlib::~CCompressorZlib() { }
void CCompressorZlib::Initialise() { g_source = 0; g_left = 0; g_finishes = 0; }
unsigned long __fastcall CCompressorZlib::GetRequiredWorkspaceSize() { return 0; }
void CCompressorZlib::CompressAsImage(const void*, unsigned long, void*, unsigned long, long, long, long, CCompressionInfo&) { ++g_others; }
void CCompressorZlib::Compress(const void*, unsigned long, void*, unsigned long, CCompressionInfo&) { ++g_others; }
void CCompressorZlib::Decompress(const void*, unsigned long, void*, unsigned long, CCompressionInfo&) { ++g_others; }
void CCompressorZlib::SetStreamInput(const void* source, unsigned long size) { g_source = static_cast<const unsigned char*>(source); g_left = size; }
bool CCompressorZlib::HasStreamInput() const { return g_left > 0; }
unsigned long CCompressorZlib::CompressStream(void* dest, unsigned long size)
{
    unsigned long n = g_left < size ? g_left : size;
    g_chunk = size; std::memcpy(dest, g_source, n); g_source += n; g_left -= n;
    return n;
}
unsigned long CCompressorZlib::FinishCompressStream(void* dest, unsigned long, bool& finished)
{
    if (++g_finishes < 3) { *static_cast<char*>(dest) = 'Z'; finished = false; return 1; }
    finished = true;
    return 0;
}
class CTestStream : public CDataOutputStream {
public:
    unsigned char Out[4096]; unsigned long Position; int Calls;
    CTestStream() : Position(0), Calls(0) { std::memset(Out, 0xCC, sizeof(Out)); }
    virtual void SetPosition(unsigned long position) { Position = position; }
    virtual unsigned long GetPosition() const { return Position; }
    virtual void Close() { ++g_others; }
    virtual void Write(const void* data, long size) { ++Calls; std::memcpy(Out + Position, data, size); Position += size; }
};
int main()
{
    static unsigned char payload[2000]; for (int i = 0; i < 2000; ++i) payload[i] = (unsigned char)i;
    CTestStream s; s.WriteZlibCompressed(payload, 2000, 10);              // the buffer grows to 1024
    long written; std::memcpy(&written, s.Out, 4);
    bool ok = written == 2002 && s.Position == 2006 && std::memcmp(s.Out + 4, payload, 2000) == 0 && s.Out[2004] == 'Z' && s.Out[2005] == 'Z' && g_chunk == 1024;
    CTestStream t; t.WriteZlibCompressed(payload, 100, 100000); ok = ok && g_chunk == 1124 && t.Position == 106;      // and shrinks to size + 1024
    CTestStream u; u.WriteZlibCompressed(payload, 0, 5); ok = ok && u.Position == 0 && u.Calls == 0 && g_others == 0;
    std::printf(ok ? "009967e0_TEST PASS\n" : "009967e0_TEST FAIL\n");
    return ok ? 0 : 1;
}
