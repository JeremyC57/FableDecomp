// the list of all things, as PeekClassList hands it on
struct Link { Link* Next; Link* Previous; Thing* Data; }; static Link g_links[25]; static Link* g_all = g_links; static char g_tools[0x18];
extern "C" const void* __fastcall ClassList(const void* tools) { CHECK(tools == g_tools); return &g_all; }
#pragma comment(linker, "/alternatename:?PeekClassList@CThingSearchTools@@IBEABV?$list@PAVCClass@@V?$allocator@PAVCClass@@@std@@@std@@XZ=@ClassList@4")
static void Chain() { for (int i = 0; i <= g_count; ++i) { g_links[i].Next = &g_links[i == g_count ? 0 : i + 1]; g_links[i].Previous = &g_links[i ? i - 1 : g_count]; g_links[i].Data = i ? &g_things[i - 1] : 0; } }
static bool IsScanned(const Thing* t) { unsigned char b = At<unsigned char>(t, 0x91); return (b & 4) && (b & 8) && !(b & 1) && !(b & 0x20); }
static void RandomList(int n) { for (g_count = 0; g_count < n; ++g_count) { Thing* t = &g_things[g_count]; MakeThing(t, g_flags[Random(sizeof g_flags / 4)]); t->Pass = Random(4) != 0; if (Random(4) == 0) At<unsigned char>(t, 0x91) = (unsigned char)Random(64); } Chain(); }
static int Wanted(unsigned long mask, Thing** found) { int n = 0; for (int i = 0; i < g_count; ++i) if (IsScanned(&g_things[i]) && (At<unsigned long>(&g_things[i], 0x6C) & mask) == mask && g_things[i].Pass) found[n++] = &g_things[i]; return n; }
