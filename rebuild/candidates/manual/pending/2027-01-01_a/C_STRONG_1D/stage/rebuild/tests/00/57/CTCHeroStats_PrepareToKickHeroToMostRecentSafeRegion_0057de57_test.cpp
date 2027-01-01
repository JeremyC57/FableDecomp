// Behaviour test for 0x0057DE57, on the row's own object: CTCHeroStats::PrepareToKickHeroToMostRecentSafeRegion -- the search for a marker REGION_KICK_TO_POINT of the current region (scan flag,
// definition name, script data, in this order, up to the first hit) ends it; else the regions in the order of their names, and the exit time of the current one becomes the current frame.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdarg.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { ++g_fails; printf("line %d: %s\n", __LINE__, #c); } } while (0)
static char g_log[16384], g_want[16384]; static void Add(char* to, const char* format, ...) { va_list v; va_start(v, format); vsprintf(to + strlen(to), format, v); va_end(v); strcat(to, " "); }
template<class T> static T& At(void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned long g_seed = 1; static int Roll(int n) { g_seed = g_seed * 214013 + 2531011; return (int)((g_seed >> 16) & 0x7fff) % n; }
// a tree node of the library: colour (1 black), parent, left, right, then the value; the head's parent is the root, its left and right the first and the last node
struct TNode { long Colour; TNode *Parent, *Left, *Right; long Key; };
static void Empty(TNode* head) { head->Colour = 0; head->Parent = 0; head->Left = head->Right = head; }
static void Insert(TNode* head, TNode* node)
{
    TNode *parent = head, *at = head->Parent; while (at) { parent = at; at = node->Key < at->Key ? at->Left : at->Right; }
    node->Parent = parent; node->Left = node->Right = 0; node->Colour = parent == head;
    if (parent == head) head->Parent = head->Left = head->Right = node; else if (node->Key < parent->Key) { parent->Left = node; if (head->Left == parent) head->Left = node; } else { parent->Right = node; if (head->Right == parent) head->Right = node; }
}
static int g_strings;                                                                                     // a string is its number; how many live

extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?PrepareToKickHeroToMostRecentSafeRegion@CTCHeroStats@@QAEXXZ")
struct TRegionNode { TNode Node; long Status[17]; }; static TRegionNode g_nodes[8]; static TNode g_head; static int g_count; static long g_fine[8];
static char g_hero[0x40], g_old[0x40], g_map, g_world, g_tools, g_region[0x40], g_things[5][4]; static long g_current, g_frame; static bool g_scan[5], g_name[5], g_data[5];
struct TLink { TLink *Next, *Prev; void* Data; }; static TLink g_ring, g_links[5]; static TLink* g_list = &g_ring; static int g_thingCount; enum { KICK_NAME = 9999 };
extern "C" void* __fastcall MapOf(void* self) { CHECK(self == g_hero); return &g_map; }
extern "C" void* __fastcall WorldOf(void* self) { CHECK(self == g_hero); Add(g_log, "world"); return &g_world; }
extern "C" void* __fastcall ToolsOf(void* self) { CHECK(self == g_hero); return &g_tools; }
extern "C" long __fastcall LoadedRegion(void* self) { CHECK(self == &g_map); return 42; }
extern "C" void* __fastcall RegionAt(void* self, void*, long n) { CHECK(self == &g_map && n == 42); return g_region; }
extern "C" void* __fastcall MakeString(long* self, void*, const char* text, long length) { CHECK(!strcmp(text, "REGION_KICK_TO_POINT") && length == -1); *self = KICK_NAME; ++g_strings; return self; }
extern "C" void* __fastcall CopyString(long* self, void*, const long* from) { *self = *from; ++g_strings; return self; }
extern "C" void __fastcall EndString(long* self) { CHECK(*self); --g_strings; *self = 0; }
extern "C" bool __fastcall Differs(const long* self, void*, const long* other) { return *self != *other; }
extern "C" void* __fastcall TypeList(void* self, void*, long type) { CHECK(self == &g_tools && type == 11); Add(g_log, "list"); return &g_list; }
static int Thing(const void* p) { int i = ((const char*)p - g_things[0]) / 4; CHECK(i >= 0 && i < g_thingCount && p == g_things[i]); return i; }
extern "C" bool __fastcall InScans(void* thing) { int i = Thing(thing); Add(g_log, "scan%d", i); return g_scan[i]; }
extern "C" bool __fastcall HasName(const long* self, void*, void* thing) { int i = Thing(thing); CHECK(*self == KICK_NAME); Add(g_log, "name%d", i); return g_name[i]; }
extern "C" bool __fastcall HasData(const long* self, void*, void* thing) { int i = Thing(thing); CHECK(*self == g_current); Add(g_log, "data%d", i); return g_data[i]; }
static int Region(const long* name) { for (int i = 0; i < g_count; ++i) if (g_nodes[i].Node.Key == *name) return i; CHECK(!"region"); return 0; }
extern "C" void __fastcall Outstanding(void* self, void*, const long* name, long* fine, long* frames) { int i = Region(name); CHECK(self == g_hero && name == &g_nodes[i].Node.Key && fine != frames); Add(g_log, "fine%d", *name); *frames = 0x7000 + i; *fine = g_fine[i]; }
extern "C" void* __fastcall Index(void* self, void*, const long* name) { CHECK(self == g_hero + 0xc && *name == g_current); Add(g_log, "index"); return g_nodes[Region(name)].Status; }
extern "C" long __fastcall Frame() { Add(g_log, "frame"); return g_frame; }
#pragma comment(linker, "/alternatename:?PeekWorldMap@CTCBase@@IBEABVCWorldMap@@XZ=@MapOf@4")
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@WorldOf@4")
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CTCBase@@IBEABVCThingSearchTools@@XZ=@ToolsOf@4")
#pragma comment(linker, "/alternatename:?GetLoadedRegion@CWorldMap@@QBEJXZ=@LoadedRegion@4")
#pragma comment(linker, "/alternatename:?GetRegion@CWorldMap@@QBEABVCRegion@@J@Z=@RegionAt@12")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@PBDJ@Z=@MakeString@16")
#pragma comment(linker, "/alternatename:??0CCharString@@QAE@ABV0@@Z=@CopyString@12")
#pragma comment(linker, "/alternatename:??1CCharString@@QAE@XZ=@EndString@4")
#pragma comment(linker, "/alternatename:??9CCharString@@QBE_NABV0@@Z=@Differs@12")
#pragma comment(linker, "/alternatename:?PeekTypeList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@J@Z=@TypeList@12")
#pragma comment(linker, "/alternatename:?IsIncludedInThingScans@CThing@@QBE_NXZ=@InScans@4")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasDefName@@QBE_NABVCThing@@@Z=@HasName@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_HasScriptData@@QBE_NABVCThing@@@Z=@HasData@12")
#pragma comment(linker, "/alternatename:?GetOutstandingFineAndFramesLeft@CTCHeroStats@@QAEXABVCCharString@@AAJ1@Z=@Outstanding@20")
#pragma comment(linker, "/alternatename:??A?$map@VCCharString@@UMirroredCriminalStatus@CTCHeroStats@@U?$less@VCCharString@@@std@@V?$allocator@U?$pair@$$CBVCCharString@@UMirroredCriminalStatus@CTCHeroStats@@@std@@@5@@std@@QAEAAUMirroredCriminalStatus@CTCHeroStats@@ABVCCharString@@@Z=@Index@12")
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
int main()
{
    int founds = 0, updates = 0, kept = 0;
    for (int k = 0; k < 20000 && g_fails < 5; ++k) {
        int i, j; g_log[0] = 0; strcpy(g_want, "list "); g_strings = 0; memset(g_hero, 0x5A, sizeof g_hero); memset(g_region, 0x5A, sizeof g_region); g_count = Roll(9); g_frame = 5000 + Roll(1000); Empty(&g_head);
        for (i = 0; i < g_count; ++i) { bool twice; do { g_nodes[i].Node.Key = 1 + Roll(40); twice = false; for (j = 0; j < i; ++j) twice |= g_nodes[j].Node.Key == g_nodes[i].Node.Key; } while (twice); memset(g_nodes[i].Status, 0x5A, sizeof g_nodes[i].Status); g_nodes[i].Status[11] = Roll(3) ? Roll(300) : -Roll(3); g_fine[i] = Roll(3) ? 0 : Roll(3) - 1; Insert(&g_head, &g_nodes[i].Node); }
        g_current = g_count ? g_nodes[Roll(g_count)].Node.Key : 7; At<long>(g_region, 0x18) = g_current; At<void*>(g_hero, 0xc) = &g_head; At<int>(g_hero, 0x10) = g_count;
        g_thingCount = Roll(6); g_ring.Next = g_ring.Prev = &g_ring; bool found = false; int rare = Roll(2) ? 2 : 6;
        for (i = 0; i < g_thingCount; ++i) { TLink& l = g_links[i]; l.Data = g_things[i]; l.Next = &g_ring; l.Prev = g_ring.Prev; g_ring.Prev->Next = &l; g_ring.Prev = &l; g_scan[i] = Roll(3) != 0; g_name[i] = Roll(rare) == 0; g_data[i] = Roll(rare) == 0;
            if (!found) { Add(g_want, "scan%d", i); if (g_scan[i]) { Add(g_want, "name%d", i); if (g_name[i]) { Add(g_want, "data%d", i); found = g_data[i]; } } } }
        static TRegionNode want[8]; memcpy(want, g_nodes, sizeof want); memcpy(g_old, g_hero, sizeof g_old);
        if (!found) { long most = 0; for (long key = 1; key <= 40; ++key) for (i = 0; i < g_count; ++i) if (g_nodes[i].Node.Key == key) { Add(g_want, "fine%d", key); if (g_fine[i] == 0 && key != g_current && g_nodes[i].Status[11] > most) most = g_nodes[i].Status[11]; }
            if (most) { Add(g_want, "index"); i = Region(&g_current); if (g_nodes[i].Status[11] > 0) { Add(g_want, "world"); Add(g_want, "frame"); Add(g_want, "index"); want[i].Status[11] = g_frame; ++updates; } else ++kept; } } else ++founds;
        Function(g_hero); if (strcmp(g_log, g_want)) { ++g_fails; printf("case %d: ran      %s\n   expected %s\n", k, g_log, g_want); }
        CHECK(g_strings == 0 && !memcmp(want, g_nodes, sizeof want) && !memcmp(g_old, g_hero, sizeof g_old));
    }
    CHECK(founds > 1000 && updates > 1000 && kept > 500);
    printf(g_fails ? "0057de57_TEST FAIL\n" : "0057de57_TEST PASS\n");
    return g_fails ? 1 : 0;
}
