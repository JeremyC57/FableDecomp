//T CThingCreatureBase::GetAppropriateCombatAnimationFromList: the combat component chooses; without one a random place among the animations that fit the hand, or among all
//P heap grow4
struct Entry { int Kind; void* Part; }; struct Part { void* Table; int Count, Hand; }; static Part g_parts[12]; static char g_creature[0x140], g_combat[4], g_world[4]; static unsigned long g_seed; static Entry g_map[3]; static int g_answers;
extern "C" const Entry* __fastcall Lower(const Vec* map, void*, const int* kind) { CHECK(map == &At<Vec>(g_creature, 0x44) && *kind == 0x30); const Entry* e = (Entry*)map->First; while (e != (Entry*)map->Last && e->Kind < *kind) ++e; return e; }
//A 004365b0 Lower 12
extern "C" int __fastcall Combat(void* combat, void*, const Vec*) { CHECK(combat == g_combat); ++g_answers; return 4711; }
//A 007345d0 Combat 12
class CAnimComponentCombatHandedness; class CAnimationEntry { public: template<class T> void GetComponent(const T** out) const; };      // 0x00669CB0
template<> void CAnimationEntry::GetComponent<CAnimComponentCombatHandedness>(const CAnimComponentCombatHandedness** out) const { *(const Part**)out = &g_parts[*(const int*)this]; }
//D ??$GetComponent@VCAnimComponentCombatHandedness@@@CAnimationEntry@@QBEXPAPBVCAnimComponentCombatHandedness@@@Z
extern "C" void* __fastcall World(void* thing) { CHECK(thing == g_creature); return g_world; }
//A 004c7ab0 World 4
extern "C" unsigned long* __fastcall Seed(void* world) { CHECK(world == g_world); return &g_seed; }
//A 0049d810 Seed 4
extern "C" unsigned long __fastcall Turn13(unsigned long x) { return x >> 13 | x << 19; }
//A 00497890 Turn13 4
extern "C" int __fastcall Function(const void* self, void*, const Vec* animations);
//OWN 12
//X 00440990 Grow 28
int main()
{
    for (int turn = 0; turn < 4000; ++turn) {
        int number[12], *list[12], i, n = Random(13), fit = 0, hand = Random(4); memset(g_creature, 0, sizeof g_creature); g_answers = 0; bool combat = Random(8) == 0;
        for (i = 0; i < n; ++i) { number[i] = i; list[i] = &number[i]; g_parts[i].Hand = Random(4); fit += g_parts[i].Hand == hand || hand == 2; } Vec v = { (char*)list, (char*)(list + n), (char*)(list + n) }; At<int>(g_creature, 0x138) = hand;
        g_map[0].Kind = 3; g_map[1].Kind = 0x30; g_map[1].Part = g_combat; g_map[2].Kind = 0x54; At<char*>(g_creature, 0x44) = (char*)g_map; At<char*>(g_creature, 0x48) = (char*)(g_map + 3); if (combat) At<unsigned int>(g_creature, 0x24) = 0x10000;
        unsigned long seed = g_seed = Random(1 << 20) * 977u, count = fit ? fit : n, next = seed * 0x24A1 + 0x24DF; next = Turn13(next); FreshHeap(); int got = Function(g_creature, 0, &v);
        if (combat) CHECK(got == 4711 && g_answers == 1 && g_seed == seed); else if (!n) CHECK(got == -1 && g_seed == seed); else CHECK(got == (int)(next % count) && g_seed == next); HeapIsEmpty();
    }
    GrowthTest();
