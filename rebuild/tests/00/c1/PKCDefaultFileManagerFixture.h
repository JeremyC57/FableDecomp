// What the functions of PKCDefaultFileManager.cpp (0x00C19F60-0x00C1B7D0) call, for the tests that run the object of that file. Every callee writes a letter into
// g_log and can throw. The map, queue and mailbox functions are only declared here (no *_BODIES switch), so each call goes to the object under test.
// A test defines ROW, includes this file, and defines static void Test().
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#define FABLE_RETAIL_CSTRING_BUILDERS
#define FABLE_RETAIL_CSTRING_ALLOCCOPY
#define FABLE_RETAIL_CSTRING_APPEND_UNSIGNED
#define FABLE_RETAIL_CSTRING_APPEND_POINTER
#define FABLE_RETAIL_BANK_LOAD_WRAPPER_PASS23
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CTOR
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_VIRTUALS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_MEMBERS
#define FABLE_RETAIL_PKCDEFAULTFILEMANAGER_CLOSEFILE
#define private public
#include "engine/CString.h"
#include "libpk/PKCDefaultFileManager.h"
#include "libpk/PKCProtectionInstance.h"
#include "libpk/CDefaultAudioFile.h"
#undef private
typedef COpenFileMap::Node Node;
typedef PKCStaticQueue<SFileRequest> Queue;
typedef PKCMailbox<SFileRequest> Mailbox;

static int g_bad;
#define CHECK(c) do { if (!(c)) { ++g_bad; if (g_bad < 9) printf("%s line %d: %s\n", ROW, __LINE__, #c); } } while (0)
static char g_log[512];
static void Step(char c) { size_t n = strlen(g_log); if (n < sizeof g_log - 1) { g_log[n] = c; g_log[n + 1] = 0; } }
#define ORDER(s) do { CHECK(strcmp(g_log, s) == 0); if (strcmp(g_log, s)) printf("   order %s, expected %s\n", g_log, s); g_log[0] = 0; } while (0)
// The stack below each call is filled with 0x5A, so that a start value which the function does not store is noticed.
static char g_dirt; static void FillStack() { char b[4096]; memset(b, 0x5a, sizeof b); g_dirt = b[77]; } static void (*Fill)() = FillStack;
template<class P> static P Dirty(P p) { Fill(); return p; }
// Exceptions: callee number g_fuse throws; the g_late-th destructor throws after its work.
static int g_fuse; static void Fuse() { if (g_fuse && !--g_fuse) throw 2; }
static int g_late; static void Late() { if (g_late && !--g_late) throw 3; }
static int g_locks, g_sections, g_semaphores, g_texts, g_blocks;      // how many of each live now
static void Quiet() { g_log[0] = 0; g_locks = g_sections = g_semaphores = g_texts = g_blocks = 0; }
// Runs `call` once for every callee that can throw; `gone` says what must hold when the exception has come through. `least` is how many callees there are at least.
#define SWEEP(setup, call, gone, least) do { int k = 1; for (; k < 60; ++k) { setup; int caught = 0; g_log[0] = 0; g_fuse = k; try { call; } catch (int) { caught = 1; } if (g_fuse) { g_fuse = 0; break; } if (!caught || !(gone)) printf("   throw at callee %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > least && k < 60); g_log[0] = 0; } while (0)
#define LATE(setup, call, gone, least) do { int k = 1; for (; k < 30; ++k) { setup; int caught = 0; g_log[0] = 0; g_late = k; try { call; } catch (int) { caught = 1; } if (g_late) { g_late = 0; break; } if (!caught || !(gone)) printf("   throw after destructor %d, log %s\n", k, g_log); CHECK(caught && (gone)); } CHECK(k > least && k < 30); g_log[0] = 0; } while (0)

