// Behaviour test for 0x00947EB0, CAIStateGroup_GoToPub::GetObjectWithScriptName: one random object (type flags 0x807, all four bits) of the things with the script name, or none. Runs the row's object with its copy of the search.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
// the thing: type number +0x10, unique id +0x18, type flags +0x6C, life and scan bits +0x91; the rest belongs to the test
enum { ALIVE_AND_SCANNED = 0x0C };
struct Thing { char Object[0x1A0]; float Pos[3]; bool Pass; void* Mapwho[0x20]; bool Seen; };
static Thing g_things[24]; static int g_count;
static const unsigned long g_flags[] = { 0, 1, 3, 7, 0xB, 0xE, 0xF, 0x17, 0x1E, 0x1F, 0x47, 0x80, 0x87, 0x800, 0x805, 0x806, 0x807, 0x887, 0x1F | 0x800, 0x8007, 0xFFFFFFFFu, 0xFFFFF7FFu, 0xFFFFFF7Fu, 0xFFFFFFEFu };
static void MakeThing(Thing* t, unsigned long flags) { memset(t, 0, sizeof *t); At<unsigned long>(t, 0x6C) = flags; At<unsigned char>(t, 0x91) = ALIVE_AND_SCANNED; t->Pass = true; }
static char g_heap[0x40000]; static unsigned int g_top; static int g_on, g_mallocs, g_frees;      // the heap of the function: every block filled, every block given back once
extern "C" void* __cdecl malloc(unsigned int size) { char* p = g_heap + g_top + 8; g_top += (size + 23) & ~7u; if (g_top > sizeof g_heap) exit(3); *(unsigned int*)(p - 8) = 0x600D; memset(p, 0x5B, size); if (g_on) ++g_mallocs; return p; }
extern "C" void __cdecl free(void* p) { if (!g_on || !p) return; CHECK(((unsigned int*)p)[-2] == 0x600D); ((unsigned int*)p)[-2] = 0xDEAD; ++g_frees; }
static unsigned int g_bottom; static void FreshHeap() { if (!g_bottom) g_bottom = g_top + 0x4000; g_top = g_bottom; g_mallocs = g_frees = 0; g_on = 1; }
static void HeapIsEmpty() { g_on = 0; CHECK(g_mallocs == g_frees); }
// the list of all things, as PeekClassList hands it on
struct Link { Link* Next; Link* Previous; Thing* Data; }; static Link g_links[25]; static Link* g_all = g_links; static char g_tools[0x18];
extern "C" const void* __fastcall ClassList(const void* tools) { CHECK(tools == g_tools); return &g_all; }
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@ClassList@4")
static void Chain() { for (int i = 0; i <= g_count; ++i) { g_links[i].Next = &g_links[i == g_count ? 0 : i + 1]; g_links[i].Previous = &g_links[i ? i - 1 : g_count]; g_links[i].Data = i ? &g_things[i - 1] : 0; } }
static bool IsScanned(const Thing* t) { unsigned char b = At<unsigned char>(t, 0x91); return (b & 4) && (b & 8) && !(b & 1) && !(b & 0x20); }
static void RandomList(int n) { for (g_count = 0; g_count < n; ++g_count) { Thing* t = &g_things[g_count]; MakeThing(t, g_flags[Random(sizeof g_flags / 4)]); t->Pass = Random(4) != 0; if (Random(4) == 0) At<unsigned char>(t, 0x91) = (unsigned char)Random(64); } Chain(); }
static int Wanted(unsigned long mask, Thing** found) { int n = 0; for (int i = 0; i < g_count; ++i) if (IsScanned(&g_things[i]) && (At<unsigned long>(&g_things[i], 0x6C) & mask) == mask && g_things[i].Pass) found[n++] = &g_things[i]; return n; }
static char g_self[0x40]; static unsigned long g_seed; struct Str { const char* Text; }; static int g_strings;
extern "C" const void* __fastcall Tools(const void* self) { CHECK(self == g_self); return g_tools; }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
extern "C" unsigned long* __fastcall Seed(const void* self) { CHECK(self == g_self); return &g_seed; }
#pragma comment(linker, "/alternatename:?GetPWorldSeed@CAIStateGroupBase@@IBEPAKXZ=@Seed@4")
extern "C" unsigned long __fastcall Ror13(unsigned long v) { return v >> 13 | v << 19; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Ror13@4")
extern "C" Str* __fastcall CopyStr(Str* self, void*, const Str* x) { ++g_strings; self->Text = x->Text; return self; }
extern "C" void __fastcall FreeStr(Str* self) { --g_strings; self->Text = 0; }
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyStr@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@FreeStr@4")
extern "C" bool __fastcall HasName(const Str* f, void*, const Thing* t) { CHECK(f->Text && !strcmp(f->Text, "pub") && g_strings == 1); CHECK(IsScanned(t) && (At<unsigned long>(t, 0x6C) & 0x807) == 0x807); return t->Pass; }
#pragma comment(linker, "/alternatename:??RCThingFilter_HasScriptName@@QBE_NABVCThing@@@Z=@HasName@12")
extern "C" Thing* __fastcall Function(void* self, void*, const Str* name);
#pragma comment(linker, "/alternatename:@Function@12=?GetObjectWithScriptName@CAIStateGroup_GoToPub@@IAEPAVCThingObject@@ABVCCharString@@@Z")
static void Run()
{
    Str name = { "pub" }; Thing* found[24]; int n = Wanted(0x807, found); unsigned long old = g_seed, next = Ror13(old * 0x24A1 + 0x24DF);
    FreshHeap(); Thing* r = Function(g_self, 0, &name); HeapIsEmpty(); CHECK(g_mallocs == n + 1 && g_strings == 0); CHECK(r == (n ? found[next % n] : 0)); CHECK(g_seed == (n ? next : old));
}
int main()
{
    int n; for (n = 0; n < 6000; ++n) { RandomList(Random(20)); g_seed = g_random; Run(); }
    for (n = 0; n < 3; ++n) { MakeThing(&g_things[0], 7); MakeThing(&g_things[1], n == 1 ? 0x807 : 0x806); MakeThing(&g_things[2], 0x800); MakeThing(&g_things[3], n ? 0xFFF : 0x87); g_count = 4; Chain(); Run(); }      // a game object (7) that is no object is never the answer
    printf(g_fails ? "00947eb0_TEST FAIL\n" : "00947eb0_TEST PASS\n");
    return g_fails ? 1 : 0;
}
