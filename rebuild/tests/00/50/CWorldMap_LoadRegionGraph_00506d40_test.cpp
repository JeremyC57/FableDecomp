// Behaviour test for 0x00506D40, CWorldMap::LoadRegionGraph: reads the graph text from the misc folder; a graph that goes releases every connection node it counts and frees its own table. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees, g_refuse;      // the heap of the function: every block filled, every block given back once; g_refuse: how many requests go through before one is refused (-1: none)
extern "C" void* __cdecl malloc(unsigned int size) { if (g_on && g_refuse >= 0 && g_refuse-- == 0) return 0; char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; *(unsigned int*)(p - 4) = size; memset(p, 0x5B, size + 8); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int SizeOf(const void* p) { return p && ((unsigned int*)p)[-2] == 0x600D ? ((unsigned int*)p)[-1] : 0; }      // the size of a block that is in use
static bool EndIsClean(const void* p) { return At<unsigned int>(p, SizeOf(p)) == 0x5B5B5B5B; }
void* __cdecl operator new(unsigned int size) { return malloc(size); }
void __cdecl operator delete(void* p) { free(p); }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_refuse = -1; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
struct Vec { char* First; char* Last; char* End; };
// CCharString / CWideString: four bytes; the stand-ins count the strings that live and refuse a dead one
struct Str { const char* Text; }; static int g_strings; static const char* const GONE = (const char*)0xDEAD0003;
extern "C" void* __fastcall StrEmpty(Str* s) { s->Text = ""; ++g_strings; return s; }
extern "C" void* __fastcall StrCopy(Str* s, void*, const Str* x) { CHECK(x->Text != GONE); s->Text = x->Text; ++g_strings; return s; }
extern "C" void* __fastcall StrMake(Str* s, void*, const char* text, long) { s->Text = text; ++g_strings; return s; }
extern "C" void __fastcall StrDtor(Str* s) { CHECK(s->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = GONE; --g_strings; }
extern "C" void* __fastcall StrSet(Str* s, void*, const Str* x) { CHECK(s->Text != GONE && x->Text != GONE && s->Text != (const char*)0x5B5B5B5B); s->Text = x->Text; return s; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@XZ=@StrEmpty@4")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@StrDtor@4")
#pragma comment(linker, "/alternatename:??1CWideString@@QAE@XZ=@StrDtor@4")
static const char* const g_text[6] = { "", "a", "bb", "ccc", "dddd", "eeeee" };
// CDiskFileWin32: 24 bytes of which +0xC is the length and +0x18 the name; the class table of the row's object is not used by these calls
static int g_files; static const void* g_file_name; static long g_length;
extern "C" void* __fastcall FileOpen(char* self, void*, const Str* name, int access, unsigned long flags) { CHECK(access == 1 && flags == 2); ++g_files; g_file_name = name->Text; At<long>(self, 0xC) = g_length; StrCopy((Str*)(self + 0x18), 0, name); return self; }
extern "C" void __fastcall FileClose(char*) { --g_files; }
extern "C" void __fastcall BaseEnd(void*) { }
#pragma comment(linker, "/alternatename:??0CDiskFileWin32@@QAE@ABVCWideString@@W4FileAccessType@@K@Z=@FileOpen@20")
#pragma comment(linker, "/alternatename:?Close@CDiskFileWin32@@UAEXXZ=@FileClose@4")
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=@BaseEnd@4")
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:?Clone@CDiskFileWin32@@UBEPAVCAFile@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetAlignment@CAFile@@UBEJXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetFileInformation@CDiskFileWin32@@UAE?AVCFileInformation@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPathname@CDiskFileWin32@@UBE?AVCWideString@@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?GetPosition@CDiskFileWin32@@UBEJXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsIOFinished@CAFile@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?IsOpen@CDiskFileWin32@@UBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?MovePosition@CDiskFileWin32@@UAEXJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Open@CDiskFileWin32@@UAEXABVCWideString@@W4FileAccessType@@K@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Read@CDiskFileWin32@@UAEXPAXJPAVCASuspendableProcess@@@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetLength@CDiskFileWin32@@UAEXJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?SetPosition@CDiskFileWin32@@UAEXJ@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?Write@CDiskFileWin32@@UAEXPBXJPAVCASuspendableProcess@@@Z=_NeverCalled")
struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; }; struct Entry { int Key; void* Node; Info* Count; }; struct Graph { Entry *First, *Last, *End; char Compare, Dirty; };
static bool g_exists; static int g_nodes, g_inits; static char g_world[0x60]; static const char* const g_misc = "misc";
extern "C" Str* __fastcall MiscDir(Str* result) { StrMake(result, 0, g_misc, 0); return result; }
#pragma comment(linker, "/alternatename:?GetMiscDir@NResourceDirectoryNames@@YI?AVCWideString@@XZ=@MiscDir@4")
extern "C" Str* __fastcall Plus(Str* result, const Str* a, const Str* b) { CHECK(a->Text == g_misc); StrMake(result, 0, b->Text, 0); return result; }
#pragma comment(linker, "/alternatename:??H@YI?AVCWideString@@ABV0@0@Z=@Plus@12")
extern "C" bool __fastcall Exists(const Str* name) { CHECK(name->Text == g_text[3]); return g_exists; }
#pragma comment(linker, "/alternatename:?PathExists@CAFile@@SI_NABVCWideString@@@Z=@Exists@4")
extern "C" void __fastcall LoadText(Str* s, void*, void* file, void* process, long length) { CHECK(g_files == 1 && process == 0 && length == -1); s->Text = "graph"; }
#pragma comment(linker, "/alternatename:?LoadFromFile@CCharString@@QAEXAAVCAFile@@PAVCASuspendableProcess@@J@Z=@LoadText@20")
extern "C" void __fastcall InitGraph(Graph* g, void*, const Str* text, void* world) { CHECK(world == g_world && !strcmp(text->Text, "graph")); ++g_inits; }
#pragma comment(linker, "/alternatename:?InitialiseGraph@CRegionConnectionGraph@@QAEXABVCCharString@@ABVCWorldMap@@@Z=@InitGraph@16")
extern "C" void __fastcall Function(void* self, void*, const Str* name);
#pragma comment(linker, "/alternatename:@Function@12=?LoadRegionGraph@CWorldMap@@QAEXABVCWideString@@@Z")
static void __fastcall EndNode(void* node) { CHECK(SizeOf(node) == 20); --g_nodes; free(node); }
static Info* NewNode(Entry* e, int key) { e->Key = key; e->Node = malloc(20); ++g_nodes; Info* i = e->Count = (Info*)malloc(12); i->Count = 1; i->Delete = EndNode; i->Object = e->Node; return i; }
int main()
{
    for (int turn = 0; turn < 300; ++turn) {
        Str name; FreshHeap(); g_strings = 0; StrMake(&name, 0, g_text[3], 0); Graph old; memset(&old, 0, sizeof old); g_exists = turn % 5 != 0; bool have = turn % 3 == 0; memset(g_world, 0, sizeof g_world); g_inits = 0;
        if (have) { At<void*>(g_world, 0x44) = &old; }
        Function(g_world, 0, &name); CHECK(g_strings == 1 && g_files == 0 && g_inits == (g_exists ? 1 : 0)); CHECK(!g_exists || g_file_name == g_text[3]);
        if (have || !g_exists) { CHECK(At<void*>(g_world, 0x44) == (have ? &old : 0) && g_mallocs == 0); HeapIsEmpty(); continue; }
        Graph* g = At<Graph*>(g_world, 0x44); Info* info = At<Info*>(g_world, 0x48); CHECK(SizeOf(g) == 16 && SizeOf(info) == 12 && info->Count == 1 && info->Object == g); CHECK(!g->First && !g->Last && !g->End && !g->Dirty);
        int n = Random(6), i; Info* kept = 0; Entry* table = n ? (Entry*)malloc(12 * (n + 1)) : 0; g->First = table; g->Last = table + n; g->End = table + n + (n != 0); g_nodes = 0;
        for (i = 0; i < n; ++i) { Info* q = NewNode(&table[i], i); if (i == n / 2) { ++q->Count; kept = q; } } if (n > 2) { free(table[0].Node); --g_nodes; free(table[0].Count); table[0].Node = 0; table[0].Count = 0; }      // one node has a second owner, one entry is empty
        info->Delete(info->Object); CHECK(SizeOf(g) == 0 && (!n || SizeOf(table) == 0) && g_nodes == (kept ? 1 : 0)); if (kept) { CHECK(kept->Count == 1); if (kept->Count == 1) kept->Delete(kept->Object); free(kept); } free(info); HeapIsEmpty();
    }
    printf(g_fails ? "00506d40_TEST FAIL\n" : "00506d40_TEST PASS\n");
    return g_fails ? 1 : 0;
}
