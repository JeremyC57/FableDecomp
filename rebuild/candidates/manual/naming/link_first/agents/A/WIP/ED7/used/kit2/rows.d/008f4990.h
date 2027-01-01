//T GetActionAnimSetList: every combination set of the action, or the main set when it plays the action, goes to the end of the caller's list, which grows
//P heap grow4
struct AnimSet { int Mode; Vec Anims; char Rest[0x40]; unsigned char Type; char More[3]; }; struct Entry { int Kind; void* Part; }; static char g_creature[0x50], g_complex[4]; static AnimSet g_main, g_sets[12]; static int g_all; static short g_numbers[12][2], g_main_number; static bool g_combination; static int g_action;
extern "C" bool __fastcall IsCombination(void* thing, void*, int action) { CHECK(thing == g_creature && action == g_action); return g_combination; }
//A 00662820 IsCombination 12
extern "C" const Entry* __fastcall Lower(const Vec* map, void*, const int* kind) { CHECK(*kind == 0x5A); const Entry* e = (Entry*)map->First; while (e != (Entry*)map->Last && e->Kind < *kind) ++e; return e; }
//A 0040f020 Lower 12
extern "C" void* __fastcall Animator(void* complex) { CHECK(complex == g_complex); return &g_main; }
//A 0070b460 Animator 4
extern "C" void __fastcall AllOfType(void* animator, void*, int type, Vec* out) { CHECK(animator == &g_main && type == 1 && !out->First); if (g_all) { out->First = (char*)malloc(4 * g_all); for (int i = 0; i < g_all; ++i) At<void*>(out->First, 4 * i) = &g_sets[i]; } out->Last = out->End = out->First + 4 * g_all; }
//A 0070d0a0 AllOfType 16
extern "C" void __cdecl Function(Vec* list, void* creature, int action);        // the row's function is local to its unit; this one only calls it
//R _Function ?GetActionAnimSetList_Use@@YAXAAV?$vector@PAVCAnimSet@@V?$allocator@PAVCAnimSet@@@std@@@std@@AAVCThingCreatureBase@@J@Z
//X 0066c3f0 Grow 28
int main()
{
    CHECK(sizeof(AnimSet) == 0x54); static Entry map[3]; map[0].Kind = 1; map[1].Kind = 0x5A; map[1].Part = g_complex; map[2].Kind = 0x60; At<char*>(g_creature, 0x44) = (char*)map; At<char*>(g_creature, 0x48) = (char*)(map + 3); At<unsigned int>(g_creature, 0x28) = 1u << 26; g_main.Anims.First = (char*)&g_main_number;
    for (int turn = 0; turn < 600; ++turn) {
        Vec v = { 0, 0, 0 }; void* model[80]; int m = 0; FreshHeap();
        for (int k = 0; k < 6; ++k) { g_action = Random(3); g_all = Random(13); g_combination = Random(3) != 0; g_main_number = (short)Random(3); g_main.Type = (unsigned char)Random(3); for (int i = 0; i < g_all; ++i) { g_numbers[i][0] = (short)Random(3); g_sets[i].Anims.First = (char*)g_numbers[i]; if (g_combination && g_numbers[i][0] == g_action) model[m++] = &g_sets[i]; } if (!g_combination && g_main_number == g_action && g_main.Type == 1) model[m++] = &g_main;
            Function(&v, g_creature, g_action); CHECK(Length(&v) == m && SizeOf(v.First) == (unsigned)(v.End - v.First) && g_mallocs - g_frees == (v.First != 0)); if (Length(&v) != m) break; }
        CHECK(Length(&v) != m || !memcmp(model, v.First, 4 * m)); free(v.First); HeapIsEmpty();
    }
    GrowthTest();
