//T CTCTargetingBase::UpdateNearestInterestingThing: once in FPS frames (by the thing's id) the new target is the override thing when it is nearer than 4, else the nearest physical thing (type flags 3, both bits) in the box of 4 that passes the filters, alive, in the same volume and on the same navigation layer; a target that is still seen in the box stays unless a creature (type 2) was found. Runs the row's object with its copy of the search.
//M
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@PositionOf@4")
static char g_self[0x40]; static Thing g_parent, g_old, g_override; static long g_frame; static bool g_volume, g_layer, g_fov; static char g_world[4], g_worldMap[4]; static void* g_worldTable[16]; static Thing* g_set; static int g_sets, g_navs, g_volumes, g_fovs; static Thing* g_found;
extern "C" long g_fps; long g_fps = 1;
#pragma comment(linker, "/alternatename:?ConstantFPS@CMainGameComponent@@1JA=_g_fps")
extern "C" const void* __fastcall Tools(const void* self) { CHECK(self == g_self); return g_tools; }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CTCBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
extern "C" void* __fastcall World(const void* self) { CHECK(self == g_self); return g_world; }
#pragma comment(linker, "/alternatename:?GetWorld@CTCBase@@IBEAAVCWorld@@XZ=@World@4")
extern "C" long __fastcall Frame() { return g_frame; }
#pragma comment(linker, "/alternatename:?GetFrame@CWorld@@SIJXZ=@Frame@0")
static void* __fastcall WorldMap(void* world) { CHECK(world == g_world); return g_worldMap; }
extern "C" long __fastcall NavigationLayer(const void* map, void*, const float* pos, const void* thing) { CHECK(map == g_worldMap && thing == 0); ++g_navs; if (pos == g_parent.Pos) return 5; CHECK(g_found && pos == g_found->Pos); return g_layer ? 5 : 6; }
#pragma comment(linker, "/alternatename:?GetNavigationLayerAt@CWorldMap@@QBEJABVC3DVector@@PBVCThing@@@Z=@NavigationLayer@16")
extern "C" Thing* __fastcall Item(const void* pointer) { return At<Thing*>(pointer, 4); }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
extern "C" void __fastcall SetTarget(void* self, void*, Thing* t) { CHECK(self == g_self); ++g_sets; g_set = t; }
#pragma comment(linker, "/alternatename:?SetPNearestInterestingThing@CTCTargetingBase@@IAEXPAVCThing@@@Z=@SetTarget@12")
extern "C" bool __fastcall InFov(const void* creature, void*, const Thing* t, bool head) { CHECK(creature == &g_parent && t == &g_old && !head); ++g_fovs; return g_fov; }
#pragma comment(linker, "/alternatename:?IsThingInFOV@CThingCreatureBase@@QBE_NABVCThing@@_N@Z=@InFov@16")
extern "C" bool __fastcall Contains(const Box* b, void*, const long* p) { return p[0] >= b->X0 && p[1] >= b->Y0 && p[0] < b->X1 && p[1] < b->Y1; }
#pragma comment(linker, "/alternatename:?ContainsPoint@C2DBoxI@@QBE_NABVC2DCoordI@@@Z=@Contains@12")
extern "C" void* __fastcall MakeVolume(void* f, void*, const Thing* t, bool b) { CHECK(t == &g_parent && !b); return f; }
#pragma comment(linker, "/alternatename:??0CThingFilter_IsInSameVolumeContextAsThing@@QAE@ABVCThing@@_N@Z=@MakeVolume@16")
extern "C" bool __fastcall SameVolume(const void*, void*, const Thing* t) { CHECK(t == g_found); ++g_volumes; return g_volume; }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsInSameVolumeContextAsThing@@QBE_NABVCThing@@@Z=@SameVolume@12")
// each filter looks at one bit of the thing's own answer, and no filter may see a thing that is not a physical thing
static int g_answer[24]; static bool Ask(int n, const Thing* t) { int i = t - g_things; CHECK(i >= 0 && i < g_count && (At<unsigned long>(t, 0x6C) & 3) == 3); CHECK((g_answer[i] & ((1 << n) - 1)) == (1 << n) - 1); return (g_answer[i] >> n & 1) != 0; }
extern "C" bool __fastcall Interesting(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_parent); return Ask(0, t); }
extern "C" bool __fastcall CreatureFov(const void* f, void*, const Thing* t) { CHECK(At<Thing*>(f, 0) == &g_parent && !At<bool>(f, 4)); return Ask(1, t); }
extern "C" bool __fastcall Perceptible(const void*, void*, const Thing* t) { return Ask(2, t); }
#pragma comment(linker, "/alternatename:??RCThingFilter_IsInterestingToCreature@@QBE_NABVCThing@@@Z=@Interesting@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsInCreatureFOV@@QBE_NABVCThing@@@Z=@CreatureFov@12")
#pragma comment(linker, "/alternatename:??RCThingFilter_IsPerceptible@@QBE_NABVCThing@@@Z=@Perceptible@12")
extern "C" void __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?UpdateNearestInterestingThing@CTCTargetingBase@@MAEXXZ")
int main()
{
    g_searchID = 10; g_worldTable[0x34 / 4] = (void*)WorldMap; At<void**>(g_world, 0) = g_worldTable; int n, reached[6] = { 0 };
    for (n = 0; n < 30000; ++n) {
        static const long fps[] = { 1, 3, 60 }; static const float far_off[] = { 0, 3, 3.75f, 4, 5 };
        RandomThings(Random(9)); for (int i = 0; i < g_count; ++i) { g_answer[i] = Random(4) ? 7 : Random(8); g_things[i].Pass = g_answer[i] == 7; At<unsigned char>(&g_things[i], 0x10) = (unsigned char)Random(4); if (Random(6) == 0) At<unsigned char>(&g_things[i], 0x91) |= 1; }
        MakeThing(&g_parent, 0xF); g_parent.Pos[0] = Random(140) * 0.25f - 2; g_parent.Pos[1] = Random(80) * 0.25f - 2; g_parent.Pos[2] = 3; __int64 id = ((__int64)(Random(9) - 4) << 32) + Random(200) - 100; At<__int64>(&g_parent, 0x18) = id;
        MakeThing(&g_old, 3); g_old.Pos[0] = g_parent.Pos[0] + Random(14) - 7; g_old.Pos[1] = g_parent.Pos[1] + Random(14) - 7; MakeThing(&g_override, 3); memcpy(g_override.Pos, g_parent.Pos, 12); g_override.Pos[Random(2)] += far_off[Random(5)]; g_override.Pos[2] = 99;
        bool old = Random(3) != 0, over = Random(4) == 0, ignore = Random(8) == 0; g_volume = Random(4) != 0; g_layer = Random(4) != 0; g_fov = Random(4) != 0; g_frame = Random(300) - 100; g_fps = fps[Random(3) ? 0 : Random(3)];
        memset(g_self, 0, sizeof g_self); At<Thing*>(g_self, 4) = &g_parent; At<bool>(g_self, 0xC) = ignore; At<Thing*>(g_self, 0xD + 4) = old ? &g_old : 0; At<Thing*>(g_self, 0x15 + 4) = over ? &g_override : 0;
        long cx = (long)g_parent.Pos[0], cy = (long)g_parent.Pos[1]; Box area = { cx - 4, cy - 4, cx + 4, cy + 4 }; Thing* want = 0; int sets = 0, searches = 0, volumes = 0, navs = 0, fovs = 0; g_found = 0;
        float dx = g_override.Pos[0] - g_parent.Pos[0], dy = g_override.Pos[1] - g_parent.Pos[1];
        if ((id + g_frame) % g_fps == 0 && !ignore) {
            if (over && dx * dx + dy * dy < 16) { want = &g_override; sets = 1; ++reached[0]; }
            else {
                searches = 1; want = g_found = Nearest(g_parent.Pos, area, 3);
                if (want && !(At<unsigned char>(want, 0x91) & 1)) { volumes = 1; if (g_volume) navs = 2; if (!g_volume || !g_layer) want = 0; else ++reached[1]; }
                long o[2] = { (long)g_old.Pos[0], (long)g_old.Pos[1] }; sets = 1; if (old && !(want && At<unsigned char>(want, 0x10) == 2)) { fovs = 1; if (g_fov && Contains(&area, 0, o)) { sets = 0; ++reached[2]; } else ++reached[3]; } else ++reached[4];
            }
        } else ++reached[5];
        g_sets = g_volumes = g_navs = g_fovs = 0; unsigned long before = g_searchID; Function(g_self); CHECK(g_sets == sets && (!sets || g_set == want)); CHECK(g_volumes == volumes && g_navs == navs && g_fovs == fovs); After(searches, before); if (searches) CHECK(!memcmp(&g_area, &area, sizeof area));
    }
    for (n = 0; n < 6; ++n) CHECK(reached[n] > 100);
    ClearMaps(); g_count = 0; Put(1, 9, 9, 3); Thing* far_one = Put(3, 11, 9, 3); Put(0xE, 9, 9, 3);      // the nearer ones are not physical things
    memset(g_self, 0, sizeof g_self); At<Thing*>(g_self, 4) = &g_parent; g_parent.Pos[0] = g_parent.Pos[1] = 9; for (n = 0; n < 3; ++n) g_answer[n] = 7; g_fps = 1; g_volume = g_layer = true; g_found = far_one; g_set = 0; Function(g_self); CHECK(g_set == far_one);
//E
