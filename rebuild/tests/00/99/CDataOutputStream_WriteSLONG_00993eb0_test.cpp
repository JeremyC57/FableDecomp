// Behaviour test for 0x00993EB0 CDataOutputStream::WriteSLONG; runs the row's own code: the value's bytes reach the virtual Write unchanged, in one call.
#include "../src/compiled/00/99/CDataOutputStream_WriteSLONG_00993eb0.cpp"      // the row's own code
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
    static const unsigned char expect[] = { 0xFD,0xFF,0xFF,0xFF };
    CTestStream s;
    s.WriteSLONG(-3L);
    if (s.Calls != 1 || s.Position != sizeof(expect) || std::memcmp(s.Out, expect, sizeof(expect)) != 0 || s.Out[sizeof(expect)] != 0xCC || g_others != 0) {
        std::printf("00993eb0_TEST FAIL\n");
        return 1;
    }
    std::printf("00993eb0_TEST PASS\n");
    return 0;
}