// ---- critical section C c, lock L U, semaphore S s W R
static void* g_lastSection; static void* g_lastLock; static void* g_lastSemaphore; static long g_initial, g_maximum;
PKCCriticalSection::PKCCriticalSection() { Fuse(); ++g_sections; g_lastSection = this; Step('C'); }
PKCCriticalSection::~PKCCriticalSection() { --g_sections; g_lastSection = this; Step('c'); Late(); }
PKCProtectionInstance::PKCProtectionInstance(PKCCriticalSection* section) { Fuse(); ++g_locks; g_lastLock = section; m_pSection = section; Step('L'); }
PKCProtectionInstance::~PKCProtectionInstance() { --g_locks; CHECK(m_pSection == g_lastLock); Step('U'); Late(); }
PKCSemaphore::PKCSemaphore(long initial, long maximum) { Fuse(); ++g_semaphores; g_lastSemaphore = this; g_initial = initial; g_maximum = maximum; Step('S'); }
PKCSemaphore::~PKCSemaphore() { --g_semaphores; g_lastSemaphore = this; Step('s'); Late(); }
void PKCSemaphore::Wait() { g_lastSemaphore = this; Step('W'); Fuse(); }
void PKCSemaphore::Release() { g_lastSemaphore = this; Step('R'); Fuse(); }
// ---- text, trace H, break B
static char g_empty[1]; char* _afxPchNil = g_empty; static char g_line[400]; static int g_hooks, g_breaks;
static void Add(CString* s, const char* t) { if (s->m_pchData == _afxPchNil) { g_line[0] = 0; s->m_pchData = g_line; ++g_texts; } strcat(g_line, t); }
CString::~CString() { CHECK(m_pchData == g_line || m_pchData == _afxPchNil); if (m_pchData == g_line) --g_texts; Late(); }
CString& __fastcall CString::operator<<(const char* text) { Add(this, text); Fuse(); return *this; }
CString& __fastcall CString::operator<<(long value) { char b[16]; sprintf(b, "%ld", value); Add(this, b); Fuse(); return *this; }
CString& __fastcall CString::operator<<(unsigned long value) { char b[16]; sprintf(b, "%lu", value); Add(this, b); Fuse(); return *this; }
CString& __fastcall CString::operator<<(unsigned int value) { char b[16]; sprintf(b, "%uu", value); Add(this, b); Fuse(); return *this; }
CString& __fastcall CString::operator<<(const void* value) { char b[16]; sprintf(b, "[%lx]", (unsigned long)value); Add(this, b); Fuse(); return *this; }
CDebugBreak::CDebugBreak() { ++g_breaks; CHECK(!g_texts); Step('B'); Fuse(); }
static void __fastcall Sink(const char* text) { ++g_hooks; CHECK(text == g_line); Step('H'); Fuse(); }
void (__fastcall* g_pfnAssertHook)(const char*) = Sink;
#define SAID(line, text) (strcmp(g_line, ".\\PKCDefaultFileManager.cpp(" #line ") : " text "\n") == 0)
// ---- memory: n d while g_watch is set, else the heap
static bool g_watch, g_none; static unsigned g_size; static void* g_deleted; static double g_block[64][16]; static int g_nextBlock;
static bool Ours(void* p) { return (char*)p >= (char*)g_block && (char*)p < (char*)(g_block + 64); }
void* __cdecl operator new(unsigned int size) { if (!g_watch) return malloc(size); Fuse(); Step('n'); g_size = size; if (g_none) return 0; ++g_blocks; CHECK(size <= 10 * sizeof g_block[0]); if (g_nextBlock > 50) g_nextBlock = 0; void* p = g_block[g_nextBlock]; g_nextBlock += 1 + (size - 1) / sizeof g_block[0]; memset(p, 0x5a, size); return p; }
void __cdecl operator delete(void* p) { if (!g_watch && !Ours(p)) { free(p); return; } Step('d'); g_deleted = p; if (p) --g_blocks; }
// ---- the file handle: A
static void* g_handleManager; static unsigned long g_handleKey;
CDefaultAudioFile::CDefaultAudioFile(PKCDefaultFileManager* manager, unsigned long key) : m_pManager(manager), m_key(key) { g_handleManager = manager; g_handleKey = key; Step('A'); Fuse(); }
bool CDefaultAudioFile::GetSize(unsigned long*) { return false; } bool CDefaultAudioFile::Read(unsigned long, long, void*, void*, void*, void*) { return false; } unsigned long CDefaultAudioFile::GetUnitSize() { return 0; } void CDefaultAudioFile::Close() { }
CDefaultAudioFile::~CDefaultAudioFile() { Step('a'); } CAudioFile::~CAudioFile() { }
// ---- Win32, put into the import table of this program
extern "C" { __declspec(dllimport) char* __stdcall GetModuleHandleA(const char*); __declspec(dllimport) void* __stdcall GetProcAddress(void*, const char*); __declspec(dllimport) int __stdcall VirtualProtect(void*, unsigned long, unsigned long, unsigned long*); }
static void Import(const char* name, void* to)
{
    char* base = GetModuleHandleA(0); void* from = GetProcAddress(GetModuleHandleA("KERNEL32.dll"), name); char* pe = base + *(long*)(base + 0x3c); int n = 0;
    for (char* d = base + *(long*)(pe + 24 + 104); *(long*)(d + 12); d += 20) for (void** s = (void**)(base + *(long*)(d + 16)); *s; ++s) if (*s == from) { unsigned long old; VirtualProtect(s, 4, 4, &old); *s = to; ++n; }
    CHECK(n > 0);
}

