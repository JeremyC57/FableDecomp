//T CAIStateGroup_WanderAroundShops::FindPrettyThingInShop: a random one among the living pretty things that the shop owns, 0 if the shop is dead, owns nothing or nothing pretty
//P heap pointer grow4
struct Thing { char Head[0x20]; unsigned int Parts[9]; Vec Map; char Rest[0x41]; unsigned char State; char More[6]; }; struct Entry { int Kind; void* Part; }; struct Link { Link *Next, *Previous; Pointer Value; }; static char g_group[4]; static unsigned long g_seed; static int g_seeds;
extern "C" unsigned long* __fastcall Seed(void* group) { CHECK(group == g_group); ++g_seeds; return &g_seed; }
//A 008fcfd0 Seed 4
extern "C" unsigned long __fastcall Turn13(unsigned long x) { return x >> 13 | x << 19; }
//A 00497890 Turn13 4
extern "C" void* __fastcall Function(void* self, void*, Thing* shop);
//OWN 12
//X 00436ac0 Grow 28
int main()
{
    static Thing shop, things[8]; static Link links[24], head; struct { char Base[12]; Link* List; } owner; Entry map[5]; CHECK(&((Thing*)0)->State == (unsigned char*)0x91 && &((Thing*)0)->Map == (Vec*)0x44);
    for (int turn = 0; turn < 3000; ++turn) {
        int n = Random(25), i, m = 0, kinds = Random(5); Thing* model[24]; memset(&shop, 0, sizeof shop); memset(things, 0, sizeof things); Fresh(); owner.List = &head; head.Next = head.Previous = &head;
        for (i = 0; i < 5; ++i) { map[i].Kind = i < 2 ? 5 + i : 0x21 + i * 8 - 16; map[i].Part = &owner; if (map[i].Kind != 0x21) map[i].Part = 0; } shop.Map.First = (char*)(map + (kinds < 3 ? kinds : 0)); shop.Map.Last = (char*)(map + 3 + Random(3)); shop.Parts[1] = Random(6) ? 2 : ~2u; shop.State = Random(8) ? 0xFE : 1;
        for (i = 0; i < 8; ++i) { things[i].Parts[2] = Random(3) ? 1u << 20 : ~(1u << 20); things[i].State = Random(3) ? 2 : 3; g_controls[i].Item = &things[i]; }
        for (i = 0; i < n; ++i) { int k = Random(9) - 1; Make(&links[i].Value, k); links[i].Next = &head; links[i].Previous = head.Previous; head.Previous->Next = &links[i]; head.Previous = &links[i]; if (k >= 0 && !(things[k].State & 1) && things[k].Parts[2] & 1u << 20) model[m++] = &things[k]; }
        bool none = Random(20) == 0; if (none || shop.State & 1 || !(shop.Parts[1] & 2)) m = 0; unsigned long seed = g_seed = Random(1 << 20) * 977u, next = Turn13(seed * 0x24A1 + 0x24DF); g_seeds = 0; FreshHeap(); void* got = Function(g_group, 0, none ? 0 : &shop);
        CHECK(got == (m ? model[next % m] : 0) && g_seeds == (m != 0) && g_seed == (m ? next : seed)); HeapIsEmpty();
    }
    GrowthTest();
