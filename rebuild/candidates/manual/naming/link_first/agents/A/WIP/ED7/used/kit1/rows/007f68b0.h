//T CTCTargetingAI::GetPBestCreatureForInteractionType: the nearest AI creature (type flags 0x1F, all five bits) in the box of (long)sight radius round the targeting thing that passes the three filters. The sight radius comes from the component 0x34 of the thing. Runs the row's object with its copy of the search.
//M
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@PositionOf@4")
static char g_self[0x40]; static Thing g_parent; static int g_type; static float g_sight; static int g_asked[3]; static char g_eyes[4];
extern "C" const void* __fastcall Tools(const void* self) { CHECK(self == g_self); return g_tools; }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CTCBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
extern "C" float __fastcall Sight(const void* eyes) { CHECK(eyes == g_eyes); return g_sight; }
#pragma comment(linker, "/alternatename:?GetSightRadius@CTCPerceiveThing@@QBEMXZ=@Sight@4")
// each filter looks at one bit of the thing's own answer, and no filter may see a thing that is not an AI creature
static int g_answer[24]; static bool Ask(int n, const Thing* t) { int i = t - g_things; CHECK(i >= 0 && i < g_count && (At<unsigned long>(t, 0x6C) & 0x1F) == 0x1F); CHECK((g_answer[i] & ((1 << n) - 1)) == (1 << n) - 1); ++g_asked[n]; return (g_answer[i] >> n & 1) != 0; }
extern "C" bool __fastcall Available(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_parent && At<int>(f, 4) == g_type); return Ask(0, t); }
extern "C" bool __fastcall Aware(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_parent); return Ask(1, t); }
extern "C" bool __fastcall Incapacitated(const void*, void*, const Thing* t) { return !Ask(2, t); }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsAvailableForCreatureInteraction@@QBE_NABVCThingAICreature@@@Z=@Available@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsAICreatureAwareOf@@QBE_NABVCThingCreatureBase@@@Z=@Aware@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsIncapacitated@@QBE_NABVCThing@@@Z=@Incapacitated@12")
extern "C" Thing* __fastcall Function(const void* self, void*, int type);
#pragma comment(linker, "/alternatename:@Function@12=?GetPBestCreatureForInteractionType@CTCTargetingAI@@UBEPAVCThingCreatureBase@@W4ECreatureInteractionType@@@Z")
struct Part { int Type; void* Component; }; static Part g_parts[9];
static void Parent(float x, float y, float sight)
{
    MakeThing(&g_parent, 0x1F); g_parent.Pos[0] = x; g_parent.Pos[1] = y; g_parent.Pos[2] = 3; At<Thing*>(g_self, 4) = &g_parent; g_type = Random(9); g_sight = sight;
    int below = Random(5), above = Random(5); for (int i = 0; i < below + 1 + above; ++i) { g_parts[i].Type = 0x34 + 3 * (i - below); g_parts[i].Component = i == below ? g_eyes : (void*)0x66; }
    At<Part*>(&g_parent, 0x44) = g_parts; At<Part*>(&g_parent, 0x48) = g_parts + below + 1 + above; At<unsigned long>(&g_parent, 0x24) = 1u << (0x34 - 32);
}
int main()
{
    g_searchID = 10; int n;
    for (n = 0; n < 4000; ++n) {
        RandomThings(Random(12)); float x = Random(140) * 0.25f - 2, y = Random(80) * 0.25f - 2, sight = Random(50) * 0.25f; Parent(x, y, sight);
        for (int i = 0; i < g_count; ++i) { g_answer[i] = Random(3) ? 7 : Random(8); g_things[i].Pass = g_answer[i] == 7; }
        long r = (long)sight, cx = (long)x, cy = (long)y; Box area = { cx - r, cy - r, cx + r, cy + r }; Thing* want = Nearest(g_parent.Pos, area, 0x1F); unsigned long before = g_searchID;
        CHECK(Function(g_self, 0, g_type) == want); After(1, before); CHECK(!memcmp(&g_area, &area, sizeof area));
    }
    ClearMaps(); g_count = 0; Put(0x0F, 9, 9, 3); Thing* far_one = Put(0x1F, 12, 9, 3); Put(0x1E, 9, 9, 3); Put(7, 9, 9, 3);      // the nearer ones are not AI creatures
    Parent(9, 9, 6); for (n = 0; n < 4; ++n) g_answer[n] = 7; for (n = 0; n < 3; ++n) g_asked[n] = 0; CHECK(Function(g_self, 0, g_type) == far_one); for (n = 0; n < 3; ++n) CHECK(g_asked[n] == 1);
//E
