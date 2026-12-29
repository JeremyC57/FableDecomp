// Behaviour test of 0x00C88780, the parent of the unwind row 0x0121685D, run on the object of the row: the reader is made, the file opened over it; valid only when it opens, can be searched and every link has two channels; opened is set in every case
#include <new>
#define ROW "0121685d"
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
static int g_fuse, g_text; static void Fuse() { if (g_fuse && !--g_fuse) throw 2; }   // the callee at which the fuse has burnt down throws
static int Cnt(char c) { int n = 0; for (const char* p = g_log; *p; ++p) n += *p == c; return n; }
#define SWEEP(call, gone, most) do { int k = 1; for (; k <= most; ++k) { int caught = 0; g_log[0] = 0; g_fuse = k; try { call; } catch (int) { caught = 1; } if (g_fuse) { g_fuse = 0; break; } if (!caught || !(gone)) printf("throw at callee %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 2); g_log[0] = 0; } while (0)
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
struct PKCBufferedReaderParams { unsigned long m_words[3]; }; struct SAudioBuffer; struct OggVorbis_File { __int64 m_body[0x2c0 / 8]; }; struct vorbis_comment; struct vorbis_info;
class PKCBufferedReader { public: PKCBufferedReader(void*, const PKCBufferedReaderParams&); ~PKCBufferedReader(); long m_body[0x1c]; };
class IAudioStream { public: virtual ~IAudioStream() { } virtual long GetLength() = 0; virtual long Seek(unsigned long, bool) = 0; virtual long Read(SAudioBuffer*, unsigned long) = 0; virtual long GetRate() = 0; virtual long GetState() = 0; };
class COggVorbisStream : public IAudioStream { public: COggVorbisStream(void*, const PKCBufferedReaderParams&); virtual ~COggVorbisStream(); virtual long GetLength(); virtual long Seek(unsigned long, bool); virtual long Read(SAudioBuffer*, unsigned long); virtual long GetRate(); virtual long GetState(); PKCBufferedReader m_reader; long m_valid, m_opened; OggVorbis_File m_vf; };
static long g_s[0x340 / 4]; static void* g_freed; void __cdecl operator delete(void* p) { g_freed = p; Step("d"); }
static PKCBufferedReaderParams g_par; PKCBufferedReader::PKCBufferedReader(void* source, const PKCBufferedReaderParams& p) { Fuse(); CHECK((void*)this == g_s + 1 && source == (void*)0x77 && &p == &g_par); Step("R"); } PKCBufferedReader::~PKCBufferedReader() { CHECK((void*)this == g_s + 1); Step("r"); }
COggVorbisStream::~COggVorbisStream() { CHECK((void*)this == g_s); Step("~"); } long COggVorbisStream::GetLength() { return 1; } long COggVorbisStream::Seek(unsigned long, bool) { return 2; } long COggVorbisStream::Read(SAudioBuffer*, unsigned long) { return 3; } long COggVorbisStream::GetRate() { return 4; } long COggVorbisStream::GetState() { return 5; }
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
struct vorbis_comment { char** texts; }; struct vorbis_info { int version, channels; }; static int g_open, g_seek, g_ch[3]; static char* g_texts[3] = { "a", "b", 0 }; static vorbis_comment g_vc = { g_texts }; static vorbis_info g_vi[4];
#define FILE_ CHECK((void*)f == g_s + 32)
extern "C" int __fastcall ov_open_callbacks(void* source, OggVorbis_File* f, char* initial, long bytes) { Fuse(); FILE_; CHECK(source == g_s + 1 && !initial && !bytes && g_s[29] == 0); Step("o"); Throw(); return g_open; } extern "C" long __fastcall ov_seekable(OggVorbis_File* f) { Fuse(); FILE_; Step("s"); return g_seek; } extern "C" vorbis_comment* __fastcall ov_comment(OggVorbis_File* f, int link) { Fuse(); FILE_; CHECK(link == -1); Step("c"); return &g_vc; } extern "C" vorbis_info* __fastcall ov_info(OggVorbis_File* f, int link) { Fuse(); FILE_; CHECK(link >= -1 && link < 3); char b[2] = { (char)(link < 0 ? 'i' : '0' + link), 0 }; Step(b); g_vi[link + 1].channels = link < 0 ? 9 : g_ch[link]; return &g_vi[link + 1]; }
static void Run(int links) { memset(g_s, 0x55, sizeof g_s); g_s[32 + 0x34 / 4] = links; CHECK(new (Dirty((void*)g_s)) COggVorbisStream((void*)0x77, g_par) == (void*)g_s); CHECK(g_s[30] == 1 && g_s[31] == 0x55555555); }
int main()
{
    g_ch[0] = g_ch[1] = g_ch[2] = 2; g_seek = 1; Run(3); ORDER("Rosci012"); CHECK(g_s[29] == 1); Run(0); ORDER("Rosci"); CHECK(g_s[29] == 1); g_ch[1] = 1; Run(3); ORDER("Rosci01"); CHECK(!g_s[29]); g_seek = 0; Run(3); ORDER("Ros"); CHECK(!g_s[29]); g_open = -1; Run(3); ORDER("Ro"); CHECK(!g_s[29]); CHECK(((IAudioStream*)g_s)->GetLength() == 1 && ((IAudioStream*)g_s)->GetState() == 5); UNW(Run(3), "Ror");
    Run(3); { long own = g_s[0]; int caught = 0; g_fuse = 1; try { new (Dirty((void*)g_s)) COggVorbisStream((void*)0x77, g_par); } catch (int) { caught = 1; } CHECK(caught && g_s[0] != own); }   // the reader throws: the table of the interface stands in the object again
    SWEEP(Run(3), Cnt('R') == Cnt('r'), 40);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("0121685d_TEST FAIL\n"); return 1; }
    printf("0121685d_TEST PASS\n");
    return 0;
}
