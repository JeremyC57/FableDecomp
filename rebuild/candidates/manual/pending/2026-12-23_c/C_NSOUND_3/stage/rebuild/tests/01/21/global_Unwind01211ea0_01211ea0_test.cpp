// Behaviour test of 0x00C17740, the parent of the unwind row 0x01211EA0, run on the object of the row: the owned object; an empty owner is reported with file and line, and answered all the same
#define ROW "01211ea0"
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
// the first, second .. destructor of a lock or a text on the way throws when it is through: nothing is destroyed twice, everything else goes
static int g_late; static void Late() { if (g_late && !--g_late) throw 3; }
#define LATE(call, gone) do { int k = 1; for (;; ++k) { int caught = 0; g_log[0] = 0; g_late = k; try { call; } catch (int) { caught = 1; } if (g_late) { g_late = 0; break; } if (!caught || !(gone)) printf("throw in destructor %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > 1); g_log[0] = 0; } while (0)
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
static char g_empty[1]; char* _afxPchNil = g_empty; static char g_line[400]; static int g_hooks, g_breaks, g_freed;
class CString { public: char* m_pchData; CString() : m_pchData(_afxPchNil) { } ~CString(); CString& __fastcall operator<<(const char* text); CString& __fastcall operator<<(long value); CString& __fastcall operator<<(unsigned long value); };
static void Add(CString* s, const char* t) { g_text = 1; if (s->m_pchData == _afxPchNil) { g_line[0] = 0; s->m_pchData = g_line; } strcat(g_line, t); }
CString::~CString() { ++g_freed; CHECK(g_text == 1 && m_pchData == g_line); g_text = 0; Late(); }
CString& __fastcall CString::operator<<(const char* text) { Add(this, text); Fuse(); return *this; }
CString& __fastcall CString::operator<<(long value) { char b[16]; sprintf(b, "%ld", value); Add(this, b); Fuse(); return *this; }
CString& __fastcall CString::operator<<(unsigned long value) { char b[16]; sprintf(b, "%lu", value); Add(this, b); Fuse(); return *this; }
struct CDebugBreak { CDebugBreak(); }; CDebugBreak::CDebugBreak() { ++g_breaks; Fuse(); }
static void __fastcall Hook(const char* text) { ++g_hooks; CHECK(text == g_line); CHECK(!g_breaks); Fuse(); }
void (__fastcall* g_pfnAssertHook)(const char* text) = Hook;
struct CBankData { long m_a; };
template <class T> class PKCAutoDelete { public: T* GetChecked(); T* Object; };
int main()
{
    CBankData data; PKCAutoDelete<CBankData> p; p.Object = &data; CHECK(Dirty(&p)->GetChecked() == &data && !g_hooks && !g_breaks && !g_freed && p.Object == &data);
    p.Object = 0; CHECK(Dirty(&p)->GetChecked() == 0 && g_hooks == 1 && g_breaks == 1 && g_freed == 1); CHECK(!strcmp(g_line, "d:\\dev\\audio\\ver_fable_1.5_b\\libpk\\PKCAutoDelete.h(32) : Should have checked first...\n"));
    g_breaks = 0; g_pfnAssertHook = 0; CHECK(Dirty(&p)->GetChecked() == 0 && g_hooks == 1 && g_breaks == 1 && g_freed == 2);
    p.Object = 0; g_pfnAssertHook = Hook; SWEEP((g_breaks = 0, Dirty(&p)->GetChecked()), !g_text, 40); LATE((g_breaks = 0, Dirty(&p)->GetChecked()), !g_text);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("01211ea0_TEST FAIL\n"); return 1; }
    printf("01211ea0_TEST PASS\n");
    return 0;
}
