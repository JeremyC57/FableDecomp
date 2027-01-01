//T CTCInventoryWeapons::ConstructWeaponItemEntriesPC: the weapons go into two groups, each weapon gets its entry with the icon, the default place and the five actions, and every object is given back; the lists of numbers grow
//P heap grow8 weapons
//X 0059400c Grow 28
extern "C" void __fastcall PushBack(Vec* self, void*, const Pair8* x);
//X 005947b6 PushBack 12
extern "C" Construct Function;
//OWN 44
int main()
{
    GrowthTest(); for (int turn = 0; turn < 500; ++turn) { FreshHeap(); Vec v = { 0, 0, 0 }; Pair8 key[40]; int n = Random(40), i; for (i = 0; i < n; ++i) { key[i] = NewPair(); PushBack(&v, 0, &key[i]); } CHECK(Length(&v) == n && (!n || !memcmp(v.First, key, 8 * n))); free(v.First); HeapIsEmpty(); }
    WeaponTest(Function, true, 3000);
