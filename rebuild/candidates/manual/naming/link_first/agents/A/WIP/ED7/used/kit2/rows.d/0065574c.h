//T std::uninitialized_fill_n over CIntelligentPointer<CThing>: every copy is a pointer of its own that the thing counts
//P heap pointer
extern "C" Pointer* __fastcall Function(Pointer* first, unsigned int n, const Pointer* value);
//OWN 12
int main()
{
    for (int turn = 0; turn < 400; ++turn) {
        int n = turn < 8 ? turn : Random(12), k = Random(5) - 1; Pointer value, copy[16]; memset(copy, 0x5B, sizeof copy); Fresh(); Make(&value, k);
        CHECK(Function(copy, n, &value) == copy + n); CHECK(k < 0 || g_controls[k].Count == n + 1); CHECK(*(int*)&copy[n] == 0x5B5B5B5B);
        for (int i = 0; i < n; ++i) { CHECK(Holds(&copy[i], k)); CHECK(copy[i].Table != g_plain_table); }
        Destroy(&value); CHECK(k < 0 || g_controls[k].Count == n);                       // the copies outlive the value
        for (int j = 0; j < n; ++j) { if (copy[j].Table != (void**)0x5B5B5B5B) Destroy(&copy[j]); CHECK(k < 0 || g_controls[k].Count == n - 1 - j); }
    }
