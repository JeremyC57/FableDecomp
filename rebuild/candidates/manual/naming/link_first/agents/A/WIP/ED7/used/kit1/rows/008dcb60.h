//T NCreatureMode::CModeJackOfBladesFlash::ExtinguishFlames: the burning effect (component 0x89) goes from the target, when it lives and is the thing that the creature perceives, and from every living AI creature (type flags 0x1F, all five bits) but the creature itself. Runs the row's object with its copy of the search.
//L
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
//E
