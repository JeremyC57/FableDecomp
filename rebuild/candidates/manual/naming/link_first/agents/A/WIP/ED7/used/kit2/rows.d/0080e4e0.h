//T vector<pair<CIntelligentPointer<CThing>, long> >::erase(first, last): the tail moves down through the pair's own assignment, the count of every thing stays the number of pointers to it
//P heap pointer
struct Pair { Pointer P; long Value; };
extern "C" Pair* __fastcall PairSet(Pair* to, void*, const Pair* from) { PointerSet(&to->P, 0, PointerGet(&from->P)); to->Value = from->Value; return to; }
//A 00788df0 PairSet 12
extern "C" Pair* __fastcall Function(Vec* self, void*, Pair* first, Pair* last);
//OWN 16
int main()
{
    for (int turn = 0; turn < 3000; ++turn) {
        int n = Random(9), from = Random(n + 1), to = from + Random(n - from + 1), key[9], value[9], count[8] = { 0 }, i; Pair element[10]; Fresh(); memset(element, 0x5B, sizeof element);
        for (i = 0; i < n; ++i) { key[i] = Random(6) - 1; Make(&element[i].P, key[i]); element[i].Value = value[i] = Random(100000); }
        Vec v = { (char*)element, (char*)(element + n), (char*)(element + 10) };
        CHECK(Function(&v, 0, element + from, element + to) == element + from);
        for (i = to; i < n; ++i) { key[i - (to - from)] = key[i]; value[i - (to - from)] = value[i]; }
        int left = n - (to - from); CHECK(v.First == (char*)element && v.Last == (char*)(element + left) && v.End == (char*)(element + 10));
        for (i = 0; i < left; ++i) { CHECK(Holds(&element[i].P, key[i]) && element[i].Value == value[i]); if (key[i] >= 0) ++count[key[i]]; }
        for (i = left; i < n; ++i) CHECK(element[i].P.Block == DEAD);                   // each vacated pointer is destroyed once
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == count[i]);
        for (i = 0; i < left; ++i) Destroy(&element[i].P);
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 0);
    }
