// Behaviour test of 0x00C88870, run on the object of the row: the destructor runs; the memory is given back only when bit 0 of the argument is set; the object is the answer. The class table comes from the constructor in the same object
#include <new>
#define ROW "00c88870"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*Fill)() = FillStack; template <class P> static P Dirty(P p) { Fill(); return p; }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
typedef void* (__fastcall* PFNDELETE)(void* self, int unused, unsigned int flags);
struct PKCBufferedReaderParams { unsigned long m_words[3]; }; struct SAudioBuffer; struct OggVorbis_File { __int64 m_body[0x2c0 / 8]; }; struct vorbis_comment; struct vorbis_info;
class PKCBufferedReader { public: PKCBufferedReader(void*, const PKCBufferedReaderParams&); ~PKCBufferedReader(); long m_body[0x1c]; };
class IAudioStream { public: virtual ~IAudioStream() { } virtual long GetLength() = 0; virtual long Seek(unsigned long, bool) = 0; virtual long Read(SAudioBuffer*, unsigned long) = 0; virtual long GetRate() = 0; virtual long GetState() = 0; };
class COggVorbisStream : public IAudioStream { public: COggVorbisStream(void*, const PKCBufferedReaderParams&); virtual ~COggVorbisStream(); virtual long GetLength(); virtual long Seek(unsigned long, bool); virtual long Read(SAudioBuffer*, unsigned long); virtual long GetRate(); virtual long GetState(); PKCBufferedReader m_reader; long m_valid, m_opened; OggVorbis_File m_vf; };
static long g_s[0x340 / 4]; static void* g_freed; void __cdecl operator delete(void* p) { g_freed = p; Step("d"); }
PKCBufferedReader::PKCBufferedReader(void*, const PKCBufferedReaderParams&) { } PKCBufferedReader::~PKCBufferedReader() { CHECK((void*)this == g_s + 1); Step("r"); }
COggVorbisStream::~COggVorbisStream() { CHECK((void*)this == g_s); Step("~"); } long COggVorbisStream::GetLength() { return 1; } long COggVorbisStream::Seek(unsigned long, bool) { return 2; } long COggVorbisStream::Read(SAudioBuffer*, unsigned long) { return 3; } long COggVorbisStream::GetRate() { return 4; } long COggVorbisStream::GetState() { return 5; }
extern "C" int __fastcall ov_open_callbacks(void*, OggVorbis_File*, char*, long) { return -1; } extern "C" long __fastcall ov_seekable(OggVorbis_File*) { return 0; } extern "C" vorbis_comment* __fastcall ov_comment(OggVorbis_File*, int) { return 0; } extern "C" vorbis_info* __fastcall ov_info(OggVorbis_File*, int) { return 0; }
int main()
{
    PKCBufferedReaderParams params; memset(&params, 0, sizeof(params)); new ((void*)g_s) COggVorbisStream(0, params); g_log[0] = 0; void** table = *(void***)g_s; PFNDELETE f = (PFNDELETE)table[0];
    CHECK((Fill(), f(g_s, 0, 0)) == g_s); ORDER("~r"); CHECK(!g_freed); CHECK((Fill(), f(g_s, 0, 1)) == g_s); ORDER("~rd"); CHECK(g_freed == g_s); g_freed = 0; CHECK((Fill(), f(g_s, 0, 2)) == g_s); ORDER("~r"); CHECK(!g_freed); CHECK((Fill(), f(g_s, 0, 3)) == g_s); ORDER("~rd");
    *(void***)g_s = table; CHECK(((IAudioStream*)g_s)->GetLength() == 1); CHECK(((long (__fastcall*)(void*, int, SAudioBuffer*, unsigned long))table[3])(g_s, 0, 0, 0) == 3);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c88870_TEST FAIL\n"); return 1; }
    printf("00c88870_TEST PASS\n");
    return 0;
}
