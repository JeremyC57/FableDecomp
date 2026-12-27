// Behaviour test for CMemoryDataInputStream::CMemoryDataInputStream(const CCharString&) (0x00995F50); runs the row's own code: reads the characters of the string; a string without data gives the empty text and size 0.
#include "../src/compiled/00/99/CMemoryDataInputStream_CMemoryDataInputStream_00995f50.cpp"      // the row's own code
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
#define CHECK(x) if (!(x)) { std::printf("00995f50 FAIL: %s\n", #x); return 1; }
int main()
{
    static const char letters[] = "abc"; static long data[2]; data[0] = (long)letters; data[1] = 3;    // the string's data: characters, length
    static long text[1]; text[0] = (long)data; static long object[7]; for (int i = 0; i < 7; ++i) object[i] = 0x55555555;
    new (object) CMemoryDataInputStream(reinterpret_cast<const CCharString&>(text));
    CHECK(g_bases == 1 && object[1] == 0 && object[2] == 3 && object[3] == (long)letters && object[4] == 0 && object[5] == 3 && object[6] == (long)letters);
    text[0] = 0; new (object) CMemoryDataInputStream(reinterpret_cast<const CCharString&>(text));
    CHECK(g_bases == 2 && object[1] == 0 && object[2] == 0 && object[5] == 0 && object[3] == object[6] && object[3] != 0 && *(const char*)object[3] == 0);
    CHECK(g_strings == 0 && g_others == 0);
    std::printf("00995f50_TEST PASS\n");
    return 0;
}
