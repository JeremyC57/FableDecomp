// Behaviour test of 0x00C169D0, run on the object of the row: the same count changes nothing; 0 frees; a new count keeps the elements that fit; no memory is reported with file and line
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#include "libpk/PKCWideString.h"
#define ROW "00c169d0"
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
static char g_heap[4][64]; static int g_news, g_dels, g_fail; static void* g_last; static unsigned g_size;
void* __cdecl operator new(unsigned int size) { Throw(); g_size = size; if (g_fail) return 0; memset(g_heap[g_news & 3], 0x66, 64); return g_heap[g_news++ & 3]; }
void __cdecl operator delete(void* p) { ++g_dels; g_last = p; }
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
int main()
{
    long raw[2] = { 0, 0 }; PKCAutoDeleteArray<unsigned short>* a = (PKCAutoDeleteArray<unsigned short>*)raw; a->Resize(0); CHECK(!g_news && !g_dels);
    a->Resize(3); CHECK(g_news == 1 && g_size == 6 && !g_dels && raw[0] == (long)g_heap[0] && raw[1] == 3); unsigned short* d = (unsigned short*)raw[0]; d[0] = 1; d[1] = 2; d[2] = 3; d[3] = d[4] = 0x1234;   // the two behind the end must stay behind
    a->Resize(3); CHECK(g_news == 1); a->Resize(5); CHECK(g_news == 2 && g_size == 10 && g_dels == 1 && g_last == g_heap[0] && raw[1] == 5); d = (unsigned short*)raw[0]; CHECK((char*)d == g_heap[1] && d[0] == 1 && d[1] == 2 && d[2] == 3 && d[3] == 0x6666);
    a->Resize(2); d = (unsigned short*)raw[0]; CHECK(g_news == 3 && g_dels == 2 && raw[1] == 2 && d[0] == 1 && d[1] == 2 && d[2] == 0x6666);
    a->Resize(0); CHECK(g_news == 3 && g_dels == 3 && g_last == g_heap[2] && raw[0] == 0 && raw[1] == 0); CHECK(!g_hooks && !g_breaks);
    g_fail = 1; a->Resize(4); CHECK(g_hooks == 1 && g_breaks == 1 && g_freed == 1 && raw[0] == 0 && raw[1] == 4); CHECK(!strcmp(g_line, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDeleteArray.h(57) : EMEM\n"));
    raw[1] = 0; g_breaks = 0; g_pfnAssertHook = 0; a->Resize(1); CHECK(g_hooks == 1 && g_breaks == 1); raw[0] = raw[1] = 0; THROWS(a->Resize(2)); CHECK(g_freed == 2 && g_hooks == 1 && raw[0] == 0);
    if (g_bad) { printf("00c169d0_TEST FAIL\n"); return 1; }
    printf("00c169d0_TEST PASS\n");
    return 0;
}
