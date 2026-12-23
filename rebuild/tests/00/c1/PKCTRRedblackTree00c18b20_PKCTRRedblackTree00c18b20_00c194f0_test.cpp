// Behaviour test for 0x00C194F0: PKCTRRedblackTree::PKCTRRedblackTree is empty, on the allocator it is given or on one of its own; without memory for that it logs one line and breaks.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c1/PKCTRRedblackTree00c18b20_PKCTRRedblackTree00c18b20_00c194f0.cpp"
static bool g_bNoMemory = false; static unsigned int g_nSize = 0; static void* g_freed[8]; static int g_nFreed = 0;
void* __cdecl operator new(unsigned int size) { g_nSize = size; return g_bNoMemory ? 0 : std::malloc(size); }
void __cdecl operator delete(void* block) { if (block && g_nFreed < 8) g_freed[g_nFreed++] = block; }        // records the block and keeps it, so it can be looked at
static int g_nBreaks = 0, g_nLines = 0; static char g_szLine[256]; static char g_szSent[256];
static char g_nil[1] = { 0 }; char* _afxPchNil = g_nil;
static void __fastcall Sink(const char* message) { ++g_nLines; std::strcpy(g_szSent, message); }
PFNASSERTHOOK g_pfnAssertHook = Sink;
CDebugBreak::CDebugBreak() { ++g_nBreaks; }
CString::~CString() { }
CString& __fastcall CString::operator<<(const char* text) { std::strcat(g_szLine, text); m_pchData = g_szLine; return *this; }
CString& __fastcall CString::operator<<(long value) { std::sprintf(g_szLine + std::strlen(g_szLine), "%ld", value); m_pchData = g_szLine; return *this; }
int PKCTRRedblackTree::IsArray() { return 0; }  int PKCTRRedblackTree::IsTree() { return 0; }  void PKCTRRedblackTree::MorphToArray(void*) { }  void PKCTRRedblackTree::MorphToTree(void*) { }  void PKCTRRedblackTree::Reserve(long) { }
void PKCTRRedblackTree::Add(void*, void*) { }  void PKCTRRedblackTree::Remove(void*, void*) { }  void* PKCTRRedblackTree::Find(void*, const void*) { return 0; }  void* PKCTRRedblackTree::FindByKey(void*, const void*) { return 0; }
void* PKCTRRedblackTree::GetItemByIndex(long) { return 0; }  long PKCTRRedblackTree::GetCount() { return 0; }  void* PKCTRRedblackTree::GetFirst() { return 0; }  void* PKCTRRedblackTree::GetLast() { return 0; }  void PKCTRRedblackTree::ForEach(void*) { }
PKCTRRedblackTree::~PKCTRRedblackTree() { }
void PKCTRAllocator::Free(void*) { }  void* PKCTRAllocator::Allocate() { return 0; }
static int Empty(PKCTRRedblackTree& t) { return t.Root == &t.Sentinel && t.LastFound == 0 && t.Sentinel.Left == &t.Sentinel && t.Sentinel.Right == &t.Sentinel && t.Sentinel.Parent == 0 && t.Sentinel.Colour == PKCTR_BLACK && t.Sentinel.Key == 0; }
static int Check()
{
    PKCTRAllocator shared;
    PKCTRRedblackTree a(&shared);
    if (a.PAllocator != &shared || a.POwnedAllocator != 0 || g_nSize != 0 || !Empty(a)) return 1;
    PKCTRRedblackTree b(0);
    if (b.POwnedAllocator == 0 || b.PAllocator != b.POwnedAllocator || g_nSize != 4 || !Empty(b)) return 2;
    if (g_nBreaks || g_nLines) return 3;
    g_bNoMemory = true;
    PKCTRRedblackTree c(0);
    if (c.PAllocator != 0 || c.POwnedAllocator != 0 || g_nBreaks != 1 || g_nLines != 1 || !Empty(c)) return 4;
    if (std::strcmp(g_szSent, ".\\PKCTRRedblackTree.cpp(35) : Error: EMEM\n")) return 5;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c194f0_TEST FAIL step %d\n", step); return 1; }
    std::printf("00c194f0_TEST PASS\n");
    return 0;
}
