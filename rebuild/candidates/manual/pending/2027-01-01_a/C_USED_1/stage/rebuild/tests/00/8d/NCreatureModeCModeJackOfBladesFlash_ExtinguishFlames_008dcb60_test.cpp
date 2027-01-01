// Behaviour test for 0x008DCB60, NCreatureMode::CModeJackOfBladesFlash::ExtinguishFlames: the burning effect (component 0x89) goes from the target, when it lives and is the thing that the creature perceives, and from every living AI creature (type flags 0x1F, all five bits) but the creature itself. Runs the row's object with its copy of the search.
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
static char g_self[0xA0], g_world[0x40], g_eyes[4]; static Thing g_creature, g_target, g_other; static Thing* g_perceived; static int g_looks; static Thing* g_removed[32]; static int g_removals;
extern "C" Thing* __fastcall Item(const void* pointer) { return At<Thing*>(pointer, 4); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
extern "C" Thing* __fastcall Perceived(const void* eyes) { CHECK(eyes == g_eyes); ++g_looks; return g_perceived; }
#pragma comment(linker, "/alternatename:?GetPerceivedThing@CTCPerceiveThing@@QBEPBVCThing@@XZ=@Perceived@4")
extern "C" void* __fastcall World(const void* self) { CHECK(self == g_self); return g_world; }
#pragma comment(linker, "/alternatename:?GetWorld@CModeBase@CTCCreatureModeManager@@QBEAAVCWorld@@XZ=@World@4")
extern "C" void __fastcall RemovePart(Thing* t, void*, int type) { CHECK(type == 0x89); if (g_removals < 32) g_removed[g_removals] = t; ++g_removals; }
#pragma comment(linker, "/alternatename:?RemoveTC@CThing@@QAEXW4ETCInterfaceType@@@Z=@RemovePart@12")
extern "C" bool __fastcall IsNot(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_creature); CHECK(IsScanned(t) && (At<unsigned long>(t, 0x6C) & 0x1F) == 0x1F); return t->Pass; }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsNot@@QBE_NABVCThing@@@Z=@IsNot@12")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?ExtinguishFlames@CModeJackOfBladesFlash@NCreatureMode@@AAEXXZ")
struct Part { int Type; void* Component; }; static Part g_parts[9];
static void Run(int target, int perceived, bool can_see)
{
    Thing* want[40]; int n = 0, looks = 0; At<Thing*>(g_self, 0x7C) = &g_creature; At<Thing*>(g_self, 0x80 + 4) = target ? &g_target : 0; At<void*>(g_world, 0x20) = g_tools;
    MakeThing(&g_creature, 0x1F); MakeThing(&g_target, 0x1F); MakeThing(&g_other, 0x1F); if (target == 2) At<unsigned char>(&g_target, 0x91) |= 1; g_perceived = perceived == 0 ? 0 : perceived == 1 ? &g_target : &g_other; if (perceived == 3) At<unsigned char>(&g_other, 0x91) |= 1;
    int below = Random(5), above = Random(5); for (int i = 0; i < below + 1 + above; ++i) { g_parts[i].Type = 0x34 + 3 * (i - below); g_parts[i].Component = i == below ? g_eyes : (void*)0x66; }
    At<Part*>(&g_creature, 0x44) = g_parts; At<Part*>(&g_creature, 0x48) = g_parts + below + 1 + above; At<unsigned long>(&g_creature, 0x24) = can_see ? 1u << (0x34 - 32) : ~(1u << (0x34 - 32));
    if (target == 1 && can_see) { looks = perceived == 1 || perceived == 2 ? 2 : 1; if (perceived == 1) want[n++] = &g_target; }
    n += Wanted(0x1F, want + n); g_looks = g_removals = 0; FreshHeap(); Function(g_self); HeapIsEmpty(); CHECK(g_looks == looks && g_removals == n); for (int k = 0; k < n && k < 32; ++k) CHECK(g_removed[k] == want[k]);
}
int main()
{
    int n; for (n = 0; n < 6000; ++n) { RandomList(Random(20)); Run(Random(3), Random(4), Random(4) != 0); }
    MakeThing(&g_things[0], 0xF); MakeThing(&g_things[1], 0x1F); MakeThing(&g_things[2], 0x1E); MakeThing(&g_things[3], 3); g_count = 4; Chain(); Run(0, 0, false); CHECK(g_removals == 1 && g_removed[0] == &g_things[1]);      // a creature that is no AI creature keeps its flames
    printf(g_fails ? "008dcb60_TEST FAIL\n" : "008dcb60_TEST PASS\n");
    return g_fails ? 1 : 0;
}
