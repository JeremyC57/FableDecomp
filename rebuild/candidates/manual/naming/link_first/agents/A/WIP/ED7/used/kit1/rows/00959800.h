//T CAIStateGroup_HoverWanderAroundThing::IsRunnable: true when the thing to hover round is alive; else a random dead creature (type flags 0x87) in the box of 10 round the creature becomes that thing, else a random object (type flags 0x807), else false. Runs the row's object with its two copies of the search.
//MH
#pragma comment(linker, "/alternatename:?GetPos@CThing@@QBEABVC3DVector@@XZ=@PositionOf@4")
static char g_self[0x40], g_brain[0x40], g_world[0x40]; static Thing g_creature, g_old; static unsigned long g_seed; static int g_pointers;
extern "C" void* __fastcall World(const void* self) { CHECK(self == g_self); return g_world; }
#pragma comment(linker, "/alternatename:?GetWorld@CAIStateGroupBase@@IBEAAVCWorld@@XZ=@World@4")
extern "C" unsigned long* __fastcall Seed(const void* world) { CHECK(world == g_world); return &g_seed; }
#pragma comment(linker, "/alternatename:?GetWorldSeed@CWorld@@QBEPAKXZ=@Seed@4")
extern "C" unsigned long __fastcall Ror13(unsigned long v) { return v >> 13 | v << 19; }
#pragma comment(linker, "/alternatename:?GFROR13@@YIJK@Z=@Ror13@4")
extern "C" Thing* __fastcall Item(const void* pointer) { return At<Thing*>(pointer, 4); }
extern "C" void* __fastcall MakePointer(void* pointer) { ++g_pointers; At<Thing*>(pointer, 4) = 0; return pointer; }
extern "C" void __fastcall FreePointer(void* pointer) { --g_pointers; At<Thing*>(pointer, 4) = (Thing*)0x66; }
extern "C" void __fastcall SetItem(void* pointer, void*, Thing* t) { CHECK(g_pointers == 1); At<Thing*>(pointer, 4) = t; }
#pragma comment(linker, "/alternatename:?GetPItem@CBaseIntelligentPointer@@QBEPAVCBaseObject@@XZ=@Item@4")
#pragma comment(linker, "/alternatename:??0CBaseIntelligentPointer@@QAE@XZ=@MakePointer@4")
#pragma comment(linker, "/alternatename:??1CBaseIntelligentPointer@@UAE@XZ=@FreePointer@4")
#pragma comment(linker, "/alternatename:?SetPItem@CBaseIntelligentPointer@@QAEXPAVCBaseObject@@@Z=@SetItem@12")
extern "C" bool __fastcall Function(void* self);
#pragma comment(linker, "/alternatename:@Function@4=?IsRunnable@CAIStateGroup_HoverWanderAroundThing@@UAE_NXZ")
static bool Run(int old, float x, float y)
{
    MakeThing(&g_creature, 0x1F); g_creature.Pos[0] = x; g_creature.Pos[1] = y; At<void*>(g_self, 4) = g_brain; At<Thing*>(g_brain, 0x18) = &g_creature; At<void*>(g_world, 0x20) = g_tools; MakeThing(&g_old, 7); if (old == 2) At<unsigned char>(&g_old, 0x91) |= 1; At<Thing*>(g_self, 0x1C + 4) = old ? &g_old : 0;
    long cx = (long)x, cy = (long)y; Box area = { cx - 10, cy - 10, cx + 10, cy + 10 }; Thing* dead[24]; Thing* objects[24]; int d = Wanted(area, 0x87, dead), o = Wanted(area, 0x807, objects); unsigned long seed = g_seed, next = Ror13(seed * 0x24A1 + 0x24DF), before = g_searchID;
    bool want = old == 1 || d || o; Thing* thing = old == 1 || !(d || o) ? (old ? &g_old : 0) : d ? dead[next % d] : objects[next % o];
    FreshHeap(); bool r = Function(g_self); HeapIsEmpty(); CHECK(r == want && At<Thing*>(g_self, 0x1C + 4) == thing && g_pointers == 0); CHECK(g_seed == (old != 1 && (d || o) ? next : seed)); After(old == 1 ? 0 : 2, before); if (old != 1) CHECK(!memcmp(&g_area, &area, sizeof area)); return r;
}
int main()
{
    g_searchID = 10; int n;
    for (n = 0; n < 6000; ++n) { RandomThings(Random(20)); for (int i = 0; i < g_count; ++i) g_things[i].Pass = true; g_seed = g_random; Run(Random(6) ? 2 * Random(2) : 1, Random(140) * 0.25f - 2, Random(80) * 0.25f - 2); }
    ClearMaps(); g_count = 0; Put(7, 9, 9, 3); Put(0x0F, 10, 9, 3); Put(0x806, 9, 9, 3); Put(0x47, 9, 9, 3); CHECK(!Run(0, 9, 9));      // game objects that are neither an object nor a dead creature
    ClearMaps(); g_count = 0; Put(7, 9, 9, 3); Put(0x807, 12, 9, 3); CHECK(Run(0, 9, 9));
//E
