// Behaviour test for 0x00C185B0 PKCTRMorphable::PKCTRMorphable: mode 1 makes a tree, mode 0 an array, each from the argument 0; without memory it logs one line and breaks.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include "../src/compiled/00/c1/unattributed_CMorphableNode00c185b0ctor_00c185b0.cpp"
static bool g_bNoMemory = false; static unsigned int g_nSize = 0; static int g_nTrees = 0, g_nArrays = 0, g_nBreaks = 0, g_nLines = 0; static char g_szLine[256]; static char g_szSent[256];
void* __cdecl operator new(unsigned int size) { g_nSize = size; return g_bNoMemory ? 0 : std::malloc(size); }
void __cdecl operator delete(void* block) { std::free(block); }
static char g_nil[1] = { 0 }; char* _afxPchNil = g_nil;
static void __fastcall Sink(const char* message) { ++g_nLines; std::strcpy(g_szSent, message); }
PFNASSERTHOOK g_pfnAssertHook = Sink;
CDebugBreak::CDebugBreak() { ++g_nBreaks; }
CString::~CString() { }
CString& __fastcall CString::operator<<(const char* text) { std::strcat(g_szLine, text); m_pchData = g_szLine; return *this; }
CString& __fastcall CString::operator<<(long value) { std::sprintf(g_szLine + std::strlen(g_szLine), "%ld", value); m_pchData = g_szLine; return *this; }
int PKCTRMorphable::IsArray() { return 0; }  int PKCTRMorphable::IsTree() { return 0; }  void PKCTRMorphable::MorphToArray(void*) { }  void PKCTRMorphable::MorphToTree(void*) { }  void PKCTRMorphable::Reserve(long) { }
void PKCTRMorphable::Add(void*, void*) { }  void PKCTRMorphable::Remove(void*, void*) { }  void* PKCTRMorphable::Find(void*, const void*) { return 0; }  void* PKCTRMorphable::FindByKey(void*, const void*) { return 0; }
void* PKCTRMorphable::GetItemByIndex(long) { return 0; }  long PKCTRMorphable::GetCount() { return 0; }  void* PKCTRMorphable::GetFirst() { return 0; }  void* PKCTRMorphable::GetLast() { return 0; }  void PKCTRMorphable::ForEach(void*) { }
PKCTRMorphable::~PKCTRMorphable() { }
int PKCTRRedblackTree::IsArray() { return 0; }  int PKCTRRedblackTree::IsTree() { return 0; }  void PKCTRRedblackTree::MorphToArray(void*) { }  void PKCTRRedblackTree::MorphToTree(void*) { }  void PKCTRRedblackTree::Reserve(long) { }
void PKCTRRedblackTree::Add(void*, void*) { }  void PKCTRRedblackTree::Remove(void*, void*) { }  void* PKCTRRedblackTree::Find(void*, const void*) { return 0; }  void* PKCTRRedblackTree::FindByKey(void*, const void*) { return 0; }
void* PKCTRRedblackTree::GetItemByIndex(long) { return 0; }  long PKCTRRedblackTree::GetCount() { return 0; }  void* PKCTRRedblackTree::GetFirst() { return 0; }  void* PKCTRRedblackTree::GetLast() { return 0; }  void PKCTRRedblackTree::ForEach(void*) { }
PKCTRRedblackTree::PKCTRRedblackTree(PKCTRAllocator* allocator) { if (allocator == 0) ++g_nTrees; }
PKCTRRedblackTree::~PKCTRRedblackTree() { }
int PKCTRArray::IsArray() { return 0; }  int PKCTRArray::IsTree() { return 0; }  void PKCTRArray::MorphToArray(void*) { }  void PKCTRArray::MorphToTree(void*) { }  void PKCTRArray::Reserve(long) { }
void PKCTRArray::Add(void*, void*) { }  void PKCTRArray::Remove(void*, void*) { }  void* PKCTRArray::Find(void*, const void*) { return 0; }  void* PKCTRArray::FindByKey(void*, const void*) { return 0; }
void* PKCTRArray::GetItemByIndex(long) { return 0; }  long PKCTRArray::GetCount() { return 0; }  void* PKCTRArray::GetFirst() { return 0; }  void* PKCTRArray::GetLast() { return 0; }  void PKCTRArray::ForEach(void*) { }
PKCTRArray::PKCTRArray(unsigned int capacity) { if (capacity == 0) ++g_nArrays; }
PKCTRArray::~PKCTRArray() { }
static int Check()
{
    PKCTRMorphable tree(1);
    if (g_nTrees != 1 || g_nArrays != 0 || g_nSize != 40 || tree.Implementation == 0) return 1;
    PKCTRMorphable flat(0);
    if (g_nTrees != 1 || g_nArrays != 1 || g_nSize != 16 || flat.Implementation == 0) return 2;
    if (g_nBreaks || g_nLines) return 3;
    g_bNoMemory = true;
    PKCTRMorphable none(1);
    if (none.Implementation != 0 || g_nBreaks != 1 || g_nLines != 1) return 4;
    if (std::strcmp(g_szSent, ".\\PKCTRMorphable.cpp(12) : Error: EMEM\n")) return 5;
    g_pfnAssertHook = 0;
    PKCTRMorphable quiet(0);
    if (quiet.Implementation != 0 || g_nBreaks != 2 || g_nLines != 1) return 6;
    if (g_nTrees != 1 || g_nArrays != 1) return 7;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c185b0_TEST FAIL step %d\n", step); return 1; }
    std::printf("00c185b0_TEST PASS\n");
    return 0;
}
