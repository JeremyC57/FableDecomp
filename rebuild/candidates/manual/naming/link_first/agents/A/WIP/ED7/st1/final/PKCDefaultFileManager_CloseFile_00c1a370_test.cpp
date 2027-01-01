// Behaviour test for PKCDefaultFileManager::CloseFile (0x00C1A370), on the row's own object: it holds the function and the bodies of the map's Find 0x00C1AE50 and
// Remove 0x00C1B7D0 and of the allocator's Release 0x00C1B1E0. 600 runs on search trees of up to 24 files: an unknown key traces line 65 and changes nothing; a known
// file loses one reference; on the last one its node leaves the tree (the links, the parents, the successor's key and value, the repair call for a black node), the
// node goes to the allocator, the handle is closed and the record deleted; a count of zero traces line 68 and breaks before it wraps.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CLOSEFILE
#define FABLE_RETAIL_PKCTRREDBLACKMAP_REMOVE
#define private public                                  // the map is a private member of the manager
#include "engine/CString.h"
#include "libpk/PKCDefaultFileManager.h"
#include "libpk/PKCProtectionInstance.h"
#undef private
extern "C" __declspec(dllimport) void* __stdcall CreateEventA(void*, int, int, const char*);
extern "C" __declspec(dllimport) int __stdcall CloseHandle(void*);
extern "C" __declspec(dllimport) int __stdcall GetHandleInformation(void*, unsigned long*);
static int g_fail; static void Check(bool ok, int line) { if (!ok && !g_fail) { g_fail = 1; printf("00c1a370 FAIL line %d\n", line); } }
#define CHECK(x) Check((x), __LINE__)
typedef PKCTRRedblackMapNode Node;
// ---- what the object calls: each one writes a letter into the protocol
static char g_log[64]; static int g_logged; static void Log(char c) { if (g_logged < 63) g_log[g_logged++] = c; g_log[g_logged] = 0; }
static void* g_lock; static Node* g_freed; static Node* g_repaired; static Node* g_repairedParent; static void* g_deleted; static void* g_watched; static char g_text[300];
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) { g_lock = section; Log('L'); }
PKCProtectionInstance::~PKCProtectionInstance() { Log('U'); }
void CMapNodeAllocator::Free(void* node) { g_freed = (Node*)node; Log('F'); }
void* CMapNodeAllocator::Allocate() { Log('?'); return 0; }
void PKCTRRedblackMap::DeleteFixup(Node* x) { g_repaired = x; g_repairedParent = x->Parent; Log('R'); }
void __cdecl operator delete(void* p) { if (p == g_watched && p) { g_deleted = p; Log('D'); } else free(p); }
char* _afxPchNil = g_text;
CString& CString::operator<<(const char* text) { strcat(m_pchData, text); return *this; }
CString& CString::operator<<(long value) { sprintf(m_pchData + strlen(m_pchData), "%ld", value); return *this; }
CString::~CString() { Log('~'); }
CDebugBreak::CDebugBreak() { Log('B'); }
static char g_hooked[300]; static void __fastcall Hook(const char* message) { strcpy(g_hooked, message); Log('H'); }
void (__fastcall* g_pfnAssertHook)(const char*);
// ---- the tree
static double g_raw[sizeof(PKCDefaultFileManager) / 8]; static PKCDefaultFileManager& g_mgr = *(PKCDefaultFileManager*)g_raw;   // plain memory: CloseFile reads the lock and the map only
 static Node g_node[24], g_before[24]; static SOpenFile g_file[24]; static CMapNodeAllocator g_alloc;
