// Behaviour test of 0x00C885C0, run on the object of the row: the Ogg file at +0x80 is closed when it was opened, then the reader at +4 is destroyed; also on an exception
#define ROW "00c885c0"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
#include <setjmp.h>
#pragma warning(disable : 4611)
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
struct PKCBufferedReaderParams { unsigned long m_words[3]; }; struct SAudioBuffer; struct OggVorbis_File { __int64 m_body[0x2c0 / 8]; }; struct vorbis_comment; struct vorbis_info;
class PKCBufferedReader { public: PKCBufferedReader(void*, const PKCBufferedReaderParams&); ~PKCBufferedReader(); long m_body[0x1c]; };
class IAudioStream { public: virtual ~IAudioStream() { } virtual long GetLength() = 0; virtual long Seek(unsigned long, bool) = 0; virtual long Read(SAudioBuffer*, unsigned long) = 0; virtual long GetRate() = 0; virtual long GetState() = 0; };
class COggVorbisStream : public IAudioStream { public: COggVorbisStream(void*, const PKCBufferedReaderParams&); virtual ~COggVorbisStream(); virtual long GetLength(); virtual long Seek(unsigned long, bool); virtual long Read(SAudioBuffer*, unsigned long); virtual long GetRate(); virtual long GetState(); PKCBufferedReader m_reader; long m_valid, m_opened; OggVorbis_File m_vf; };
static long g_s[0x340 / 4]; static void* g_freed; void __cdecl operator delete(void* p) { g_freed = p; Step("d"); }
PKCBufferedReader::PKCBufferedReader(void*, const PKCBufferedReaderParams&) { } static int g_burst; static void Burst(int n) { if (g_burst == n) { g_burst = 0; throw 4; } }   // the destructor of one member throws when it is through
PKCBufferedReader::~PKCBufferedReader() { CHECK((void*)this == g_s + 1); Step("r"); Burst(1); }
long COggVorbisStream::GetLength() { return 1; } long COggVorbisStream::Seek(unsigned long, bool) { return 2; } long COggVorbisStream::Read(SAudioBuffer*, unsigned long) { return 3; } long COggVorbisStream::GetRate() { return 4; } long COggVorbisStream::GetState() { return 5; }
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
static long g_own; extern "C" int __fastcall ov_clear(OggVorbis_File* f) { CHECK((void*)f == g_s + 32 && ((IAudioStream*)g_s)->GetLength() == 1); g_own = g_s[0]; Step("o"); Throw(); return 0; } struct Holder { COggVorbisStream part; ~Holder() { } };
int main()
{
    g_s[30] = 0; Dirty((Holder*)g_s)->~Holder(); ORDER("r"); g_s[30] = 1; Dirty((Holder*)g_s)->~Holder(); ORDER("or"); UNW(Dirty((Holder*)g_s)->~Holder(), "or"); CHECK(g_s[0] != 0 && g_s[0] != g_own);   // the table of the interface stands in the object at the end
    { jmp_buf before, after; setjmp(before); Dirty((Holder*)g_s)->~Holder(); setjmp(after); CHECK(g_s[0] != g_own); ORDER("or"); CHECK(!memcmp((long*)before + 1, (long*)after + 1, 12)); }   // ebx, edi and esi are those of the caller
    { int caught = 0; g_burst = 1; try { Dirty((Holder*)g_s)->~Holder(); } catch (int) { caught = 1; } CHECK(caught && g_s[0] != g_own); ORDER("or"); }
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c885c0_TEST FAIL\n"); return 1; }
    printf("00c885c0_TEST PASS\n");
    return 0;
}
