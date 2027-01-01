//T CTCTargetingAI::GetPBestCreatureForInteractionTypeWithinRangeLimit: the nearest AI creature (type flags 0x1F, all five bits) in the box of (long)max round the targeting thing that passes the four filters. Runs the row's object with its copy of the search.
//M
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@PositionOf@4")
static char g_self[0x40]; static Thing g_parent; static int g_type; static float g_min, g_max; static int g_asked[4];
extern "C" const void* __fastcall Tools(const void* self) { CHECK(self == g_self); return g_tools; }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CTCBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
// each filter looks at one bit of the thing's own answer, and no filter may see a thing that is not an AI creature
static int g_answer[24]; static bool Ask(int n, const Thing* t) { int i = t - g_things; CHECK(i >= 0 && i < g_count && (At<unsigned long>(t, 0x6C) & 0x1F) == 0x1F); CHECK((g_answer[i] & ((1 << n) - 1)) == (1 << n) - 1); ++g_asked[n]; return (g_answer[i] >> n & 1) != 0; }
extern "C" bool __fastcall Available(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_parent && At<int>(f, 4) == g_type); return Ask(0, t); }
extern "C" bool __fastcall InRange(const void* f, void*, const Thing* t) { CHECK(!memcmp(f, g_parent.Pos, 12) && At<float>(f, 12) == g_min && At<float>(f, 16) == g_max); return Ask(1, t); }
extern "C" bool __fastcall SeeEachOther(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_parent); return Ask(2, t); }
extern "C" bool __fastcall Unconscious(const void*, void*, const Thing* t) { return !Ask(3, t); }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsAvailableForCreatureInteraction@@QBE_NABVCThingAICreature@@@Z=@Available@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_In2DRangeLimit@@QBE_NABVCThing@@@Z=@InRange@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_CanSeeEachOther@@QBE_NABVCThingCreatureBase@@@Z=@SeeEachOther@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsUnconscious@@QBE_NABVCThing@@@Z=@Unconscious@12")
extern "C" Thing* __fastcall Function(const void* self, void*, int type, float min, float max);
#pragma comment(linker, "/alternatename:@Function@20=?GetPBestCreatureForInteractionTypeWithinRangeLimit@CTCTargetingAI@@UBEPAVCThingCreatureBase@@W4ECreatureInteractionType@@MM@Z")
static void Run(float x, float y, float max)
{
    MakeThing(&g_parent, 0x1F); g_parent.Pos[0] = x; g_parent.Pos[1] = y; g_parent.Pos[2] = 3; At<Thing*>(g_self, 4) = &g_parent; g_type = Random(9); g_min = 0.5f; g_max = max;
    for (int i = 0; i < g_count; ++i) { g_answer[i] = Random(3) ? 15 : Random(16); g_things[i].Pass = g_answer[i] == 15; }
    long r = (long)max, cx = (long)x, cy = (long)y; Box area = { cx - r, cy - r, cx + r, cy + r }; Thing* want = Nearest(g_parent.Pos, area, 0x1F); unsigned long before = g_searchID;
    CHECK(Function(g_self, 0, g_type, g_min, g_max) == want); After(1, before); CHECK(!memcmp(&g_area, &area, sizeof area));
}
int main()
{
    g_searchID = 10; int n;
    for (n = 0; n < 4000; ++n) { RandomThings(Random(12)); Run(Random(140) * 0.25f - 2, Random(80) * 0.25f - 2, Random(50) * 0.25f); }
    ClearMaps(); g_count = 0; Put(0x0F, 9, 9, 3); Thing* far_one = Put(0x1F, 12, 9, 3); Put(0x1E, 9, 9, 3); Put(7, 9, 9, 3);      // the nearer ones are not AI creatures
    MakeThing(&g_parent, 0x1F); g_parent.Pos[0] = 9; g_parent.Pos[1] = 9; g_parent.Pos[2] = 3; At<Thing*>(g_self, 4) = &g_parent; for (n = 0; n < 4; ++n) { g_answer[n] = 15; g_asked[n] = 0; } g_type = 2; g_min = 0; g_max = 6;
    CHECK(Function(g_self, 0, 2, 0, 6) == far_one); for (n = 0; n < 4; ++n) CHECK(g_asked[n] == 1);
//E
