// Behaviour test of 0x00C48640, run on the object of the row: the worker, then a thread object with the decoder, a stack of 0x3000 and flags 0; no memory is reported with file and line
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#include "libpk/CASyncDecoder.h"
#include "libpk/PKCProtectionInstance.h"
#define ROW "00c48640"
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
// the stack below every call of the row's function is filled with 0x5A: a start value that it does not store is noticed
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*g_fill)() = FillStack;
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
#include <new>
struct PKCThreadParams { unsigned long a; long b; }; class PKCThreadManager { public: PKCThreadManager(void* owner, const PKCThreadParams* p); };
static void* g_owner; static long g_p[2]; static int g_fail; static long g_mem[3]; static unsigned g_size; PKCThreadManager::PKCThreadManager(void* owner, const PKCThreadParams* p) { CHECK(this == (void*)g_mem); g_owner = owner; g_p[0] = p->a; g_p[1] = p->b; Step("t"); }
void* __cdecl operator new(unsigned int size) { g_size = size; Step("n"); return g_fail ? 0 : g_mem; } void __cdecl operator delete(void*) { }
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
static const void* g_a[8]; PKCCriticalSection::PKCCriticalSection() { Throw(); g_a[0] = this; (void)("l"); } PKCCriticalSection::~PKCCriticalSection() { g_a[1] = this; (void)("L"); }
static long g_c[2]; PKCSemaphore::PKCSemaphore(long a, long b) { g_a[2] = this; g_c[0] = a; g_c[1] = b; (void)("s"); } PKCSemaphore::~PKCSemaphore() { g_a[3] = this; (void)("S"); }
static long g_cap; template<> PKCStaticQueue<SDecoderMessage>::PKCStaticQueue(long c) { Throw(); g_a[4] = this; g_cap = c; (void)("q"); } template<> PKCStaticQueue<SDecoderMessage>::~PKCStaticQueue() { g_a[5] = this; (void)("Q"); }
template<> SDecoderMessage PKCStaticQueue<SDecoderMessage>::Pop() { return SDecoderMessage(); } template<> long PKCStaticQueue<SDecoderMessage>::Push(const SDecoderMessage*) { return 0; } template<> unsigned long PKCStaticQueue<SDecoderMessage>::GetCount() { return 0; } template<> long PKCStaticQueue<SDecoderMessage>::IsFull() { return 0; }
SDecoderMessage::SDecoderMessage() { } SDecoderMessage::~SDecoderMessage() { } template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { }
template<> PKCMailbox<SDecoderMessage>::PKCMailbox(PKCQueue<SDecoderMessage>*, long) : m_available(0, 0) { }
static const void* g_w; CASyncDecoderWorker::CASyncDecoderWorker() : m_queue(1), m_requests(0, 1) { Throw(); g_w = this; memset(this, 0x55, sizeof *this); Step("w"); } CASyncDecoderWorker::~CASyncDecoderWorker() { g_w = this; Step("W"); }
static int g_runs; void CASyncDecoderWorker::Run() { ++g_runs; }
int main()
{
    long raw[16]; memset(raw, 0x55, sizeof raw); g_fill(); void* p = new (raw) CASyncDecoder; ORDER("wnt"); CHECK(p == raw && g_w == raw && raw[14] == (long)g_mem && g_size == 12 && g_owner == raw && g_p[0] == 0x3000 && g_p[1] == 0 && !g_breaks); CHECK(raw[0] == 0x55555555); CHECK(raw[15] == 0x55555555);   // the word behind the object
    g_fail = 1; g_fill(); new (raw) CASyncDecoder; ORDER("wn"); CHECK(raw[14] == 0 && g_hooks == 1 && g_breaks == 1); CHECK(!strcmp(g_line, ".\\CASyncDecoder.cpp(193) : EMEM\n")); THROWS(new (raw) CASyncDecoder);
    if (g_bad) { printf("00c48640_TEST FAIL\n"); return 1; }
    printf("00c48640_TEST PASS\n");
    return 0;
}
