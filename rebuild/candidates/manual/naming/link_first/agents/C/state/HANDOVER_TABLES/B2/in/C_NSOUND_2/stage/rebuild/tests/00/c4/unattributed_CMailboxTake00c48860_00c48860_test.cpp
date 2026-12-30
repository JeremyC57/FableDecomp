// Behaviour test of 0x00C48860, run on the object of the row: wait, lock, count, take the oldest message, unlock; an empty queue is reported with file and line and asked all the same
#include "libpk/CASyncDecoder.h"
#include "libpk/PKCProtectionInstance.h"
#define ROW "00c48860"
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
struct FQueue : public PKCQueue<SDecoderMessage> { long full; unsigned long count; const void* pushed; virtual SDecoderMessage Pop() { Step("p"); return SDecoderMessage(42); } virtual long Push(const SDecoderMessage* item) { Step("u"); pushed = item; return 0; } virtual unsigned long GetCount() { Step("n"); return count; } virtual long IsFull() { Step("f"); return full; } };
static const void* g_sec; PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* s) { Throw(); g_sec = s; Step("("); } PKCProtectionInstance::~PKCProtectionInstance() { Step(")"); }
static const void* g_sem; void PKCSemaphore::Wait() { Throw(); g_sem = this; Step("w"); } void PKCSemaphore::Release() { g_sem = this; Step("r"); }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { Data = 0; Count = 0; } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } PKCWideString::PKCWideString(const PKCWideString&) { }
int main()
{
    FQueue q; q.count = 1; long raw[8] = { 0 }; raw[6] = (long)&q; PKCMailbox<SDecoderMessage>* box = (PKCMailbox<SDecoderMessage>*)raw; { SDecoderMessage m = box->Receive(); CHECK(m.m_type == 42); } ORDER("w(np)"); CHECK(g_sec == raw && g_sem == raw + 7 && !g_hooks && !g_breaks);
    q.count = 0; { SDecoderMessage m = box->Receive(); CHECK(m.m_type == 42); } ORDER("w(np)"); CHECK(g_hooks == 1 && g_breaks == 1 && g_freed == 1); CHECK(!strcmp(g_line, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCMailbox.h(63) : the queue is out of step with the mailbox handler\n"));
    g_breaks = 0; g_pfnAssertHook = 0; { SDecoderMessage m = box->Receive(); } CHECK(g_hooks == 1 && g_breaks == 1); THROWS(box->Receive());
    if (g_bad) { printf("00c48860_TEST FAIL\n"); return 1; }
    printf("00c48860_TEST PASS\n");
    return 0;
}
