// Behaviour test of 0x00C48E00, run on the object of the row: the oldest message is copied out, the open arguments by their copy constructor, and the number goes down; an empty queue is reported with file and line
#define FABLE_RETAIL_SDECODERMESSAGE_CTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_DTOR_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_ASSIGN_DECL
#define FABLE_RETAIL_SOPENARGS_COPY_DECL
#define FABLE_RETAIL_SDECODERMESSAGE_COPY_EXPANDED
#include "libpk/CASyncDecoder.h"
#define ROW "00c48e00"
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
static long g_sum; SDecoderMessage::SDecoderMessage() { m_type = 7; Step("c"); } static const void* g_dead; SDecoderMessage::~SDecoderMessage() { g_dead = this; g_sum += (long)this; Step("x"); }
template<> PKCAutoDeleteArray<unsigned short>::PKCAutoDeleteArray() { } PKCWideString::~PKCWideString() { } template<> PKCAutoDeleteArray<unsigned short>::~PKCAutoDeleteArray() { }
template<> long PKCStaticQueue<SDecoderMessage>::Push(const SDecoderMessage*) { Step("1"); return 0; } template<> unsigned long PKCStaticQueue<SDecoderMessage>::GetCount() { Step("2"); return 0; } template<> long PKCStaticQueue<SDecoderMessage>::IsFull() { Step("3"); return 0; }
static unsigned char g_raw[0x14]; static PKCStaticQueue<SDecoderMessage>* Q(long cap, void* slots, long used, long write) { long* w = (long*)g_raw; w[0] = 0; w[1] = cap; w[2] = (long)slots; w[3] = used; w[4] = write; return (PKCStaticQueue<SDecoderMessage>*)w; }
static const void* g_from; SOpenArgs::SOpenArgs() { } SOpenArgs::SOpenArgs(const SOpenArgs& other) { Throw(); g_from = &other; long* w = (long*)this; for (int i = 0; i < 7; ++i) w[i] = 500 + i; Step("a"); } PKCWideString::PKCWideString(const PKCWideString&) { }
int main()
{
    static long slots[4 * 16]; for (int i = 0; i < 64; ++i) slots[i] = 1000 + i; PKCStaticQueue<SDecoderMessage>* q = Q(4, slots, 2, 0); { SDecoderMessage m = q->PKCStaticQueue<SDecoderMessage>::Pop(); long* w = (long*)&m; CHECK(w[0] == 1032); for (int i = 1; i < 16; ++i) CHECK(w[i] == (i < 8 ? 499 + i : 1032 + i)); }
    CHECK(!strncmp(g_log, "a", 1)); CHECK(g_from == slots + 33 && ((long*)g_raw)[3] == 1 && ((long*)g_raw)[4] == 0 && !g_hooks && !g_breaks); Q(4, slots, 0, 0); { SDecoderMessage m = q->PKCStaticQueue<SDecoderMessage>::Pop(); } CHECK(g_hooks == 1 && g_breaks == 1 && ((long*)g_raw)[3] == -1);
    CHECK(!strcmp(g_line, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCStaticQueue.h(67) : Nothing in this queue - you should have checked first!\n")); THROWS(Q(4, slots, 2, 0)->PKCStaticQueue<SDecoderMessage>::Pop()); CHECK(g_hooks == 1);
    if (g_bad) { printf("00c48e00_TEST FAIL\n"); return 1; }
    printf("00c48e00_TEST PASS\n");
    return 0;
}
