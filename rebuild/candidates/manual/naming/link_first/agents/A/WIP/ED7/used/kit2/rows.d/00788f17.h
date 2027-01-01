//T std::__uninitialized_copy over pair<CIntelligentPointer<CThing>, long>: every copy is a pointer of its own that the thing counts
//P heap pointer
struct Pair { Pointer P; long Value; };
extern "C" Pair* __fastcall Function(Pair* first, Pair* last, Pair* result, const void* tag);
//OWN 16
int main()
{
    for (int turn = 0; turn < 1500; ++turn) {
        int n = turn < 4 ? turn : Random(9), i, key[9], count[8] = { 0 }; Pair from[9], to[10]; Fresh(); memset(to, 0x5B, sizeof to);
        for (i = 0; i < n; ++i) { key[i] = Random(6) - 1; Make(&from[i].P, key[i]); from[i].Value = Random(100000); if (key[i] >= 0) ++count[key[i]]; }
        CHECK(Function(from, from + n, to, 0) == to + n); CHECK(*(int*)&to[n] == 0x5B5B5B5B && to[n].Value == 0x5B5B5B5B);
        for (i = 0; i < n; ++i) CHECK(Holds(&to[i].P, key[i]) && to[i].Value == from[i].Value && Holds(&from[i].P, key[i]));
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 2 * count[i]);
        for (i = 0; i < n; ++i) Destroy(&from[i].P);
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == count[i]);                  // the copies outlive the source
        for (i = 0; i < n; ++i) Destroy(&to[i].P);
        for (i = 0; i < 8; ++i) CHECK(g_controls[i].Count == 0);
    }
