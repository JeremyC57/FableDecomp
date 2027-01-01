//T CAIStateGroup_BirdStartled::IsRunnable: a bird on the A* navigator is startled when the box of ceil(2.5) = 3 round it holds a creature (type flags 0xF, all four bits) that is no dead creature (type 13) and has another definition than the bird. Runs the row's object with its copy of the search.
//M
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@PositionOf@4")
#pragma comment(linker, "/alternatename:?PeekPos@CThingPhysical@@QBEABVC3DVector@@XZ=@PositionOf@4")
static char g_self[0x40], g_brain[0x40], g_navigation[4]; static Thing g_bird; static unsigned long g_navigator;
extern "C" unsigned long g_aStar; unsigned long g_aStar = 3;
#pragma comment(linker, "/alternatename:?NAVIGATOR_TYPE_A_STAR@@3KB=_g_aStar")
extern "C" unsigned long __fastcall Navigator(const void* navigation) { CHECK(navigation == g_navigation); return g_navigator; }
#pragma comment(linker, "/alternatename:?GetNavigatorType@CTCCreatureNavigation@@QBEKXZ=@Navigator@4")
extern "C" const void* __fastcall Tools(const void* self) { CHECK(self == g_self); return g_tools; }
#pragma comment(linker, "/alternatename:?PeekThingSearchTools@CAIStateGroupBase@@IBEABVCThingSearchTools@@XZ=@Tools@4")
extern "C" bool __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsRunnable@CAIStateGroup_BirdStartled@@UAE_NXZ")
struct Part { int Type; void* Component; }; static Part g_parts[9];
static void Bird(float x, float y)
{
    MakeThing(&g_bird, 0x1F); g_bird.Pos[0] = x; g_bird.Pos[1] = y; g_bird.Pos[2] = 3; At<unsigned short>(&g_bird, 0x8C) = 7; At<void*>(g_self, 4) = g_brain; At<Thing*>(g_brain, 0x18) = &g_bird;
    int below = Random(4), above = Random(5); for (int i = 0; i < below + 1 + above; ++i) { g_parts[i].Type = 7 + 2 * (i - below); g_parts[i].Component = i == below ? g_navigation : (void*)0x66; }
    At<Part*>(&g_bird, 0x44) = g_parts; At<Part*>(&g_bird, 0x48) = g_parts + below + 1 + above; At<unsigned long>(&g_bird, 0x20) = 1u << 7;
}
int main()
{
    g_searchID = 10; int n, yes = 0, no = 0;
    for (n = 0; n < 8000; ++n) {
        RandomThings(Random(9)); Bird(Random(140) * 0.25f - 2, Random(80) * 0.25f - 2); g_navigator = Random(8) ? 3 : Random(6);
        for (int i = 0; i < g_count; ++i) { Thing* t = &g_things[i]; int type = Random(4) ? 2 : 13, definition = Random(4) ? 8 + Random(3) : 7; At<unsigned char>(t, 0x10) = (unsigned char)type; At<unsigned short>(t, 0x8C) = (unsigned short)definition; t->Pass = type != 13 && definition != 7; }
        long cx = (long)g_bird.Pos[0], cy = (long)g_bird.Pos[1]; Box area = { cx - 3, cy - 3, cx + 3, cy + 3 }; bool want = g_navigator == 3 && Nearest(g_bird.Pos, area, 0xF) != 0; unsigned long before = g_searchID;
        CHECK(Function(g_self) == want); After(g_navigator == 3, before); if (g_navigator == 3) { CHECK(!memcmp(&g_area, &area, sizeof area)); ++(want ? yes : no); }
    }
    CHECK(yes > 500 && no > 500); g_navigator = 3; Bird(9, 9);
    ClearMaps(); g_count = 0; Put(7, 9, 9, 3); Put(0xB, 10, 9, 3); Put(0xE, 9, 10, 3); CHECK(!Function(g_self));      // none of them is a creature
    ClearMaps(); g_count = 0; Put(0xF, 9, 9, 3); CHECK(Function(g_self));
//E
