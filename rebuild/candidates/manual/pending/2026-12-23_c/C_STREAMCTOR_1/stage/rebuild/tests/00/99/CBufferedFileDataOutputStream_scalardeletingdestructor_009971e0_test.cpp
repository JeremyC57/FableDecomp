// Behaviour test for the scalar deleting destructor of CBufferedFileDataOutputStream (0x009971E0); takes it from slot 0 of the class table that the unit's
// own constructor stores: the destructor runs, the object is freed only when bit 0 of the argument is set, and the object is returned.
#include "../src/compiled/00/99/CBufferedFileDataOutputStream_scalardeletingdestructor_009971e0.cpp"      // the row's own code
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
struct SFile {                                              // a class table of its own: slot 7 answers the position, slot 9 the length
    virtual long Slot0() { ++g_others; return 1; } virtual long Slot1() { ++g_others; return 1; } virtual long Slot2() { ++g_others; return 1; }
    virtual long Slot3() { ++g_others; return 1; } virtual long Slot4() { ++g_others; return 1; } virtual long Slot5() { ++g_others; return 1; }
    virtual long Slot6() { ++g_others; return 1; } virtual long Slot7() { ++g_positions; return 4096; } virtual long Slot8() { ++g_others; return 1; }
    virtual long Slot9() { ++g_others; return 9999; }
};
#define CHECK(x) if (!(x)) { std::printf("009971e0 FAIL: %s\n", #x); return 1; }
typedef void* (__fastcall *SDeletingDestructor)(void* self, int, unsigned int flags);
int main()
{
    SFile raw; CAFile& file = reinterpret_cast<CAFile&>(raw); static char room[sizeof(CBufferedFileDataOutputStream)];
    void* self = new (room) CBufferedFileDataOutputStream(file, 16); SDeletingDestructor d = **static_cast<SDeletingDestructor**>(self);
    CHECK(d(self, 0, 2) == room && g_destroyed == 1 && g_self == room && g_unbases == 1 && g_deleted == 0);
    CHECK(d(self, 0, 1) == room && g_destroyed == 2 && g_self == room && g_unbases == 2 && g_deleted == 3 && g_freed == room && g_others == 0);
    std::printf("PASS_009971e0\n");
    return 0;
}
