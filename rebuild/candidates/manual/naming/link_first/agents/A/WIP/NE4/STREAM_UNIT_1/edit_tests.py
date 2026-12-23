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
open(tp('00405fa0'),'w').write('''// Behaviour test for CDataInputStream::GetPosition (0x00405FA0); runs the unit's own code through slot 2 of the class table that the constructor stores.
'''+COMMON%src('00405fa0')+C%'00405fa0'+'''int main()
{
    static unsigned char data[4]; static long object[6]; CDataInputStream* stream = new (object) CDataInputStream(data, 77, 4);
    typedef unsigned long (__fastcall *SPosition)(void* self);
    SPosition position = reinterpret_cast<SPosition*>(object[0])[2];
    CHECK(position(stream) == 0);
    object[1] = 5678;                                       // StreamPos; the size beside it stays 77
    CHECK(position(stream) == 5678 && object[2] == 77 && g_others == 0);
    std::printf("OK_00405fa0\\n");
    return 0;
}
''')
STREAM='''#include <cstdio>
#include <cstring>
#include <cstdlib>
static long g_overflows; static const unsigned char* g_next;       // the source behind the current chunk
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* to, long size) { ++g_overflows; std::memcpy(to, g_next, size); g_next += size; StreamPos += size; }
struct SStream {                                            // the six dwords of the object: table, position, size, source, chunk position, bytes left
    long m[6];
    SStream(const void* source, long size) { std::memset(m, 0, sizeof m); m[2] = m[5] = size; m[3] = reinterpret_cast<long>(source); }
    CDataInputStream& Get() { return reinterpret_cast<CDataInputStream&>(*this); }
};
'''
open(tp('00995fb0'),'w').write('''// Behaviour test for CDataInputStream::ReadCompressed (0x00995FB0); runs the row's own code: a short count (-1 escapes to a long one), a positive count
// reads that many bytes, unpacks size - 3 of them and reads the last three raw; a count of 0 or less reads the block raw; a size of 0 reads nothing.
#define FABLE_RETAIL_CAFILE_SETCALLBACKS   // CAFile::SetErrorCallback, for this test
#include "../%s"      // the row's own code
'''%src('00995fb0')+STREAM+C%'00995fb0'+'''template<class T> CArray<T>::CArray(unsigned int n) : std::vector<T>(n) { }
CAFile::ErrorCallbackType CAFile::m_errorCallback;
static long g_errors, g_unpacked; static unsigned int g_packed, g_wanted; static void* g_work;
static void __fastcall OnError() { ++g_errors; }
extern "C" int __cdecl lzo1x_decompress_asm_fast(const unsigned char* src, unsigned int srcLen, unsigned char* dst, unsigned int* dstLen, void* work)
{                                                           // "unpacks" by adding one to each byte
    ++g_unpacked; g_packed = srcLen; g_wanted = *dstLen; g_work = work;
    for (unsigned int i = 0; i < srcLen; ++i) dst[i] = (unsigned char)(src[i] + 1);
    *dstLen = srcLen; return 0;
}
#define READ(s, n) (std::memset(out, 0x55, sizeof out), s.Get().CDataInputStream::ReadCompressed(out, n))
int main()
{
    unsigned char out[12]; CAFile::SetErrorCallback(OnError);
    static const unsigned char a[] = { 2, 0, 10, 20, 7, 8, 9, 99 };
    SStream s(a, sizeof a); READ(s, 5);
    CHECK(std::memcmp(out, "\\x0b\\x15\\x07\\x08\\x09\\x55", 6) == 0 && g_unpacked == 1 && g_packed == 2 && g_wanted == 5 && g_work == 0);
    CHECK(g_errors == 0 && s.m[1] == 7 && s.m[5] == 1 && s.m[3] == reinterpret_cast<long>(a + 7) && g_overflows == 0);
    static const unsigned char b[] = { 0xff, 0xff, 1, 0, 0, 0, 40, 5, 6, 7 };   // the long count; one byte unpacked where two are expected: an error
    SStream t(b, sizeof b); READ(t, 5);
    CHECK(out[0] == 41 && out[1] == 0x55 && out[2] == 5 && out[4] == 7 && g_packed == 1 && g_errors == 1 && t.m[1] == 10);
    static const unsigned char c[] = { 0, 0, 1, 2, 3 };                          // count 0: raw
    SStream u(c, sizeof c); READ(u, 3);
    CHECK(std::memcmp(out, "\\x01\\x02\\x03\\x55", 4) == 0 && g_unpacked == 2 && u.m[1] == 5);
    static const unsigned char d[] = { 0xfe, 0xff, 4, 5 };                       // any other negative count: raw as well
    SStream v(d, sizeof d); READ(v, 2);
    CHECK(std::memcmp(out, "\\x04\\x05\\x55", 3) == 0 && g_unpacked == 2 && v.m[1] == 4);
    static const unsigned char e[] = { 0, 0, 6 };                                // a size of one is read too
    SStream y(e, sizeof e); READ(y, 1);
    CHECK(out[0] == 6 && out[1] == 0x55 && y.m[1] == 3);
    SStream w(a, sizeof a); READ(w, 0); READ(w, -1);                             // nothing asked: nothing read
    CHECK(w.m[1] == 0 && w.m[5] == 8 && out[0] == 0x55 && g_unpacked == 2);
    SStream x(a, 4); g_next = a + 4; READ(x, 5);                                 // the chunk ends behind the packed bytes
    CHECK(std::memcmp(out, "\\x0b\\x15\\x07\\x08\\x09\\x55", 6) == 0 && g_overflows == 1 && x.m[1] == 7 && x.m[5] == 0 && g_errors == 1);
    std::printf("00995fb0_TEST PASS\\n");
    return 0;
}
''')
open(tp('00994d20'),'w').write('''// Behaviour test for CDataInputStream::ReadNullTerminatedWString (0x00994D20); runs the row's own code: 16-bit characters are appended up to a zero one,
// which is read too; characters behind the current chunk come from the overflow reader; the text is returned as a copy and the local one destroyed.
#include "../%s"      // the row's own code
'''%src('00994d20')+STREAM+C%'00994d20'+'''static wchar_t g_text[2][16]; static int g_length[2], g_used, g_built, g_copied, g_destroyed; static CWideString* g_object[2];
static int Find(const void* p) { return p == g_object[0] ? 0 : 1; }
CWideString::CWideString() { ++g_built; g_length[g_used] = 0; g_object[g_used++] = this; }
CWideString::CWideString(const CWideString& other) { int f = Find(&other); ++g_copied; std::memcpy(g_text[g_used], g_text[f], sizeof g_text[0]); g_length[g_used] = g_length[f]; g_object[g_used++] = this; }
CWideString::~CWideString() { ++g_destroyed; }
const CWideString& CWideString::operator+=(wchar_t character) { int f = Find(this); g_text[f][g_length[f]++] = character; return *this; }
int main()
{
    static const wchar_t a[] = { L'A', 0x0142, L'C', 0, L'x' }; SStream s(a, sizeof a);
    {
        CWideString r = s.Get().CDataInputStream::ReadNullTerminatedWString();
        CHECK(g_built == 1 && g_copied == 1 && g_destroyed == 1 && g_object[1] == &r);
        CHECK(g_length[1] == 3 && g_text[1][0] == L'A' && g_text[1][1] == 0x0142 && g_text[1][2] == L'C' && s.m[1] == 8 && s.m[5] == 2 && g_overflows == 0);
    }
    static const wchar_t b[] = { L'Q', L'R', 0 }; SStream t(b, 3); g_next = reinterpret_cast<const unsigned char*>(b + 1); g_used = 0;   // one character and a half in the chunk
    {
        CWideString r = t.Get().CDataInputStream::ReadNullTerminatedWString();
        CHECK(g_length[1] == 2 && g_text[1][0] == L'Q' && g_text[1][1] == L'R' && g_overflows == 2 && t.m[1] == 6 && t.m[5] == 1);
    }
    std::printf("00994d20_TEST PASS\\n");
    return 0;
}
''')
open(tp('00994a40'),'w').write('''// Behaviour test for CCompressedMemoryDataInputStream::InternalReadUnbuffered (0x00994A40); runs the row's own code: the compressor at +0x20 unpacks into the
// caller's block; a wrong count calls the error callback, when one is installed.
#define FABLE_RETAIL_CAFILE_SETCALLBACKS   // CAFile::SetErrorCallback, for this test
#include "../%s"      // the row's own code
#include <cstdio>
#include <cstring>
'''%src('00994a40')+C%'00994a40'+'''CAFile::ErrorCallbackType CAFile::m_errorCallback;
static long g_errors, g_calls; static unsigned long g_produce, g_size; static void* g_to; static void* g_self; static bool g_end;
static unsigned char out[16]; static void __fastcall OnError() { ++g_errors; }
void CCompressedMemoryDataInputStream::SetPosition(unsigned long size) { CCompressedMemoryDataInputStream::InternalReadUnbuffered(out, size); }   // the way in: the method is private
unsigned long CCompressorZlib::DecompressStream(void* to, unsigned long size, bool& end) { ++g_calls; g_self = this; g_to = to; g_size = size; g_end = end; end = true; return g_produce; }
int main()
{
    static long object[9]; static char zlib[4]; object[8] = reinterpret_cast<long>(zlib);
    CCompressedMemoryDataInputStream* stream = reinterpret_cast<CCompressedMemoryDataInputStream*>(object);
    CAFile::SetErrorCallback(OnError); g_end = true;
    g_produce = 16; stream->CCompressedMemoryDataInputStream::SetPosition(16);
    CHECK(g_calls == 1 && g_self == zlib && g_to == out && g_size == 16 && !g_end && g_errors == 0);
    g_produce = 15; stream->CCompressedMemoryDataInputStream::SetPosition(16); CHECK(g_errors == 1);
    CAFile::SetErrorCallback(0); stream->CCompressedMemoryDataInputStream::SetPosition(16); CHECK(g_errors == 1 && g_calls == 3);
    std::printf("00994a40_TEST PASS\\n");
    return 0;
}
''')
