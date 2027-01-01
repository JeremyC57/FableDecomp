//T std::fill over CRegion: every region keeps lists of its own, a later change of the value reaches none of them
//P heap owner region
extern "C" void __fastcall Function(Region* first, Region* last, const Region* value);
//OWN 12
int main()
{
    for (int turn = 0; turn < 1500; ++turn) {
        static Region r[8]; Region value; int n = Random(8), from = Random(n + 1), to = from + Random(n - from + 1), key[8], k, i; FreshHeap(); g_owners = 0;
        for (i = 0; i < n; ++i) Make(&r[i], key[i] = Some()); Make(&value, k = Some());
        Function(r + from, r + to, &value); CHECK(Is(&value, k) && g_owners == 3 * n + 3); Change(&value);
        for (i = 0; i < n; ++i) CHECK(Is(&r[i], i >= from && i < to ? k : key[i]));
        RegionEnd(&value); for (i = 0; i < n; ++i) RegionEnd(&r[i]); HeapIsEmpty(); CHECK(g_owners == 0);
    }
