//T std::__uninitialized_fill_n over pair<CIntelligentPointer<CThing>, long>: every copy is a pointer of its own that the thing counts
//P heap pointer
struct Pair { Pointer P; long Value; };
extern "C" Pair* __fastcall Function(Pair* first, unsigned int n, const Pair* value, const void* tag);
//OWN 16
int main()
{
    for (int turn = 0; turn < 400; ++turn) {
        int n = turn < 8 ? turn : Random(12), k = Random(5) - 1, i; Pair value, copy[16]; memset(copy, 0x5B, sizeof copy); Fresh(); Make(&value.P, k); value.Value = Random(100000);
        CHECK(Function(copy, n, &value, 0) == copy + n); CHECK(k < 0 || g_controls[k].Count == n + 1); CHECK(*(int*)&copy[n] == 0x5B5B5B5B);
        for (i = 0; i < n; ++i) CHECK(Holds(&copy[i].P, k) && copy[i].Value == value.Value);
        Destroy(&value.P); CHECK(k < 0 || g_controls[k].Count == n);
        for (i = 0; i < n; ++i) { Destroy(&copy[i].P); CHECK(k < 0 || g_controls[k].Count == n - 1 - i); }
    }
