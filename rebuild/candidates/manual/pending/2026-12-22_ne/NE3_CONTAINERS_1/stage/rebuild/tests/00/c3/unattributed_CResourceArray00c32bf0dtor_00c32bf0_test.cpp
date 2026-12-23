// Behaviour test for 0x00C32BF0: PKCTRArray::~PKCTRArray frees the entries once and clears the pointer; items still in it are one logged line and a break.
#include <cstdio>
#include <cstdlib>
#include <cstring>
#define FABLE_RETAIL_PKCTRARRAY_CTOR
#include "../src/compiled/00/c3/unattributed_CResourceArray00c32bf0dtor_00c32bf0.cpp"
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
static long* Raw(void* object) { return static_cast<long*>(object); }      // Entries is word 1, Capacity 2, Count 3
int PKCTRArray::IsArray() { return 0; }  int PKCTRArray::IsTree() { return 0; }  void PKCTRArray::MorphToArray(void*) { }  void PKCTRArray::MorphToTree(void*) { }  void PKCTRArray::Reserve(long) { }
void PKCTRArray::Add(void*, void*) { }  void PKCTRArray::Remove(void*, void*) { }  void* PKCTRArray::Find(void*, const void*) { return 0; }  void* PKCTRArray::FindByKey(void*, const void*) { return 0; }
void* PKCTRArray::GetItemByIndex(long) { return 0; }  long PKCTRArray::GetCount() { return 0; }  void* PKCTRArray::GetFirst() { return 0; }  void* PKCTRArray::GetLast() { return 0; }  void PKCTRArray::ForEach(void*) { }
PKCTRArray::PKCTRArray(unsigned int) : Entries((void**)std::malloc(16)), Capacity(4), Count(0) { }      // the real one is 0x00C32BA0
static int Check()
{
    PKCTRArray* a = new PKCTRArray(4); void* entries = (void*)Raw(a)[1];
    a->PKCTRArray::~PKCTRArray();
    if (g_nFreed != 1 || g_freed[0] != entries || Raw(a)[1] != 0) return 1;
    if (g_nLines || g_nBreaks) return 2;
    a = new PKCTRArray(4); entries = (void*)Raw(a)[1]; Raw(a)[3] = 2;
    a->PKCTRArray::~PKCTRArray();
    if (g_nLines != 1 || g_nBreaks != 1 || g_nFreed != 2 || g_freed[1] != entries) return 3;
    if (std::strcmp(g_szSent, ".\\PKCTRArray.cpp(59) : Error: this array collection still has items in it!\n")) return 4;
    a = new PKCTRArray(4); Raw(a)[1] = 0;
    a->PKCTRArray::~PKCTRArray();
    if (g_nFreed != 2 || g_nLines != 1) return 5;
    return 0;
}
int main()
{
    int step = Check();
    if (step) { std::printf("00c32bf0_TEST FAIL step %d\n", step); return 1; }
    std::printf("00c32bf0_TEST PASS\n");
    return 0;
}
