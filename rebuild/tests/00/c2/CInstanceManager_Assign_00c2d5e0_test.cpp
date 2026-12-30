// Behaviour test of 0x00C2D5E0, run on the object of the row: fade all out, then the first idle instance starts the request; without one the quietest is faded to 0 and the request is kept
#define FABLE_RETAIL_PKCAUTODELETEARRAY_ELEMENTS
#define FABLE_RETAIL_PKCWIDESTRING_LIFETIME
#define FABLE_RETAIL_PKCWIDESTRING_BUFFER
#define FABLE_RETAIL_PKCWIDESTRING_TEXT_OPERATORS
#define FABLE_RETAIL_PKCAUTODELETEARRAY_CTOR_DECL
#include "libpk/PKCWideString.h"
#define ROW "00c2d5e0"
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
class CInstance { public: bool IsIdle() const; }; struct SThemeRequest; struct CInterpolatedFloat { void SetTarget(float target, float time); };
struct CInstanceManager { void FadeOutAll(float time); CInstance* FindQuietestInstance(); void UseInstance(unsigned int index, const SThemeRequest* request); void Assign(float fadeTime, const SThemeRequest* request); };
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
static long g_m[0x344 / 4]; static bool g_idle[2]; static float g_fade; static long g_started = -1; static const void* g_req; static const void* g_soft; static float g_target = 9, g_time = 9; static CInstance* g_quiet; static const void* g_from; static const void* g_to;
void CInstanceManager::FadeOutAll(float time) { Throw(); CHECK(this == (void*)g_m); g_fade = time; Step("f"); } CInstance* CInstanceManager::FindQuietestInstance() { Step("q"); return g_quiet; }
void CInstanceManager::UseInstance(unsigned int index, const SThemeRequest* request) { g_started = index; g_req = request; Step("s"); }
bool CInstance::IsIdle() const { Step("i"); return g_idle[((char*)this - (char*)g_m - 0x18) / 0x180]; } void CInterpolatedFloat::SetTarget(float target, float time) { g_soft = this; g_target = target; g_time = time; Step("v"); }
PKCWideString& PKCWideString::operator=(const PKCWideString& other) { g_to = this; g_from = &other; Step("n"); return *this; }
int main()
{
    CInstanceManager* m = (CInstanceManager*)g_m; long q[7] = { 10, 11, 12, 13, 14, 15, 16 }; const SThemeRequest* r = (const SThemeRequest*)q; g_m[0x318 / 4] = 5; g_idle[1] = true;
    m->Assign(1.5f, r); ORDER("fiis"); CHECK(g_fade == 1.5f && g_started == 1 && g_req == q && g_m[0x318 / 4] == 1 && !g_m[0x33c / 4]); g_idle[0] = true; m->Assign(0.5f, r); ORDER("fis"); CHECK(g_started == 0 && g_m[0x318 / 4] == 0);
    g_idle[0] = g_idle[1] = false; g_quiet = (CInstance*)((char*)g_m + 0x198); g_m[0x318 / 4] = 1; m->Assign(2.0f, r); ORDER("fiiqvn"); CHECK((char*)g_soft == (char*)g_quiet + 0x138 && g_target == 0 && g_time == 0); CHECK(((char*)g_m)[0x33c] == 1 && g_m[0x318 / 4] == 1);
    CHECK(g_from == q + 1 && g_to == (char*)g_m + 0x324); CHECK(W(g_m, 0x320) == 10 && W(g_m, 0x324) == 0 && W(g_m, 0x32c) == 13 && W(g_m, 0x330) == 14 && W(g_m, 0x334) == 15 && W(g_m, 0x338) == 16); CHECK(!g_hooks && !g_breaks); THROWS(m->Assign(1.0f, r)); CHECK(!g_freed);
    if (g_bad) { printf("00c2d5e0_TEST FAIL\n"); return 1; }
    printf("00c2d5e0_TEST PASS\n");
    return 0;
}
