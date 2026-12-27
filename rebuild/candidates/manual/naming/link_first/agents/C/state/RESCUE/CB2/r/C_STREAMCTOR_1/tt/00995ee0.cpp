// Behaviour test for CMemoryDataInputStream::CMemoryDataInputStream(const CMemoryDataOutputStream&) (0x00995EE0); runs the row's own code: reads what the output stream holds: start and length of its array; an empty array gives its own address and size 0.
#include "Z:/tmp/claude-0/s/912842151751/scratchpad/lanes/CB2/r/C_STREAMCTOR_1/e/00995ee0.cpp"      // the row's own code
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
static int g_bases, g_unbases, g_strings, g_allocations, g_positions, g_others, g_step, g_destroyed, g_deleted;
static const char* g_text; static long g_textLength; static const void* g_string; static unsigned int g_size; static void* g_self; static void* g_freed;
CBaseClass::CBaseClass() { }
CBaseClass::~CBaseClass() { }
CBaseClassNonCopyable::CBaseClassNonCopyable() { ++g_bases; }
CBaseClassNonCopyable::~CBaseClassNonCopyable() { ++g_unbases; }
CCharString::CCharString(const char* text, long length) { ++g_strings; g_string = this; g_text = text; g_textLength = length; }
CCharString::CCharString(const CCharString&) { ++g_others; }
CCharString::~CCharString() { }
void* __cdecl operator new[](unsigned int size) { ++g_allocations; g_size = size; return std::malloc(size); }
void __cdecl operator delete[](void* p) { std::free(p); }
void __cdecl operator delete(void* p) { g_deleted = ++g_step; g_freed = p; }
CBufferedFileDataOutputStream::~CBufferedFileDataOutputStream() { g_destroyed = ++g_step; g_self = this; }
// the other functions the unit's class tables name; nothing here calls them
void CBufferedFileDataOutputStream::SetPosition(unsigned long) { ++g_others; }
unsigned long CBufferedFileDataOutputStream::GetPosition() const { return ++g_others; }
void CBufferedFileDataOutputStream::Close() { ++g_others; }
void CBufferedFileDataOutputStream::Write(const void*, long) { ++g_others; }
void CMemoryDataOutputStream::SetPosition(unsigned long) { ++g_others; }
unsigned long CMemoryDataOutputStream::GetPosition() const { return ++g_others; }
void CMemoryDataOutputStream::Close() { ++g_others; }
void CMemoryDataOutputStream::Write(const void*, long) { ++g_others; }
void CDataInputStream::Close() { ++g_others; }
void CDataInputStream::CopyTo(CDataOutputStream&, unsigned long) { ++g_others; }
void CDataInputStream::InternalReadNextSourceChunk(const unsigned char*&, long&) { ++g_others; }
void CDataInputStream::InternalReadUnbuffered(unsigned char*, long) { ++g_others; }
bool CDataInputStream::NeedsBufferedRead(long) { ++g_others; return false; }
void CDataInputStream::ReadCompressed(void*, long) { ++g_others; }
void CDataInputStream::ReadZlibCompressed(void*, long) { ++g_others; }
CCharString CDataInputStream::ReadNullTerminatedString() { throw ++g_others; }
CWideString CDataInputStream::ReadNullTerminatedWString() { throw ++g_others; }
void CDataInputStream::SetPosition(unsigned long) { ++g_others; }
void CCompressedMemoryDataInputStream::InternalReadNextSourceChunk(const unsigned char*&, long&) { ++g_others; }
void CCompressedMemoryDataInputStream::InternalReadUnbuffered(unsigned char*, long) { ++g_others; }
bool CCompressedMemoryDataInputStream::NeedsBufferedRead(long) { ++g_others; return false; }
void CCompressedMemoryDataInputStream::SetPosition(unsigned long) { ++g_others; }
void CFileDataInputStream::Close() { ++g_others; }
void CFileDataInputStream::InternalReadNextSourceChunk(const unsigned char*&, long&) { ++g_others; }
bool CFileDataInputStream::NeedsBufferedRead(long) { ++g_others; return false; }
void CFileDataInputStream::InternalReadUnbuffered(unsigned char*, long) { ++g_others; }
void CFileDataOutputStream::SetPosition(unsigned long) { ++g_others; }
unsigned long CFileDataOutputStream::GetPosition() const { return ++g_others; }
void CFileDataOutputStream::Close() { ++g_others; }
void CFileDataOutputStream::Write(const void*, long) { ++g_others; }
void CCompressorZlib::Compress(const void*, unsigned long, void*, unsigned long, CCompressionInfo&) { ++g_others; }
void CCompressorZlib::CompressAsImage(const void*, unsigned long, void*, unsigned long, long, long, long, CCompressionInfo&) { ++g_others; }
void CCompressorZlib::Decompress(const void*, unsigned long, void*, unsigned long, CCompressionInfo&) { ++g_others; }
void CCompressorZlib::SetStreamInput(const void*, unsigned long) { ++g_others; }
void CACompressor::CompressAsImage(void*, unsigned long, void*, unsigned long, long, long, long, CCompressionInfo&) { ++g_others; }
void CACompressor::Compress(void*, unsigned long, void*, unsigned long, CCompressionInfo&) { ++g_others; }
void CACompressor::Decompress(void*, unsigned long, void*, unsigned long, CCompressionInfo&) { ++g_others; }
void CACompressor::SetQuality(float) { ++g_others; }
CACompressor::CACompressor(long) { ++g_others; }
CACompressor::~CACompressor() { ++g_others; }
CCompressorZlib::~CCompressorZlib() { ++g_others; }
void CCompressorZlib::Initialise() { ++g_others; }
unsigned long __fastcall CCompressorZlib::GetRequiredWorkspaceSize() { return ++g_others; }
void CMemoryDataInputStream::ReadCompressed(void*, long) { ++g_others; }
CCharString CMemoryDataInputStream::ReadNullTerminatedString() { throw ++g_others; }
CWideString CMemoryDataInputStream::ReadNullTerminatedWString() { throw ++g_others; }
const char CCharString::NullChar = 0;
#define CHECK(x) if (!(x)) { std::printf("00995ee0 FAIL: %s\n", #x); return 1; }
int main()
{
    static char bytes[8]; static long output[sizeof(CMemoryDataOutputStream) / 4]; CMemoryDataOutputStream* source = new (output) CMemoryDataOutputStream();
    static long object[7]; for (int i = 0; i < 7; ++i) object[i] = 0x55555555;
    output[2] = (long)bytes; output[3] = (long)(bytes + 6); output[4] = (long)(bytes + 8);     // Data +0x08: start, finish, end of storage
    g_bases = 0; new (object) CMemoryDataInputStream(*source);
    CHECK(g_bases == 1 && object[1] == 0 && object[2] == 6 && object[3] == (long)bytes && object[4] == 0 && object[5] == 6 && object[6] == (long)bytes);
    output[2] = output[3] = output[4] = 0; new (object) CMemoryDataInputStream(*source);
    CHECK(g_bases == 2 && object[1] == 0 && object[2] == 0 && object[3] == (long)(output + 2) && object[5] == 0 && object[6] == (long)(output + 2));
    CHECK(g_others == 0);
    std::printf("00995ee0_TEST PASS\n");
    return 0;
}