// ---- the manager, in plain memory; its queue and map are made by the object's own constructors
static double g_raw[sizeof(PKCDefaultFileManager) / 8 + 2]; static PKCDefaultFileManager& g_m = *(PKCDefaultFileManager*)g_raw;
extern "C" void __fastcall MakeQueues(void* self, int, long capacity); extern "C" void __fastcall MakeMap(void* self, int, void* allocator); extern "C" void __fastcall MakeQueue(void* self, int, long capacity);
extern "C" void __fastcall EndQueues(void* self); extern "C" void __fastcall MakeMailbox(void* self, int, void* queue, long capacity); extern "C" void __fastcall EndMailbox(void* self); extern "C" void __fastcall EndQueue(void* self);
extern "C" void* g_heapTable[2];      // class table 0x012B30EC
#pragma comment(linker, "/alternatename:@MakeQueues@12=??0CRequestQueue@@QAE@J@Z")
#pragma comment(linker, "/alternatename:@EndQueues@4=??1CRequestQueue@@QAE@XZ")
#pragma comment(linker, "/alternatename:@MakeQueue@12=??0?$PKCStaticQueue@USFileRequest@@@@QAE@J@Z")
#pragma comment(linker, "/alternatename:@EndQueue@4=??1?$PKCStaticQueue@USFileRequest@@@@QAE@XZ")
#pragma comment(linker, "/alternatename:@MakeMailbox@16=??0?$PKCMailbox@USFileRequest@@@@QAE@PAV?$PKCQueue@USFileRequest@@@@J@Z")
#pragma comment(linker, "/alternatename:@EndMailbox@4=??1?$PKCMailbox@USFileRequest@@@@QAE@XZ")
#pragma comment(linker, "/alternatename:@MakeMap@12=??0?$PKCTRRedblackMap@KPAUSOpenFile@@@@QAE@PAV?$IMapNodeAllocator@U?$PKCTRRedblackMapNode@KPAUSOpenFile@@@@@@@Z")
#pragma comment(linker, "/alternatename:_g_heapTable=??_7?$CMapNodeAllocator@U?$PKCTRRedblackMapNode@KPAUSOpenFile@@@@@@6B@")
#define g_map (g_m.m_files)
#define g_nil (&g_m.m_files.Sentinel)
static SFileRequest g_slots[8];       // a ring of up to eight requests, so that no test depends on the allocation of another function
static void Ring(long capacity) { Queue& q = g_m.m_requests.m_queue; q.m_capacity = capacity; q.m_pSlots = g_slots; q.m_used = q.m_writeIndex = 0; memset(g_slots, 0x11, sizeof g_slots); }
static Node g_node[64]; static SOpenFile g_file[64]; static int g_nodes;
static void Clear()
{
    bool w = g_watch; g_watch = true; memset(g_raw, 0x33, sizeof g_raw); memset(g_node, 0x44, sizeof g_node); g_nodes = 0; g_none = false; g_hooks = g_breaks = 0; g_line[0] = 0; g_pfnAssertHook = Sink; g_deleted = 0;
    *(void***)&g_m.m_allocator = g_heapTable; MakeMap(&g_map, 0, &g_m.m_allocator); MakeQueues(&g_m.m_requests, 0, 1); Ring(4); g_nextBlock = 0; g_watch = w; Quiet();
}
// ---- search trees: written for the tests, indexed by side, as a second statement of the same rules
static unsigned g_seed = 7; static long Random(long n) { g_seed = g_seed * 1103515245u + 12345u; return (long)(g_seed >> 16 & 0x7fff) % n; }
struct Ref { Node* child[2]; Node* parent; long red; unsigned long key; SOpenFile* value; };      // the same 0x18 bytes as the node
#define REF(n) ((Ref*)(n))
static void Turn(Node** root, Node* nil, Node* x, int side)      // x goes down to `side`
{
    Ref* a = REF(x); Node* up = a->child[!side]; Ref* b = REF(up); a->child[!side] = b->child[side]; if (b->child[side] != nil) REF(b->child[side])->parent = x; if (up != nil) b->parent = a->parent;
    if (a->parent) REF(a->parent)->child[REF(a->parent)->child[1] == x] = up; else *root = up; b->child[side] = x; if (x != nil) a->parent = up;
}
static void RefInsertFix(Node** root, Node* nil, Node* x)
{
    while (x != *root && REF(REF(x)->parent)->red == 1) {
        Node* p = REF(x)->parent; Node* g = REF(p)->parent; int side = REF(g)->child[0] != p; Node* uncle = REF(g)->child[!side];
        if (REF(uncle)->red == 1) { REF(p)->red = REF(uncle)->red = 0; REF(g)->red = 1; x = g; continue; }
        if (x == REF(p)->child[!side]) { x = p; Turn(root, nil, x, side); p = REF(x)->parent; g = REF(p)->parent; }
        REF(p)->red = 0; REF(g)->red = 1; Turn(root, nil, g, !side);
    }
    REF(*root)->red = 0;
}
static void RefRemoveFix(Node** root, Node* nil, Node* x)
{
    while (x != *root && REF(x)->red == 0) {
        Node* p = REF(x)->parent; int side = REF(p)->child[0] != x; Node* w = REF(p)->child[!side];
        if (REF(w)->red == 1) { REF(w)->red = 0; REF(p)->red = 1; Turn(root, nil, p, side); w = REF(REF(x)->parent)->child[!side]; }
        if (REF(REF(w)->child[0])->red == 0 && REF(REF(w)->child[1])->red == 0) { REF(w)->red = 1; x = REF(x)->parent; continue; }
        if (REF(REF(w)->child[!side])->red == 0) { REF(REF(w)->child[side])->red = 0; REF(w)->red = 1; Turn(root, nil, w, !side); w = REF(REF(x)->parent)->child[!side]; }
        p = REF(x)->parent; REF(w)->red = REF(p)->red; REF(p)->red = 0; REF(REF(w)->child[!side])->red = 0; Turn(root, nil, p, side); x = *root;
    }
    REF(x)->red = 0;
}
static Node* Hang(unsigned long key, long red)      // a new node at its place in the order, nothing repaired
{
    Node* z = &g_node[g_nodes]; z->Key = key; z->Value = &g_file[g_nodes]; z->Value->m_hFile = (void*)(0x7000 + g_nodes); z->Value->m_refCount = 1; ++g_nodes;
    Node* p = 0; Node** q = &g_map.Root; while (*q != g_nil) { p = *q; q = z->Key < p->Key ? &p->Left : &p->Right; } *q = z; z->Left = z->Right = g_nil; z->Parent = p; z->Colour = red; return z;
}
static bool Has(Node* n, unsigned long key) { return n != g_nil && (n->Key == key || Has(n->Left, key) || Has(n->Right, key)); }
static unsigned long NewKey() { unsigned long k; do k = (unsigned long)Random(90) * 47000000u + 5; while (Has(g_map.Root, k)); return k; }      // also keys above 0x7FFFFFFF: the order is unsigned
static void Tree(int n) { Clear(); g_map.LastFound = 0; for (int i = 0; i < n; ++i) RefInsertFix(&g_map.Root, g_nil, Hang(NewKey(), 1)); }
static int Walk(Node* n, Node* parent, Node** out, int k) { if (n == g_nil || k > 63) return k; CHECK(n->Parent == parent); k = Walk(n->Left, n, out, k); out[k++] = n; return Walk(n->Right, n, out, k); }
static int Height(Node* n) { if (n == g_nil) return 1; CHECK(n->Colour == 0 || (n->Colour == 1 && n->Left->Colour == 0 && n->Right->Colour == 0)); int l = Height(n->Left), r = Height(n->Right); CHECK(l == r); return l + (n->Colour == 0); }
static void Sound(int count) { Node* o[64]; int n = Walk(g_map.Root, 0, o, 0); CHECK(n == count); for (int i = 1; i < n; ++i) CHECK(o[i - 1]->Key < o[i]->Key); CHECK(g_map.Root == g_nil || g_map.Root->Colour == 0); CHECK(g_nil->Colour == 0); Height(g_map.Root); }
// the state before a call, and what the reference makes of it: the nodes stand at the same addresses, so the two can be compared word for word
struct Shot { Node node[64]; COpenFileMap map; }; static char g_shots[3][sizeof(Shot)];
static void Take(int i) { Shot* s = (Shot*)g_shots[i]; memcpy(s->node, g_node, sizeof g_node); memcpy((void*)&s->map, (void*)&g_map, sizeof s->map); }
static void Put(int i) { Shot* s = (Shot*)g_shots[i]; memcpy(g_node, s->node, sizeof g_node); memcpy((void*)&g_map, (void*)&s->map, sizeof s->map); }
static bool Same(int i, int j) { return memcmp(g_shots[i], g_shots[j], sizeof(Shot)) == 0; }
static int g_pass(int bad) { if (bad) printf("%s_TEST FAIL\n", ROW); else printf("%s\n", PASS); return bad != 0; }
static void Test();
int main() { Test(); int last = 0; Fill(); try { throw 7; } catch (int) { last = 1; } CHECK(last); return g_pass(g_bad); }      // the throw at the end: the chain of exception frames is whole again
