//T CTCInventoryMap::Copy: three name lists and one list of numbers become copies with strings of their own, the old names destroyed
//P heap string grow_text
static const void* g_from; static int g_calls; extern "C" void __fastcall BaseCopy(void*, void*, const void* from) { CHECK(from == g_from); ++g_calls; }
//A 006868d0 BaseCopy 12
static void Names(Vec* v, int* key, int n) { int room = n + Random(4); v->First = room ? (char*)malloc(4 * room) : 0; v->Last = v->First + 4 * n; v->End = v->First + 4 * room; for (int i = 0; i < n; ++i) { key[i] = Random(6); StrMake((Str*)v->First + i, 0, g_text[key[i]], 0); } }
extern "C" void __fastcall Function(void* self, void*, const void* other);
//OWN 12
//X 00412330 Grow 28
int main()
{
    for (int turn = 0; turn < 800; ++turn) {
        static char a[0x180], b[0x180]; int key[3][12], old[12], n[3], k, i, all = 0; static int numbers[12], before[12]; FreshHeap(); g_strings = 0; g_calls = 0; g_from = b; memset(a, 0, sizeof a); memset(b, 0, sizeof b);
        for (k = 0; k < 3; ++k) { Names(&At<Vec>(a, 0x150 + 12 * k), old, Random(12)); all += n[k] = Random(12); Names(&At<Vec>(b, 0x150 + 12 * k), key[k], n[k]); }
        Vec *d = &At<Vec>(a, 0x174), *s = &At<Vec>(b, 0x174); int m = Random(12), q = Random(12); for (i = 0; i < 12; ++i) numbers[i] = Random(1000), before[i] = -1; s->First = (char*)numbers; s->Last = s->End = (char*)(numbers + m); d->First = q ? (char*)malloc(4 * q) : 0; d->Last = d->End = d->First + 4 * q;
        Function(a, 0, b); CHECK(g_calls == 1 && g_strings == 2 * all && Length(d) == m && (!m || !memcmp(d->First, numbers, 4 * m)));
        for (k = 0; k < 3; ++k) for (int o = 0; o < 2; ++o) { Vec* v = &At<Vec>(o ? b : a, 0x150 + 12 * k); CHECK(Length(v) == n[k] && v->Last <= v->End && SizeOf(v->First) == (unsigned)(v->End - v->First)); if (Length(v) == n[k]) for (i = 0; i < n[k]; ++i) CHECK(At<Str>(v->First, 4 * i).Text == g_text[key[k][i]]); Drop(v); }
        CHECK(g_strings == 0); free(d->First); HeapIsEmpty();
    }
    GrowthTest();
