// Behaviour test for 0x009E2E30, CFontManager::CFontManager: makes two font banks and two symbol maps behind counted pointers whose deleters run the object's own virtual destructor, and eight vertex buffers. Runs the row's object.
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
extern "C" void __cdecl NeverCalled() { printf("a function ran that no path of this test reaches\n"); exit(2); }       // class table entries and the like: the names only have to exist
#pragma comment(linker, "/alternatename:??1CBaseClassNonCopyable@@MAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:??1CFontManager@@UAE@XZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?DoIsBusy@CVertexBufferWin32@@EBE_NXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?DoLock@CVertexBufferWin32@@EAEPAEKKK@Z=_NeverCalled")
#pragma comment(linker, "/alternatename:?DoSizeof@CVertexBufferWin32@@EBEKXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?DoUnlock@CVertexBufferWin32@@EAEXXZ=_NeverCalled")
#pragma comment(linker, "/alternatename:?Uninitialise@CVertexBufferWin32@@QAEXXZ=_NeverCalled")
struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; }; struct Str { void* Data; };
static char g_log[40]; static int g_calls; static void Log(char c) { if (g_calls < 39) g_log[g_calls] = c; ++g_calls; }
static void* g_bank[2]; static void* g_map[2]; static int g_maps; static Str* g_names[2]; static int g_ended[4];
static void EndObject(void* p, int flags, unsigned int size, int kind) { CHECK(flags == 1 && SizeOf(p) == size); ++g_ended[kind]; free(p); }
extern "C" void __fastcall EndFont(void* p, void*, int flags) { EndObject(p, flags, 0x130, 0); } extern "C" void __fastcall EndStream(void* p, void*, int flags) { EndObject(p, flags, 0x190, 1); } extern "C" void __fastcall EndMap(void* p, void*, int flags) { EndObject(p, flags, 0x24, 2); }
extern "C" void __fastcall OpenBank(void* bank, void*, Str* name, long flags) { int i = bank == g_bank[1]; CHECK(bank == g_bank[i] && name == g_names[i] && flags == 0x48); Log(i ? 'P' : 'O'); }
static void* g_font_table[2], *g_stream_table[2], *g_map_table[2];
extern "C" void* __fastcall NewFont(void** p) { p[0] = g_font_table; Log('F'); return g_bank[0] = p; } extern "C" void* __fastcall NewStream(void** p) { p[0] = g_stream_table; Log('S'); return g_bank[1] = p; }
extern "C" void* __fastcall NewMap(void** p) { p[0] = g_map_table; Log('M'); if (g_maps < 2) g_map[g_maps++] = p; return p; }
extern "C" void __fastcall ReadMap(void* bank, void*, void* map, int b) { int i = bank == g_bank[1]; CHECK(bank == g_bank[i] && map == g_map[i] && !(b & 0xFF)); Log('C'); }
extern "C" void __fastcall InitStream(void* bank, void*, void* map) { CHECK(bank == g_bank[1] && map == g_map[1]); Log('I'); }
#pragma comment(linker, "/alternatename:??0CFontDataBank@@QAE@XZ=@NewFont@4")
#pragma comment(linker, "/alternatename:??0CStreamingFontDataBank@@QAE@XZ=@NewStream@4")
#pragma comment(linker, "/alternatename:??0CSymbolMap@@QAE@XZ=@NewMap@4")
#pragma comment(linker, "/alternatename:?CreateSymbolMap@CBankFile@@QBEXAAVCSymbolMap@@_N@Z=@ReadMap@16")
#pragma comment(linker, "/alternatename:?InitStreamingEntry@CStreamingFontDataBank@@QAEXAAVCSymbolMap@@@Z=@InitStream@12")
static int g_bases, g_buffers; extern "C" void* __fastcall BaseNew(void* p) { ++g_bases; return p; }
#pragma comment(linker, "/alternatename:??0CBaseClassNonCopyable@@IAE@XZ=@BaseNew@4")
extern "C" void __fastcall Resize(Vec* v, void*, unsigned int n, void* const* value) { CHECK(n == 8 && *value == 0 && !v->First); v->First = (char*)malloc(32); memset(v->First, 0, 32); v->Last = v->End = v->First + 32; }
#pragma comment(linker, "/alternatename:?resize@?$vector@PAVCVertexBufferWin32@@V?$allocator@PAVCVertexBufferWin32@@@std@@@std@@QAEXIABQAVCVertexBufferWin32@@@Z=@Resize@16")
extern "C" bool __fastcall InitBuffer(void* b, void*, int type, int vertices, int stride, unsigned long usage, int pool) { CHECK(SizeOf(b) == 0x34 && type == 0x144 && vertices == 0x12C && stride == 0x1C && usage == 8 && pool == 1); ++g_buffers; return true; }
#pragma comment(linker, "/alternatename:?Initialise@CVertexBufferWin32@@QAE_NW4EVertexType@@JJKW4EVertexBufferPool@@@Z=@InitBuffer@28")
extern "C" void* __fastcall Function(void* self, void*, Str* fonts, Str* stream);
#pragma comment(linker, "/alternatename:@Function@16=??0CFontManager@@QAE@ABVCCharString@@0@Z")
int main()
{
    g_font_table[0] = (void*)EndFont; g_stream_table[0] = (void*)EndStream; g_map_table[0] = (void*)EndMap; g_font_table[1] = g_stream_table[1] = (void*)OpenBank;
    for (int turn = 0; turn < 36; ++turn) {
        char self[0x40]; int data[2][3] = { { 0, turn % 3 == 1, 0 }, { 0, turn / 3 % 3 == 1, 0 } }, i; Str a = { turn % 3 ? data[0] : 0 }, b = { turn / 3 % 3 ? data[1] : 0 }; g_names[0] = &a; g_names[1] = &b;      // no text, a text without letters, a text
        bool first = turn % 3 == 1, second = turn / 3 % 3 == 1; FreshHeap(); memset(self, 0x5B, sizeof self); memset(g_log, 0, sizeof g_log); g_calls = g_maps = g_bases = g_buffers = 0; memset(g_ended, 0, sizeof g_ended);
        CHECK(Function(self, 0, &a, &b) == self); CHECK(!strcmp(g_log, first ? second ? "FMOCSMPCI" : "FMOCSM" : second ? "FMSMPCI" : "FMSM")); CHECK(g_bases == 9 && g_buffers == 8);
        static const int at[4] = { 0x4, 0xC, 0x14, 0x1C }; void* want[4] = { g_bank[0], g_bank[1], g_map[0], g_map[1] };
        for (i = 0; i < 4; ++i) { Info* info = At<Info*>(self, at[i] + 4); CHECK(At<void*>(self, at[i]) == want[i] && SizeOf(info) == 12 && info->Count == 1 && info->Object == want[i]); int kind = i < 2 ? i : 2, before = g_ended[kind]; info->Delete(0); CHECK(g_ended[kind] == before); info->Delete(info->Object); CHECK(g_ended[kind] == before + 1 && SizeOf(want[i]) == 0); free(info); }
        Vec* v = &At<Vec>(self, 0x24); for (i = 0; i < 8; ++i) free(At<void*>(v->First, 4 * i)); free(v->First); CHECK(At<int>(self, 0x30) == 0 && At<int>(self, 0x34) == 0 && self[0x38] == 1); HeapIsEmpty();
    }
    printf(g_fails ? "009e2e30_TEST FAIL\n" : "009e2e30_TEST PASS\n");
    return g_fails ? 1 : 0;
}
