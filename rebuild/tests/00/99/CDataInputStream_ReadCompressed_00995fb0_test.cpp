// Behaviour test for CDataInputStream::ReadCompressed (0x00995FB0); runs the row's own code: a short count (-1 escapes to a long one), a positive count
// reads that many bytes, unpacks size - 3 of them and reads the last three raw; a count of 0 or less reads the block raw; a size of 0 reads nothing.
#define FABLE_RETAIL_CAFILE_SETCALLBACKS   // CAFile::SetErrorCallback, for this test
#include "../src/compiled/00/99/CDataInputStream_ReadCompressed_00995fb0.cpp"      // the row's own code
#include <cstdio>
#include <cstring>
#include <cstdlib>
static long g_overflows; static const unsigned char* g_next;       // the source behind the current chunk
void CDataInputStream::ReadWithSrcChunkOverflow(unsigned char* to, long size) { ++g_overflows; std::memcpy(to, g_next, size); g_next += size; StreamPos += size; }
struct SStream {                                            // the six dwords of the object: table, position, size, source, chunk position, bytes left
    long m[6];
    SStream(const void* source, long size) { std::memset(m, 0, sizeof m); m[2] = m[5] = size; m[3] = reinterpret_cast<long>(source); }
    CDataInputStream& Get() { return reinterpret_cast<CDataInputStream&>(*this); }
};
#define CHECK(x) if (!(x)) { std::printf("00995fb0 FAIL: %s\n", #x); return 1; }
template<class T> CArray<T>::CArray(unsigned int n) : std::vector<T>(n) { }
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
    CHECK(std::memcmp(out, "\x0b\x15\x07\x08\x09\x55", 6) == 0 && g_unpacked == 1 && g_packed == 2 && g_wanted == 5 && g_work == 0);
    CHECK(g_errors == 0 && s.m[1] == 7 && s.m[5] == 1 && s.m[3] == reinterpret_cast<long>(a + 7) && g_overflows == 0);
    static const unsigned char b[] = { 0xff, 0xff, 1, 0, 0, 0, 40, 5, 6, 7 };   // the long count; one byte unpacked where two are expected: an error
    SStream t(b, sizeof b); READ(t, 5);
    CHECK(out[0] == 41 && out[1] == 0x55 && out[2] == 5 && out[4] == 7 && g_packed == 1 && g_errors == 1 && t.m[1] == 10);
    static const unsigned char c[] = { 0, 0, 1, 2, 3 };                          // count 0: raw
    SStream u(c, sizeof c); READ(u, 3);
    CHECK(std::memcmp(out, "\x01\x02\x03\x55", 4) == 0 && g_unpacked == 2 && u.m[1] == 5);
    static const unsigned char d[] = { 0xfe, 0xff, 4, 5 };                       // any other negative count: raw as well
    SStream v(d, sizeof d); READ(v, 2);
    CHECK(std::memcmp(out, "\x04\x05\x55", 3) == 0 && g_unpacked == 2 && v.m[1] == 4);
    static const unsigned char e[] = { 0, 0, 6 };                                // a size of one is read too
    SStream y(e, sizeof e); READ(y, 1);
    CHECK(out[0] == 6 && out[1] == 0x55 && y.m[1] == 3);
    SStream w(a, sizeof a); READ(w, 0); READ(w, -1);                             // nothing asked: nothing read
    CHECK(w.m[1] == 0 && w.m[5] == 8 && out[0] == 0x55 && g_unpacked == 2);
    SStream x(a, 4); g_next = a + 4; READ(x, 5);                                 // the chunk ends behind the packed bytes
    CHECK(std::memcmp(out, "\x0b\x15\x07\x08\x09\x55", 6) == 0 && g_overflows == 1 && x.m[1] == 7 && x.m[5] == 0 && g_errors == 1);
    std::printf("00995fb0_TEST PASS\n");
    return 0;
}
