// Behaviour test of 0x00C1A510, run on the object of the row: under the lock: a missing file and a refused handle are reported and answered with false; else handle and count 1 stand in a new record in the map under the next key; no memory and a taken key are reported only
#define ROW "00c1a510"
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
class PKCCriticalSection { public: PKCCriticalSection(); ~PKCCriticalSection(); long m_words[6]; }; PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { }
class PKCProtectionInstance { public: PKCProtectionInstance(PKCCriticalSection* lock); ~PKCProtectionInstance(); long m_words[2]; };
static long g_f[0x88 / 4]; static int g_depth; PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) { Fuse(); CHECK((void*)lock == g_f + 1); ++g_depth; Step("L"); } PKCProtectionInstance::~PKCProtectionInstance() { --g_depth; Step("U"); Late(); }
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
static char g_empty[1]; char* _afxPchNil = g_empty; static char g_line[400]; static int g_hooks, g_breaks, g_freed;
class CString { public: char* m_pchData; CString() : m_pchData(_afxPchNil) { } ~CString(); CString& __fastcall operator<<(const char* text); CString& __fastcall operator<<(long value); CString& __fastcall operator<<(unsigned long value); CString& __fastcall operator<<(unsigned int value); CString& __fastcall operator<<(const void* value); };
static void Add(CString* s, const char* t) { g_text = 1; if (s->m_pchData == _afxPchNil) { g_line[0] = 0; s->m_pchData = g_line; } strcat(g_line, t); }
CString::~CString() { ++g_freed; CHECK(g_text == 1 && m_pchData == g_line); g_text = 0; Late(); }
CString& __fastcall CString::operator<<(const char* text) { Add(this, text); Fuse(); return *this; }
CString& __fastcall CString::operator<<(long value) { char b[16]; sprintf(b, "%ld", value); Add(this, b); Fuse(); return *this; }
CString& __fastcall CString::operator<<(unsigned long value) { char b[16]; sprintf(b, "%lu", value); Add(this, b); Fuse(); return *this; }
struct CDebugBreak { CDebugBreak(); }; CDebugBreak::CDebugBreak() { ++g_breaks; Fuse(); }
static void __fastcall Sink(const char* text) { ++g_hooks; CHECK(text == g_line); CHECK(!g_breaks); Fuse(); }
void (__fastcall* g_pfnAssertHook)(const char* text) = Sink;
CString& __fastcall CString::operator<<(unsigned int value) { char b[16]; sprintf(b, "%u", value); Add(this, b); Fuse(); return *this; } CString& __fastcall CString::operator<<(const void* value) { char b[16]; sprintf(b, "[%lx]", (unsigned long)value); Add(this, b); Fuse(); return *this; }
struct PKCTRRedblackMapNode { PKCTRRedblackMapNode *left, *right, *parent; long red; unsigned long key; void* value; }; typedef PKCTRRedblackMapNode N;
class PKCTRRedblackMap { public: void* allocator; N nil; N* root; N* last; void RotateLeft(N*); void RotateRight(N*); void InsertFixup(N*); long Insert(const unsigned long* key, void* const* value); };
#define g_map (*(PKCTRRedblackMap*)(g_f + 8))
static N g_node[32]; static int g_n;
static N* Mk(unsigned long key, N* l, N* r) { N* n = &g_node[g_n++]; n->key = key; n->left = l ? l : &g_map.nil; n->right = r ? r : &g_map.nil; n->parent = 0; if (l) l->parent = n; if (r) r->parent = n; return n; }
static N* g_fixed; static int g_fixes; void PKCTRRedblackMap::InsertFixup(N* x) { CHECK(this == &g_map); g_fixed = x; ++g_fixes; }
static int g_alloc; static bool g_full; struct Alloc { virtual void Free(void*) { CHECK(!"Free"); } virtual void* Allocate() { ++g_alloc; if (g_full) return 0; N* n = &g_node[g_n++]; memset(n, 0x55, sizeof *n); return n; } }; static Alloc g_allocator;
static void Clear() { memset(g_f, 0, sizeof g_f); g_map.allocator = &g_allocator; g_map.root = &g_map.nil; g_map.nil.left = g_map.nil.right = 0; g_n = 0; g_log[0] = 0; }
static long g_heap[2]; static bool g_none; void* __cdecl operator new(unsigned int size) { Fuse(); CHECK(size == 8); Step("n"); return g_none ? 0 : g_heap; }
extern "C" { __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*); }
static void Hook(const char* name, void* to)
{
    char* base = GetModuleHandleA(0); void* from = GetProcAddress(GetModuleHandleA("KERNEL32.dll"), name); char* pe = base + *(long*)(base + 0x3c); int n = 0;
    for (char* d = base + *(long*)(pe + 24 + 104); *(long*)(d + 12); d += 20) for (void** s = (void**)(base + *(long*)(d + 16)); *s; ++s) if (*s == from) { unsigned long old; VirtualProtect(s, 4, 4, &old); *s = to; ++n; }
    CHECK(n > 0);
}
class PKCDefaultFileManager { public: bool OpenFile(const unsigned short* name, unsigned long* key); }; static const unsigned short g_name[] = { 'a', 0 }; static unsigned long g_attr, g_err = 5; static void* g_file;
static unsigned long __stdcall Attr(const unsigned short* n) { CHECK(n == g_name && g_depth == 1); return g_attr; } static unsigned long __stdcall Err() { return g_err; }
static void* __stdcall Create(const unsigned short* n, unsigned long access, unsigned long share, void* sec, unsigned long how, unsigned long flags, void* tmpl) { CHECK(n == g_name && access == 0x80000000 && share == 3 && !sec && how == 4 && !flags && !tmpl && g_depth == 1); return g_file; }
static bool Faults(PKCDefaultFileManager* m, unsigned long* key) { __try { Dirty(m)->OpenFile(g_name, key); } __except (1) { return true; } return false; }
int main()
{
    Hook("GetFileAttributesW", Attr); Hook("GetLastError", Err); Hook("CreateFileW", Create); PKCDefaultFileManager* m = (PKCDefaultFileManager*)g_f; unsigned long key = 7; char want[200]; Clear(); g_f[32] = 300;
    g_attr = 0xffffffff; CHECK(Dirty(m)->OpenFile(g_name, &key) == false && key == 7 && g_hooks == 1 && !g_breaks); ORDER("LU"); sprintf(want, ".\\PKCDefaultFileManager.cpp(101) : GetFileAttributes for file '[%lx]' failed: 5\n", (unsigned long)g_name); CHECK(!strcmp(g_line, want)); g_attr = 0x20;
    g_file = (void*)-1; CHECK(Dirty(m)->OpenFile(g_name, &key) == false && key == 7 && g_hooks == 2 && !g_breaks); ORDER("LU"); sprintf(want, ".\\PKCDefaultFileManager.cpp(116) : CreateFile '[%lx]' failed: 5\n", (unsigned long)g_name); CHECK(!strcmp(g_line, want)); g_file = (void*)0x99;
    CHECK(Dirty(m)->OpenFile(g_name, &key) == true && key == 300 && g_f[32] == 301 && g_heap[0] == 0x99 && g_heap[1] == 1 && g_hooks == 2 && !g_breaks); ORDER("LnU"); CHECK(g_map.root == g_node && g_node[0].key == 300 && g_node[0].value == g_heap && g_fixes == 1);
    g_f[32] = 300; CHECK(Dirty(m)->OpenFile(g_name, &key) == true && g_hooks == 3 && g_breaks == 1 && !strcmp(g_line, ".\\PKCDefaultFileManager.cpp(132) : Inserting tree item failed (EMEM or duplicate)\n")); ORDER("LnU"); int freed = g_freed; g_pfnAssertHook = 0; g_attr = 0xffffffff; g_breaks = 0; CHECK(!Dirty(m)->OpenFile(g_name, &key) && g_hooks == 3 && g_freed == freed + 1); ORDER("LU");
    g_pfnAssertHook = Sink; g_attr = 0x20; g_none = true; g_breaks = 0; g_hooks = 0; CHECK(Faults(m, &key)); CHECK(g_hooks == 1 && g_breaks == 1 && !strcmp(g_line, ".\\PKCDefaultFileManager.cpp(122) : EMEM\n"));   // without memory: the report, then the store through the null pointer, as in Fable.exe
    g_none = false; g_pfnAssertHook = Sink; g_depth = g_text = 0; g_attr = 0xffffffff; SWEEP((g_breaks = 0, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text, 40); LATE((g_breaks = 0, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text); g_attr = 0x20; g_file = (void*)-1; SWEEP((g_breaks = 0, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text, 40); LATE((g_breaks = 0, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text); g_file = (void*)0x99;
    Clear(); g_f[32] = 300; CHECK(Dirty(m)->OpenFile(g_name, &key)); SWEEP((g_breaks = 0, g_f[32] = 300, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text, 40); LATE((g_breaks = 0, g_f[32] = 300, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text); g_none = true; SWEEP((g_breaks = 0, Dirty(m)->OpenFile(g_name, &key)), !g_depth && !g_text, 10);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c1a510_TEST FAIL\n"); return 1; }
    printf("00c1a510_TEST PASS\n");
    return 0;
}
