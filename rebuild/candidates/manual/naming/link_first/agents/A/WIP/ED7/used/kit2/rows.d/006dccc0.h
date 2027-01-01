//T vector<CAttackHistoryCombo>::_M_fill_insert: a combo that moves or is written keeps a list of its own; without room the growth function gets the call
//P heap owner
struct Combo { Vec List; float Multiplier; };
//A 004f9408 OwnerCopy 12
//A 004f9508 OwnerSet 12
static int g_grown; static Vec* g_self; static Combo* g_place; static const Combo* g_value; static unsigned int g_number;
extern "C" void __fastcall Grow(Vec* self, void*, Combo* place, const Combo* x, const void*, unsigned int n, bool end) { ++g_grown; CHECK(self == g_self && place == g_place && x == g_value && n == g_number && !end); }
//A 006dca50 Grow 28
extern "C" void __fastcall Function(Vec* self, void*, Combo* place, unsigned int n, const Combo* x);
//OWN 20
int main()
{
    for (int turn = 0; turn < 4000; ++turn) {
        static Combo c[12]; int size = Random(8), room = size + Random(5), at = Random(size + 1), n = Random(5), key[20], i; FreshHeap(); g_owners = 0; memset(c, 0x5B, sizeof c);
        for (i = 0; i < size; ++i) { Fill(&c[i].List, key[i] = Some()); c[i].Multiplier = (float)key[i]; }
        Combo other; int k = Some(); Fill(&other.List, k); other.Multiplier = (float)k; const Combo* x = &other; if (size && Random(3) == 0) { int s = Random(size); x = &c[s]; k = key[s]; }      // the value may be an element
        Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; g_self = &v; g_place = c + at; g_value = x; g_number = n; g_grown = 0;
        Function(&v, 0, c + at, n, x); CHECK(g_grown == (n && size + n > room)); CHECK(v.First == (char*)c && v.End == (char*)(c + room));
        if (!g_grown) { for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n; }
        CHECK(v.Last == (char*)(c + size) && *(int*)&c[size] == 0x5B5B5B5B);
        for (i = 0; i < size; ++i) CHECK(ValueOf(&c[i].List) == key[i] && c[i].Multiplier == (float)key[i]);
        for (i = 0; i < size; ++i) { Empty(&c[i].List); for (int q = i + 1; q < size; ++q) CHECK(ValueOf(&c[q].List) == key[q]); } Empty(&other.List); HeapIsEmpty();
    }
