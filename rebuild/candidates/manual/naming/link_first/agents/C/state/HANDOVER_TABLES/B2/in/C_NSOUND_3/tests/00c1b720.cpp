// Behaviour test of 0x00C1B720, run on the object of the row: 2 for a key that is there, 1 without memory, else a red node with key, value and the empty leaves under the right parent, handed to the repair; the last node found is forgotten
#define ROW "00c1b720"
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
// a callee that throws before the function has set its first exception state: the exception has to come through and nothing may be destroyed
static int g_throw; static void Throw() { if (g_throw) { g_throw = 0; throw 1; } }
#define THROWS(call) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(""); } while (0)
class PKCCriticalSection { public: PKCCriticalSection(); ~PKCCriticalSection(); long m_words[6]; }; PKCCriticalSection::PKCCriticalSection() { } PKCCriticalSection::~PKCCriticalSection() { }
class PKCProtectionInstance { public: PKCProtectionInstance(PKCCriticalSection* lock); ~PKCProtectionInstance(); long m_words[2]; };
static long g_f[0x88 / 4]; static int g_depth; PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* lock) { CHECK((void*)lock == g_f + 1); ++g_depth; Step("L"); } PKCProtectionInstance::~PKCProtectionInstance() { --g_depth; Step("U"); }
#define UNW(call, order) do { int caught = 0; g_log[0] = 0; g_throw = 1; try { call; } catch (int) { caught = 1; } CHECK(caught && !g_throw); ORDER(order); } while (0)   // an exception on the way: what lives is destroyed
static char g_empty[1]; char* _afxPchNil = g_empty; static char g_line[400]; static int g_hooks, g_breaks, g_freed;
class CString { public: char* m_pchData; CString() : m_pchData(_afxPchNil) { } ~CString(); CString& __fastcall operator<<(const char* text); CString& __fastcall operator<<(long value); CString& __fastcall operator<<(unsigned long value); CString& __fastcall operator<<(unsigned int value); CString& __fastcall operator<<(const void* value); };
static void Add(CString* s, const char* t) { if (s->m_pchData == _afxPchNil) { g_line[0] = 0; s->m_pchData = g_line; } strcat(g_line, t); }
CString::~CString() { ++g_freed; }
CString& __fastcall CString::operator<<(const char* text) { Add(this, text); return *this; }
CString& __fastcall CString::operator<<(long value) { char b[16]; sprintf(b, "%ld", value); Add(this, b); return *this; }
CString& __fastcall CString::operator<<(unsigned long value) { char b[16]; sprintf(b, "%lu", value); Add(this, b); return *this; }
struct CDebugBreak { CDebugBreak(); }; CDebugBreak::CDebugBreak() { ++g_breaks; }
static void __fastcall Sink(const char* text) { ++g_hooks; CHECK(text == g_line); CHECK(!g_breaks); }
void (__fastcall* g_pfnAssertHook)(const char* text) = Sink;
CString& __fastcall CString::operator<<(unsigned int value) { char b[16]; sprintf(b, "%u", value); Add(this, b); return *this; } CString& __fastcall CString::operator<<(const void* value) { char b[16]; sprintf(b, "[%lx]", (unsigned long)value); Add(this, b); return *this; }
struct PKCTRRedblackMapNode { PKCTRRedblackMapNode *left, *right, *parent; long red; unsigned long key; void* value; }; typedef PKCTRRedblackMapNode N;
class PKCTRRedblackMap { public: void* allocator; N nil; N* root; N* last; void RotateLeft(N*); void RotateRight(N*); void InsertFixup(N*); long Insert(const unsigned long* key, void* const* value); };
#define g_map (*(PKCTRRedblackMap*)(g_f + 8))
static N g_node[32]; static int g_n;
static N* Mk(unsigned long key, N* l, N* r) { N* n = &g_node[g_n++]; n->key = key; n->left = l ? l : &g_map.nil; n->right = r ? r : &g_map.nil; n->parent = 0; if (l) l->parent = n; if (r) r->parent = n; return n; }
static N* g_fixed; static int g_fixes; void PKCTRRedblackMap::InsertFixup(N* x) { CHECK(this == &g_map); g_fixed = x; ++g_fixes; }
static int g_alloc; static bool g_full; struct Alloc { virtual void Free(void*) { CHECK(!"Free"); } virtual void* Allocate() { ++g_alloc; if (g_full) return 0; N* n = &g_node[g_n++]; memset(n, 0x55, sizeof *n); return n; } }; static Alloc g_allocator;
static void Clear() { memset(g_f, 0, sizeof g_f); g_map.allocator = &g_allocator; g_map.root = &g_map.nil; g_map.nil.left = g_map.nil.right = 0; g_n = 0; g_log[0] = 0; }
static long g_heap[2]; static bool g_none; void* __cdecl operator new(unsigned int size) { CHECK(size == 8); Step("n"); return g_none ? 0 : g_heap; }
static long Put(unsigned long key, void* value) { return Dirty(&g_map)->Insert(&key, &value); }
int main()
{
    Clear(); g_map.last = (N*)0x66; g_full = true; CHECK(Put(50, (void*)5) == 1 && g_map.root == &g_map.nil && !g_fixes && g_map.last == (N*)0x66 && g_alloc == 1); g_full = false;
    CHECK(Put(50, (void*)5) == 0 && g_map.root == g_node && g_fixed == g_node && g_fixes == 1 && !g_map.last && !g_node[0].parent && g_node[0].left == &g_map.nil && g_node[0].right == &g_map.nil && g_node[0].red == 1 && g_node[0].key == 50 && g_node[0].value == (void*)5);
    CHECK(Put(0x80000000, (void*)8) == 0 && g_node[0].right == g_node + 1 && g_node[1].parent == g_node); CHECK(Put(20, (void*)2) == 0 && g_node[0].left == g_node + 2 && g_node[2].parent == g_node); CHECK(Put(30, (void*)3) == 0 && g_node[2].right == g_node + 3 && g_node[2].left == &g_map.nil && g_node[3].parent == g_node + 2 && g_map.root == g_node && g_fixes == 4);
    g_map.last = (N*)0x66; g_alloc = 0; CHECK(Put(30, (void*)9) == 2 && !g_alloc && g_node[3].value == (void*)3 && g_map.last == (N*)0x66 && g_fixes == 4); CHECK(Put(50, 0) == 2 && Put(0x80000000, 0) == 2);
    { int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); }   // the function has put the chain of exception frames back
    if (g_bad) { printf("00c1b720_TEST FAIL\n"); return 1; }
    printf("00c1b720_TEST PASS\n");
    return 0;
}
