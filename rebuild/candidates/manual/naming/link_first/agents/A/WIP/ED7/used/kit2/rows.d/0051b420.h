//T std::__uninitialized_copy over CRegion: every copy has lists and a tree of its own, a later change of the source reaches none of them
//P heap owner region
extern "C" Region* __fastcall Function(Region* first, Region* last, Region* result, const void* tag);
//OWN 16
int main()
{
    for (int turn = 0; turn < 1500; ++turn) {
        static Region r[8], to[9]; int n = Random(9), key[8], i; FreshHeap(); g_owners = 0; memset(to, 0x5B, sizeof to);
        for (i = 0; i < n; ++i) Make(&r[i], key[i] = Some());
        CHECK(Function(r, r + n, to, 0) == to + n); CHECK(g_owners == 6 * n && to[n].Maps.First == (char*)0x5B5B5B5B);
        for (i = 0; i < n; ++i) { CHECK(Is(&r[i], key[i])); Change(&r[i]); CHECK(Is(&to[i], key[i])); RegionEnd(&r[i]); }
        for (i = 0; i < n; ++i) { CHECK(Is(&to[i], key[i])); RegionEnd(&to[i]); } HeapIsEmpty(); CHECK(g_owners == 0);
    }
