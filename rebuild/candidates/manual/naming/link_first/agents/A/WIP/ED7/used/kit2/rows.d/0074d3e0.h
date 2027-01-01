//T vector<CIntelligentPointer<CThingCreatureBase> >::erase(first, last): the tail moves down by assignment, the count of every creature stays the number of pointers to it
//P heap pointer
extern "C" Pointer* __fastcall Function(Vec* self, void*, Pointer* first, Pointer* last);
//OWN 16
int main()
{
    for (int turn = 0; turn < 3000; ++turn) {
        int n = Random(9), from = Random(n + 1), to = from + Random(n - from + 1), key[9], count[8] = { 0 }, i; Pointer element[10]; Fresh(); memset(element, 0x5B, sizeof element);
        for (i = 0; i < n; ++i) { key[i] = Random(6) - 1; Make(&element[i], key[i]); }
        Vec v = { (char*)element, (char*)(element + n), (char*)(element + 10) };
        CHECK(Function(&v, 0, element + from, element + to) == element + from);
        for (i = to; i < n; ++i) key[i - (to - from)] = key[i];
        int left = n - (to - from); CHECK(v.First == (char*)element && v.Last == (char*)(element + left) && v.End == (char*)(element + 10));
        for (i = 0; i < left; ++i) { CHECK(Holds(&element[i], key[i])); if (key[i] >= 0) ++count[key[i]]; }
        for (i = left; i < n; ++i) CHECK(element[i].Block == DEAD);                     // each vacated pointer is destroyed once
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == count[i]);
        for (i = 0; i < left; ++i) Destroy(&element[i]);
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 0);
    }
