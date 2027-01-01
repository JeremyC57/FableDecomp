//T COpinionReactionManager::GetThingOpinionOfPlayer: what a creature thinks of the player, out of its own opinion, its village's and that of an opinion source the player wears; the set of five zeroes each step starts from
//P heap
struct Part { int Kind; void* What; }; struct Thing { char Head[0x24]; unsigned int Parts, More; char Gap[0x18]; Vec Map; }; struct Village; struct Mate { int Base; Village* In; }; struct Village { int Base; Thing* Of; char Gap[0x74]; unsigned char Angry, Rest[3]; };
struct Rule { int A, B; float Weight; int Gap[6]; }; struct Def { void** Table; int Uses; char Gap[0x34]; Rule* Rules; }; struct Opinion { int Base; Thing* Of; char Gap[0x18]; Def* Weights; char Gap2[0x24]; float* Level; }; struct Source { int Base; Thing* Of; char Gap[0x13]; unsigned char Plain, Adds, Rest[0x5B]; Vec* Set; };
static int g_manager[2], g_world[2], g_player[2]; static Thing g_creature, g_village_thing, g_hero; static Part g_parts[3][4]; static Mate g_mate; static Village g_village; static Def g_def; static Rule g_rules[5]; static Opinion g_opinion[2]; static Source g_source; static Vec g_worn; static float g_stats[5], g_level[2][5], g_set[5]; static bool g_controls;
extern "C" float __fastcall Hero(void* self, void*, int i) { CHECK(self == g_manager && i >= 0 && i < 5); return g_stats[i]; }
extern "C" Village* __fastcall VillageOf(void* self) { CHECK(self == &g_mate); return g_mate.In; }
extern "C" void* __fastcall MyPlayer(void* world) { CHECK(world == g_world); return g_player; }
extern "C" Thing* __fastcall Controlled(void* player) { CHECK(player == g_player); return g_controls ? &g_hero : 0; }
extern "C" float __fastcall Forced(const Opinion* self, void*, int i, float x) { return x * 0.5f + i * 0.125f - (self - g_opinion) * 0.25f; }
extern "C" float __fastcall FromStats(const Opinion* self, void*, int i, float x) { return x * 2.0f - i * 0.0625f + (self - g_opinion) * 0.25f; }
//A 007009d0 Hero 12
//A 007ee540 VillageOf 4
//A 0049d9d0 MyPlayer 4
//A 00487dd0 Controlled 4
//A 00681790 Forced 16
//A 006817c0 FromStats 16
namespace std { struct __true_type; template<class I, class O> O __fastcall __uninitialized_copy(I first, I last, O to, const __true_type&); template<> float* __fastcall __uninitialized_copy(const float* first, const float* last, float* to, const __true_type&) { if (last != first) memmove(to, first, (char*)last - (char*)first); return to + (last - first); } }
//D ??$__uninitialized_copy@PBMPAM@std@@YIPAMPBM0PAMABU__true_type@0@@Z
extern "C" Vec* __fastcall NewSet(Vec* self); extern "C" Vec* __fastcall NewVector(Vec* self, void*, unsigned int n, const float* x, const void* allocator); extern "C" Vec* __fastcall NewBase(Vec* self, void*, unsigned int n, const void* allocator); extern "C" float* __fastcall Fill(float* to, unsigned int n, const float* x);
//X 004538eb NewSet 4
//X 004516e7 NewVector 20
//X 00450e3a NewBase 16
//X 0043e060 Fill 12
extern "C" void __fastcall GetOpinions(void* self, void*, const Opinion* opinion, Vec* out, const Source* source);
//X 00700ae0 GetOpinions 20
extern "C" float __fastcall Function(void* self, void*, const Thing* thing, int opinion);
//OWN 16
static float Limit(float x) { return x < -1 ? -1.0f : x > 1 ? 1.0f : x; } static float Size(float x) { return x < 0 ? -x : x; } static float Draw() { return (float)(Random(385) - 192) / 64.0f; }
static void Base(const Opinion* o, float* out) { for (int i = 0; i < 5; ++i) { float l = o->Level[i]; out[i] = Limit(FromStats(o, 0, i, g_stats[i]) + (l < -2 ? -2 : l > 2 ? 2 : l)); } }
static void Want(const Opinion* o, float* out, const Source* s)
{
    int i; float more[5]; if (s) { for (i = 0; i < 5; ++i) out[i] = ((float*)s->Set->First)[i]; if (!o) return; if (!s->Plain) for (i = 0; i < 5; ++i) out[i] = Limit(Forced(o, 0, i, out[i])); if (s->Adds && s->Of->More & 0x20000) { Want(o, more, 0); for (i = 0; i < 5; ++i) out[i] = Limit(out[i] + more[i]); } return; }
    if (!o) { for (i = 0; i < 5; ++i) out[i] = Limit(g_stats[i]); return; } Base(o, out); unsigned int parts = o->Of->Parts; const Village* v = parts & 8 ? g_mate.In : 0; if (!v && parts & 4) v = &g_village; if (v && v->Angry) out[0] = Limit(out[0] - 1.5f);
    if (parts & 8 && v && v->Of->More & 0x8000) { Base(&g_opinion[1], more); for (i = 0; i < 5; ++i) { float x = more[i] * (o->Weights ? g_rules[i].Weight : 1.0f); if (Size(x) >= Size(out[i])) out[i] = x; } }
}
static void SetParts(Thing* t, Part* p, int a, void* x, int b, void* y, int c, void* z) { p[0].Kind = a; p[0].What = x; p[1].Kind = b; p[1].What = y; p[2].Kind = c; p[2].What = z; t->Map.First = (char*)p; t->Map.Last = t->Map.End = (char*)(p + 3); }
int main()
{
    CHECK(&((Village*)0)->Angry == (unsigned char*)0x7C && &((Def*)0)->Rules == (Rule**)0x3C && sizeof(Rule) == 0x24 && &((Opinion*)0)->Level == (float**)0x48 && &((Opinion*)0)->Weights == (Def**)0x20 && &((Source*)0)->Plain == (unsigned char*)0x1B && &((Source*)0)->Set == (Vec**)0x78 && &((Thing*)0)->Map == (Vec*)0x44); int i;
    for (unsigned int n = 0; n < 30; ++n) { FreshHeap(); float x = Draw(); Vec a, b; CHECK(NewSet(&a) == &a && a.Last == a.First + 20 && a.End == a.Last && SizeOf(a.First) == 20); for (i = 0; i < 5; ++i) CHECK(((float*)a.First)[i] == 0); free(a.First); CHECK(NewVector(&a, 0, n, &x, 0) == &a && a.Last == a.First + 4 * n && a.End == a.Last && SizeOf(a.First) == 4 * n); for (i = 0; i < (int)n; ++i) CHECK(((float*)a.First)[i] == x);
        CHECK(NewBase(&b, 0, n, 0) == &b && b.Last == b.First && b.End == b.First + 4 * n && SizeOf(b.First) == 4 * n); if (n) { ((float*)b.First)[n - 1] = 9; x += 1; CHECK(Fill((float*)b.First, n - 1, &x) == (float*)b.First + n - 1 && ((float*)b.First)[n - 1] == 9); for (i = 0; i < (int)n - 1; ++i) CHECK(((float*)b.First)[i] == x); } free(a.First); free(b.First); HeapIsEmpty(); }
    g_manager[1] = (int)g_world; SetParts(&g_creature, g_parts[0], 0x22, &g_village, 0x23, &g_mate, 0x4F, &g_opinion[0]); SetParts(&g_village_thing, g_parts[1], 3, 0, 0x4F, &g_opinion[1], 0x51, 0); SetParts(&g_hero, g_parts[2], 4, 0, 0x50, &g_source, 0x77, 0); g_village.Of = &g_village_thing; g_def.Rules = g_rules; g_source.Set = &g_worn; g_worn.First = (char*)g_set; g_worn.Last = g_worn.End = (char*)(g_set + 5); g_source.Of = &g_hero;
    for (int turn = 0; turn < 20000; ++turn) {
        for (i = 0; i < 5; ++i) { g_stats[i] = Draw(); g_level[0][i] = Draw(); g_level[1][i] = Draw(); g_set[i] = Draw(); g_rules[i].Weight = (float)Random(9) / 4; } for (i = 0; i < 2; ++i) { g_opinion[i].Of = i ? &g_village_thing : &g_creature; g_opinion[i].Level = g_level[i]; } g_opinion[0].Weights = Random(2) ? &g_def : 0; g_def.Uses = 3; g_mate.In = Random(3) ? &g_village : 0; g_village.Angry = (unsigned char)Random(2);
        bool thinks = Random(6) != 0, wears = Random(3) == 0; g_controls = Random(5) != 0; g_creature.Parts = ~0xCu | Random(4) << 2; g_creature.More = ~0x8000u | thinks << 15; g_village_thing.More = ~0x8000u | (Random(2) << 15); g_hero.More = ~0x30000u | wears << 16 | Random(2) << 17; g_source.Plain = (unsigned char)Random(2); g_source.Adds = (unsigned char)Random(2);
        const Opinion* o = thinks ? &g_opinion[0] : 0; const Source* s = g_controls && wears ? &g_source : 0; float want[5]; Want(o, want, s); int k = Random(5); FreshHeap(); CHECK(Function(g_manager, 0, &g_creature, k) == want[k] && g_def.Uses == 3); Vec out; NewSet(&out); GetOpinions(g_manager, 0, o, &out, s); CHECK(out.Last == out.First + 20); for (i = 0; i < 5; ++i) CHECK(((float*)out.First)[i] == want[i]); free(out.First); HeapIsEmpty(); if (g_fails > 10) break;
    }
