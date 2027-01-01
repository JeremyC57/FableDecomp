//T CTCInventoryWeapons::ConstructScreenPC makes its weapon lists with ConstructWeaponItemEntriesPC: two groups, each weapon gets its entry with the icon, the default place and the five actions; the lists of numbers grow; the place of an interface in the sorted list
//P heap grow8 weapons
//X 0059400c Grow 28
extern "C" void __fastcall PushBack(Vec* self, void*, const Pair8* x);
//X 005947b6 PushBack 12
extern "C" Construct Entries; extern "C" const Pair8* __fastcall Place(const Vec* self, void*, const int* key);
//X 005c8176 Entries 44
//X 004365b0 Place 12
int main()
{
    GrowthTest(); for (int turn = 0; turn < 500; ++turn) { FreshHeap(); Vec v = { 0, 0, 0 }; Pair8 key[40]; int n = Random(40), i; for (i = 0; i < n; ++i) { key[i] = NewPair(); PushBack(&v, 0, &key[i]); } CHECK(Length(&v) == n && (!n || !memcmp(v.First, key, 8 * n))); free(v.First); HeapIsEmpty(); }
    for (int round = 0; round < 3000; ++round) { Pair8 p[12]; int n = Random(12), i, k = 0, want = 0; for (i = 0; i < n; ++i) { k += 1 + Random(3); p[i].Key = k; p[i].Value = 0; } int key = Random(40) - 2; while (want < n && p[want].Key < key) ++want; Vec v = { (char*)p, (char*)(p + n), (char*)(p + 12) }; CHECK(Place(&v, 0, &key) == p + want); }
    WeaponTest(Entries, true, 3000);