static unsigned g_seed = 7; static long Random(long n) { g_seed = g_seed * 1103515245u + 12345u; return (long)(g_seed >> 16 & 0x7fff) % n; }
static Node* Nil() { return &g_mgr.m_files.Sentinel; }
static void Insert(Node* z)
{
    Node* p = 0; Node** q = &g_mgr.m_files.Root; while (*q != Nil()) { p = *q; q = z->Key < p->Key ? &p->Left : &p->Right; }
    *q = z; z->Left = z->Right = Nil(); z->Parent = p;
}
static int Walk(Node* n, Node* parent, Node** out, int k) { if (n == Nil()) return k; CHECK(n->Parent == parent); if (k > 24) return k; k = Walk(n->Left, n, out, k); out[k++] = n; return Walk(n->Right, n, out, k); }
static bool Open(void* h) { unsigned long f; return GetHandleInformation(h, &f) != 0; }
int main()
{
    int removed = 0, two = 0, unknown = 0, zero = 0;
    for (int run = 0; run < 600 && !g_fail; ++run) {
        memset(g_raw, 0, sizeof(g_raw)); g_mgr.m_files.PAllocator = &g_alloc; g_mgr.m_files.Root = Nil(); Nil()->Left = Nil()->Right = Nil(); int n = run % 25;
        for (int i = 0; i < n; ++i) {
            bool again; do { g_node[i].Key = (unsigned long)Random(100) * 42000000u; again = false; for (int j = 0; j < i; ++j) again |= g_node[j].Key == g_node[i].Key; } while (again);
            g_node[i].Colour = Random(2); g_node[i].Value = &g_file[i]; g_file[i].m_hFile = (void*)(0x7000 + i); g_file[i].m_refCount = Random(3); Insert(&g_node[i]);
        }
        Node* order[32]; int count = Walk(g_mgr.m_files.Root, 0, order, 0); CHECK(count == n);
        int at = n ? Random(n + 1) : 0; bool known = at < n; unsigned long key = known ? order[at]->Key : 4200000001u; g_mgr.m_files.LastFound = n ? order[Random(n)] : 0;
        SOpenFile* file = known ? (SOpenFile*)order[at]->Value : 0; unsigned long refs = file ? file->m_refCount : 0; void* h = 0; if (refs == 1) h = file->m_hFile = CreateEventA(0, 0, 0, 0);
        bool hook = run % 3 != 0; g_pfnAssertHook = hook ? Hook : 0; g_logged = 0; g_log[0] = g_text[0] = g_hooked[0] = 0; g_freed = g_repaired = g_repairedParent = 0; g_deleted = 0; g_watched = file;
        Node* last = g_mgr.m_files.LastFound; memcpy(g_before, g_node, sizeof(g_node)); Node* z = known ? order[at] : 0; Node* y = z; Node* x = 0; Node* xp = 0;
        if (z) { if (z->Left != Nil() && z->Right != Nil()) y = order[at + 1]; x = y->Left != Nil() ? y->Left : y->Right; xp = y->Parent; } long colour = y ? y->Colour : 1; SOpenFile nextFile = { 0, 0 }; if (at + 1 < n) nextFile = *(SOpenFile*)order[at + 1]->Value;
        g_mgr.CloseFile(key);
        CHECK(g_lock == &g_mgr.m_lock); CHECK(CloseHandle(h) == 0 || !h || refs != 1); Node* now[32]; int left = Walk(g_mgr.m_files.Root, 0, now, 0);
        if (!known) { ++unknown; CHECK(!strcmp(g_log, hook ? "LH~U" : "L~U")); CHECK(!strcmp(g_text, ".\\PKCDefaultFileManager.cpp(65) : something has gone wrong here\n") && (!hook || !strcmp(g_hooked, g_text))); CHECK(g_mgr.m_files.LastFound == last && !memcmp(g_before, g_node, sizeof(g_node)) && left == n); continue; }
        if (refs != 1) {
            CHECK(file->m_refCount == refs - 1 && g_mgr.m_files.LastFound == z && !memcmp(g_before, g_node, sizeof(g_node)) && left == n && !g_deleted);
            if (refs) CHECK(!strcmp(g_log, "LU") && !g_text[0]);
            else { ++zero; CHECK(!strcmp(g_log, hook ? "LH~BU" : "L~BU")); CHECK(!strcmp(g_text, ".\\PKCDefaultFileManager.cpp(68) : Reference count for file out of sync\n") && (!hook || !strcmp(g_hooked, g_text))); }
            continue;
        }
        ++removed; two += y != z; CHECK(!strcmp(g_log, colour == 0 ? "LRFDU" : "LFDU") && !g_text[0]); CHECK(left == n - 1 && g_mgr.m_files.LastFound == 0 && g_freed == y && g_deleted == file && file->m_refCount == 0);
        CHECK(colour != 0 || (g_repaired == x && g_repairedParent == (xp == y ? 0 : xp)));
        for (int i3 = 0, o = 0; i3 < n; ++i3) { if (i3 == at) continue; Node* w = now[o++]; CHECK(w == (i3 == at + 1 && y != z ? z : order[i3])); CHECK(w->Key == g_before[order[i3] - g_node].Key && w->Value == g_before[order[i3] - g_node].Value && w->Colour == g_before[w - g_node].Colour); }
    }
    CHECK(removed > 100 && two > 20 && unknown > 20 && zero > 50);
    if (g_fail) return 1;
    printf("00c1a370_TEST PASS\n"); return 0;
}
