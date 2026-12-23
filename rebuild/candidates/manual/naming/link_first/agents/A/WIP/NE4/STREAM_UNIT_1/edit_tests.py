import glob
def tp(a): g=glob.glob('rebuild/tests/*/*/*_%s_test.cpp'%a); assert len(g)==1,(a,g); return g[0]
def src(a): g=glob.glob('rebuild/src/compiled/*/*/*_%s.cpp'%a); assert len(g)==1; return g[0][len('rebuild/'):]
COMMON='''#include "../%s"      // the row's own code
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
struct SFile {                                              // a class table of its own: slot 7 answers the position, slot 9 the length
    virtual long Slot0() { ++g_others; return 1; } virtual long Slot1() { ++g_others; return 1; } virtual long Slot2() { ++g_others; return 1; }
    virtual long Slot3() { ++g_others; return 1; } virtual long Slot4() { ++g_others; return 1; } virtual long Slot5() { ++g_others; return 1; }
    virtual long Slot6() { ++g_others; return 1; } virtual long Slot7() { ++g_positions; return 4096; } virtual long Slot8() { ++g_others; return 1; }
    virtual long Slot9() { ++g_others; return 9999; }
};
'''
C='#define CHECK(x) if (!(x)) { std::printf("%s FAIL: %%s\\n", #x); return 1; }\n'
open(tp('009944a0'),'w').write('''// Behaviour test for CBufferedFileDataOutputStream::CBufferedFileDataOutputStream (0x009944A0); runs the unit's own code: the line end is CR LF,
// the buffer has the asked size and both positions come from slot 7 of the file, asked once.
'''+COMMON%src('009944a0')+C%'009944a0'+'''int main()
{
    SFile raw; CAFile& file = reinterpret_cast<CAFile&>(raw); static char room[sizeof(CBufferedFileDataOutputStream)]; std::memset(room, 0x55, sizeof room);
    CBufferedFileDataOutputStream& stream = *new (room) CBufferedFileDataOutputStream(file, 256);
    CHECK(g_bases == 1 && g_strings == 1 && g_string == room + 4);
    CHECK(std::strcmp(g_text, "\\r\\n") == 0 && g_textLength == -1);
    CHECK(stream.File == &file && g_allocations == 1 && g_size == 256 && stream.Buffer != 0 && stream.BufferSize == 256);
    CHECK(stream.BufferDataSize == 0 && stream.DataStartFilePtr == 0);
    CHECK(g_positions == 1 && g_others == 0 && stream.FileSize == 4096 && stream.FilePos == 4096);
    std::printf("009944a0_TEST PASS\\n");
    return 0;
}
''')
open(tp('009971e0'),'w').write('''// Behaviour test for the scalar deleting destructor of CBufferedFileDataOutputStream (0x009971E0); takes it from slot 0 of the class table that the unit's
// own constructor stores: the destructor runs, the object is freed only when bit 0 of the argument is set, and the object is returned.
'''+COMMON%src('009971e0')+C%'009971e0'+'''typedef void* (__fastcall *SDeletingDestructor)(void* self, int, unsigned int flags);
int main()
{
    SFile raw; CAFile& file = reinterpret_cast<CAFile&>(raw); static char room[sizeof(CBufferedFileDataOutputStream)];
    void* self = new (room) CBufferedFileDataOutputStream(file, 16); SDeletingDestructor d = **static_cast<SDeletingDestructor**>(self);
    CHECK(d(self, 0, 2) == room && g_destroyed == 1 && g_self == room && g_unbases == 1 && g_deleted == 0);
    CHECK(d(self, 0, 1) == room && g_destroyed == 2 && g_self == room && g_unbases == 2 && g_deleted == 3 && g_freed == room && g_others == 0);
    std::printf("PASS_009971e0\\n");
    return 0;
}
''')
open(tp('00994510'),'w').write('''// Behaviour test for CBufferedFileDataOutputStream::GetPosition (0x00994510); runs the row's own code: the long at +0x20.
#include "../%s"      // the row's own code
#include <cstdio>
int main()
{
    static long object[9]; for (int i = 0; i < 9; ++i) object[i] = 100 + i;
    if (reinterpret_cast<CBufferedFileDataOutputStream*>(object)->CBufferedFileDataOutputStream::GetPosition() != 108) { std::printf("AUTO_TINY_00994510_TEST FAIL\\n"); return 1; }
    std::printf("AUTO_TINY_00994510_TEST PASS\\n");
    return 0;
}
'''%src('00994510'))
open(tp('00994870'),'w').write('''// Behaviour test for CBufferedFileDataOutputStream::Write (0x00994870); runs the row's own code over a file of its own (slot 4 writes, slot 5 seeks) and a
// buffer of 8 bytes: small blocks stay in the buffer, a full or left buffer is flushed first, a block over the buffer's size goes to the file.
#include "../%s"      // the row's own code
#include <cstdio>
#include <cstring>
static unsigned char g_data[256]; static long g_at, g_flushes, g_others, g_seeks, g_process;
struct SFile {
    virtual long Slot0() { return ++g_others; } virtual long Slot1() { return ++g_others; } virtual long Slot2() { return ++g_others; } virtual long Slot3() { return ++g_others; }
    virtual void Slot4(const void* from, long size, void* process) { std::memcpy(g_data + g_at, from, size); g_at += size; if (process) ++g_process; }
    virtual void Slot5(long at) { g_at = at; ++g_seeks; }
};
void CBufferedFileDataOutputStream::Flush()                 // what the row of 0x00994520 does
{
    ++g_flushes;
    if (BufferDataSize > 0) { File->SetPosition(DataStartFilePtr); File->Write(Buffer, BufferDataSize, 0); File->SetPosition(FileSize); BufferDataSize = 0; }
    DataStartFilePtr = FilePos;
}
#define CHECK(x) if (!(x)) { std::printf("00994870 FAIL: %%s\\n", #x); return 1; }
#define WRITE(t, n) s.CBufferedFileDataOutputStream::Write(t, n)
int main()
{
    static long object[9]; static unsigned char buffer[12]; SFile file; CBufferedFileDataOutputStream& s = reinterpret_cast<CBufferedFileDataOutputStream&>(object);
    s.File = reinterpret_cast<CAFile*>(&file); s.Buffer = buffer; s.BufferSize = 8;
    WRITE("abcd", 4); WRITE("efgh", 4);
    CHECK(g_flushes == 0 && s.BufferDataSize == 8 && s.FilePos == 8 && s.FileSize == 8 && g_seeks == 0 && std::memcmp(buffer, "abcdefgh\\0", 9) == 0);
    WRITE("ij", 2);                                         // no room: flushed first
    CHECK(g_flushes == 1 && s.DataStartFilePtr == 8 && s.BufferDataSize == 2 && s.FilePos == 10 && s.FileSize == 10);
    WRITE("0123456789", 10);                                // over the buffer's size: flushed, then to the file at the position
    CHECK(g_flushes == 2 && s.FilePos == 20 && s.FileSize == 20 && g_at == 20 && s.BufferDataSize == 0 && std::memcmp(g_data, "abcdefghij0123456789", 21) == 0);
    s.FilePos = 2; WRITE("XYZXYZXYZ", 9);                   // the same inside the file: its size stays and the file is left at its end
    CHECK(g_flushes == 3 && s.FilePos == 11 && s.FileSize == 20 && g_at == 20 && std::memcmp(g_data, "abXYZXYZXYZ123456789", 21) == 0);
    s.FilePos = s.DataStartFilePtr = 4; s.BufferDataSize = 0; WRITE("mnop", 4); s.FilePos = 5; WRITE("Q", 1);   // overwrite in the buffer: its size stays
    CHECK(g_flushes == 3 && s.BufferDataSize == 4 && s.FilePos == 6 && s.FileSize == 20 && std::memcmp(buffer, "mQop", 4) == 0);
    s.FilePos = 3; WRITE("R", 1);                           // before the buffer's start: flushed first
    CHECK(g_flushes == 4 && s.DataStartFilePtr == 3 && s.BufferDataSize == 1 && buffer[0] == 'R' && s.FilePos == 4 && std::memcmp(g_data + 4, "mQop", 4) == 0);
    s.FilePos = 6; WRITE("S", 1);                           // a gap behind the buffered bytes: flushed first
    CHECK(g_flushes == 5 && s.DataStartFilePtr == 6 && s.BufferDataSize == 1 && buffer[0] == 'S' && g_data[3] == 'R');
    s.FilePos = s.DataStartFilePtr = 0; s.BufferDataSize = 0; WRITE("12345678", 8);                              // exactly the buffer's size: buffered
    CHECK(g_flushes == 5 && s.BufferDataSize == 8 && g_others == 0 && g_process == 0);
    std::printf("00994870_TEST PASS\\n");
    return 0;
}
'''%src('00994870'))
