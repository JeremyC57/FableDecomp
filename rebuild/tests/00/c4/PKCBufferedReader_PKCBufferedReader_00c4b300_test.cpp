// Behaviour test of 0x00C4B300, run on the object of the row: the words of the segment, a free mark for every buffer, the memory of all buffers and the size of the source; four faults are reported with file and line
#define ROW "00c4b300"
#include <stdio.h>
#include <string.h>
#include <stddef.h>
static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[256]; static void Step(const char* s) { strcat(g_log, s); }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("order %s\n", g_log); g_log[0] = 0; } while (0)
static long W(const void* p, unsigned offset) { return *(const long*)((const char*)p + offset); }
static float F(const void* p, unsigned offset) { return *(const float*)((const char*)p + offset); }
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
#include <new>
static char g_empty[1]; char* _afxPchNil = g_empty; static char g_line[400]; static int g_hooks, g_breaks, g_freed;
class CString { public: char* m_pchData; CString() : m_pchData(_afxPchNil) { } ~CString(); CString& __fastcall operator<<(const char* text); CString& __fastcall operator<<(long value); CString& __fastcall operator<<(unsigned long value); };
static void Add(CString* s, const char* t) { if (s->m_pchData == _afxPchNil) { g_line[0] = 0; s->m_pchData = g_line; } strcat(g_line, t); }
CString::~CString() { ++g_freed; }
CString& __fastcall CString::operator<<(const char* text) { Add(this, text); return *this; }
CString& __fastcall CString::operator<<(long value) { char b[16]; sprintf(b, "%ld", value); Add(this, b); return *this; }
CString& __fastcall CString::operator<<(unsigned long value) { char b[16]; sprintf(b, "%lu", value); Add(this, b); return *this; }
struct CDebugBreak { CDebugBreak(); }; CDebugBreak::CDebugBreak() { ++g_breaks; }
static void __fastcall Hook(const char* text) { ++g_hooks; CHECK(text == g_line); CHECK(!g_breaks); }
void (__fastcall* g_pfnAssertHook)(const char* text) = Hook;
struct SStreamSegment { unsigned long granularity, behind, ahead; }; template<class T> class PKCStaticQueue { public: PKCStaticQueue(long capacity); ~PKCStaticQueue(); long word[5]; }; class PKCMailbox { public: PKCMailbox(void* queue, long capacity); long word[8]; };
class PKCCriticalSection { public: ~PKCCriticalSection(); }; class PKCSemaphore { public: ~PKCSemaphore(); };
class PKCBufferedReader { public: PKCBufferedReader(void* source, const SStreamSegment& segment); ~PKCBufferedReader(); virtual void OnReadComplete(bool success, unsigned char* id); void ReturnAllBuffers(); };
static int g_done; void PKCBufferedReader::OnReadComplete(bool success, unsigned char* id) { g_done = success && *id == 9; }
static const void* g_a[4]; PKCSemaphore::~PKCSemaphore() { g_a[0] = this; Step("S"); } PKCCriticalSection::~PKCCriticalSection() { g_a[1] = this; Step("L"); } template<> PKCStaticQueue<unsigned long>::~PKCStaticQueue() { g_a[2] = this; Step("Q"); }
static long g_cap[2]; static const void* g_q; template<> PKCStaticQueue<unsigned long>::PKCStaticQueue(long c) { Throw(); g_a[3] = this; g_cap[0] = c; Step("q"); } PKCMailbox::PKCMailbox(void* q, long c) { g_a[0] = this; g_q = q; g_cap[1] = c; Step("m"); }
static unsigned char g_heap[2][8192]; static int g_n, g_fail; static unsigned g_size[2]; void* __cdecl operator new(unsigned int size) { int k = g_n++ & 1; g_size[k] = size; memset(g_heap[k], 0x66, 8192); return g_fail == k + 1 ? 0 : g_heap[k]; } void __cdecl operator delete(void*) { }
class Source { public: virtual bool GetSize(unsigned long* size) { *size = 1234; return ok; } bool ok; };
int main()
{
    static long raw[0x74 / 4]; memset(raw, 0x55, sizeof raw); Source s; s.ok = true; SStreamSegment g = { 512, 2, 6 }; void* p = new (raw) PKCBufferedReader(&s, g); CHECK(p == raw); ORDER("qm"); CHECK(g_a[3] == raw + 13 && g_a[0] == raw + 18 && g_q == raw + 13 && g_cap[0] == 8 && g_cap[1] == 8 && !g_breaks);
    CHECK(raw[1] == (long)g_heap[0] && raw[2] == 512 && raw[3] == 6 && raw[4] == 2 && raw[5] == 8 && raw[6] == (long)&s && raw[7] == (long)g_heap[1] && raw[8] == 1234); CHECK(!raw[9] && !raw[10] && !raw[11] && !raw[12] && !raw[26] && !raw[27] && raw[28] == 0x55555555); CHECK(g_size[0] == 8 && g_size[1] == 4096);
    for (int i = 0; i < 8; ++i) CHECK(g_heap[0][i] == 0xff); CHECK(g_heap[0][8] == 0x66); unsigned char id = 9; void (__fastcall* slot)(void*, int, bool, unsigned char*) = *(void (__fastcall**)(void*, int, bool, unsigned char*))raw[0]; slot(raw, 0, true, &id); CHECK(g_done);
    s.ok = false; g.granularity = 16; g.behind = 200; g.ahead = 55; new (raw) PKCBufferedReader(&s, g); CHECK(raw[8] == 0 && g_breaks == 1 && g_hooks == 1 && !strcmp(g_line, ".\\PKCBufferedReader.cpp(34) : Error: Num buffers must be less than 255 and non zero (255)\n")); g.ahead = 54; g_breaks = 0; new (raw) PKCBufferedReader(&s, g); CHECK(!g_breaks);
    g.behind = g.ahead = 0; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && !strcmp(g_line, ".\\PKCBufferedReader.cpp(34) : Error: Num buffers must be less than 255 and non zero (0)\n")); g_breaks = 0; g.granularity = 0; g.behind = 1; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && !strcmp(g_line, ".\\PKCBufferedReader.cpp(35) : Error: Granularity cannot be 0\n"));
    g_breaks = 0; g.granularity = 16; g_fail = 2; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && !raw[7] && !strcmp(g_line, ".\\PKCBufferedReader.cpp(44) : Error: EMEM\n")); g_breaks = 0; g_pfnAssertHook = 0; int hooks = g_hooks; g_fail = 0; g.granularity = 0; new (raw) PKCBufferedReader(&s, g); CHECK(g_breaks == 1 && g_hooks == hooks);
    g_log[0] = 0; THROWS(new (raw) PKCBufferedReader(&s, g));
    if (g_bad) { printf("00c4b300_TEST FAIL\n"); return 1; }
    printf("00c4b300_TEST PASS\n");
    return 0;
}
