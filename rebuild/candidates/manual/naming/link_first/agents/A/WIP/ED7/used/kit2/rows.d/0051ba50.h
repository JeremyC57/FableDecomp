//T std::uninitialized_fill_n over CRegion: every copy has lists and a tree of its own, a later change of the value reaches none of them
//P heap owner region
extern "C" Region* __fastcall Function(Region* first, unsigned int n, const Region* value);
//OWN 12
int main()
{
    for (int turn = 0; turn < 1000; ++turn) {
        static Region to[9]; Region value; int n = Random(9), k, i; FreshHeap(); g_owners = 0; memset(to, 0x5B, sizeof to); Make(&value, k = Some());
        CHECK(Function(to, n, &value) == to + n); CHECK(Is(&value, k) && g_owners == 3 * n + 3 && to[n].Maps.First == (char*)0x5B5B5B5B); Change(&value);
        for (i = 0; i < n; ++i) { CHECK(Is(&to[i], k)); Change(&to[i]); RegionEnd(&to[i]); } RegionEnd(&value); HeapIsEmpty(); CHECK(g_owners == 0);
    }
