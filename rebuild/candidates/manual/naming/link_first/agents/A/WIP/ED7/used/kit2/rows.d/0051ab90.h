//T std::__copy over CRegion: every region that is written keeps lists of its own, a later change of the source reaches none of them
//P heap owner region
extern "C" Region* __fastcall Function(Region* first, Region* last, Region* result, const void* tag, int*);
//OWN 20
int main()
{
    for (int turn = 0; turn < 1500; ++turn) {
        static Region r[10]; int n = 1 + Random(9), from = Random(n + 1), to = from + Random(n - from + 1), at = Random(from + 1), key[10], i; FreshHeap(); g_owners = 0;
        for (i = 0; i < n; ++i) Make(&r[i], key[i] = Some());
        CHECK(Function(r + from, r + to, r + at, 0, 0) == r + at + (to - from)); CHECK(g_owners == 3 * n);
        for (i = from; i < to; ++i) key[at + i - from] = key[i];
        for (i = 0; i < n; ++i) CHECK(Is(&r[i], key[i]));
        for (i = 0; i < n; ++i) { for (int q = i; q < n; ++q) CHECK(Is(&r[q], key[q])); Change(&r[i]); RegionEnd(&r[i]); }      // one goes after the other, the rest stays as it is
        HeapIsEmpty(); CHECK(g_owners == 0);
    }
