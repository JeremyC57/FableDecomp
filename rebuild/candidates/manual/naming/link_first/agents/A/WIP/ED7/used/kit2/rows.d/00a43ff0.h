//T vector<CLipSyncDataBankEntry>::resize: new entries are empty, entries that go give their data back; resize with a value makes every new entry a counted holder of its data
//P heap
struct Data { void** Table; int Count; int Killed; }; struct Entry { Data* Object; int Key; }; static Data g_data[6];
extern "C" void __fastcall Kill(Data* d) { CHECK(d->Count == 0 && !d->Killed); d->Killed = 1; } extern "C" void __fastcall WrongCall(Data*) { CHECK(!"the class table's first entry ran"); }
static void Take(Entry* e, int k) { e->Object = k < 0 ? 0 : &g_data[k]; if (e->Object) ++e->Object->Count; }
static bool Counts(const Vec* v, const Entry* value) { int n[6] = { 0 }, i; for (const Entry* e = (Entry*)v->First; e != (Entry*)v->Last; ++e) if (e->Object) ++n[e->Object - g_data]; if (value && value->Object) ++n[value->Object - g_data]; for (i = 0; i < 6; ++i) if (g_data[i].Count != n[i] || g_data[i].Killed && n[i]) return false; return true; }
extern "C" void __fastcall Function(Vec* self, void*, unsigned int n); extern "C" void __fastcall Resize(Vec* self, void*, unsigned int n, const Entry* value);
//OWN 12
//X 00a43f20 Resize 16
extern "C" void __fastcall FillInsert(Vec* self, void*, Entry* place, unsigned int n, const Entry* value);
//X 00a43cd0 FillInsert 20
int main()
{
    void* table[2] = { (void*)WrongCall, (void*)Kill }; int killed = 0;
    int turn; for (turn = 0; turn < 3000; ++turn) {
        int i, k, size = Random(9), room = size + Random(4); FreshHeap(); for (i = 0; i < 6; ++i) { g_data[i].Table = table; g_data[i].Count = g_data[i].Killed = 0; }
        Entry* c = room ? (Entry*)malloc(8 * room) : 0; Entry model[20]; Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; for (i = 0; i < size; ++i) { Take(&c[i], Random(7) - 1); c[i].Key = 100 + i; model[i] = c[i]; }
        for (k = 0; k < 3; ++k) {
            int n = Random(16); Entry value = { 0, 0 }; bool given = Random(2) != 0; if (given) { int d = Random(7) - 1; if (d >= 0 && g_data[d].Killed) d = -1; Take(&value, d); value.Key = Random(1000); } int want = n > room ? size + (size > n - size ? size : n - size) : room; if (n > size && size + (size > n - size ? size : n - size) < n) want = n;
            if (given) Resize(&v, 0, n, &value); else Function(&v, 0, n); for (i = size; i < n; ++i) model[i] = value; size = n; room = want; c = (Entry*)v.First;
            CHECK(v.Last == (char*)(c + n) && v.End == (char*)(c + room) && SizeOf(c) == 8 * (unsigned)room && (!c || EndIsClean(c)) && g_mallocs == g_frees + (c != 0)); CHECK(Counts(&v, &value)); if (g_fails) break; for (i = 0; i < n; ++i) CHECK(c[i].Object == model[i].Object && c[i].Key == model[i].Key); if (value.Object && --value.Object->Count == 0) value.Object->Killed = 1;
        }
        if (g_fails) break; for (i = 0; i < 6; ++i) killed += g_data[i].Killed; free(c); HeapIsEmpty();
    }
    for (turn = 0; turn < 3000 && !g_fails; ++turn) {        // the insertion by itself, at any place, with and without room; the value may be one of the entries
        int i, size = Random(9), room = size + Random(7), at = Random(size + 1), n = Random(6); FreshHeap(); for (i = 0; i < 6; ++i) { g_data[i].Table = table; g_data[i].Count = g_data[i].Killed = 0; } Entry *c = room ? (Entry*)malloc(8 * room) : 0, model[20], value; for (i = 0; i < size; ++i) { Take(&c[i], Random(7) - 1); c[i].Key = 100 + i; model[i] = c[i]; }
        Take(&value, Random(7) - 1); value.Key = Random(1000); const Entry* x = &value; Entry k = value; if (size && Random(3) == 0) { x = c + Random(size); k = *x; } Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; int want = size + n > room && n ? size + (size > n ? size : n) : room; FillInsert(&v, 0, c + at, n, x);
        for (i = size - 1; i >= at; --i) model[i + n] = model[i]; for (i = at; i < at + n; ++i) model[i] = k; size += n; c = (Entry*)v.First; CHECK(v.Last == (char*)(c + size) && v.End == (char*)(c + want) && SizeOf(c) == 8 * (unsigned)want && (!c || EndIsClean(c)) && g_mallocs == g_frees + (c != 0)); CHECK(Counts(&v, &value)); if (!g_fails) for (i = 0; i < size; ++i) CHECK(c[i].Object == model[i].Object && c[i].Key == model[i].Key); free(c); HeapIsEmpty();
    }
    CHECK(killed > 300); Vec v = { 0, 0, 0 }; FreshHeap(); g_refuse = 0; Function(&v, 0, 1); CHECK(v.First == 0 && v.Last == (char*)8 && v.End == (char*)8); HeapIsEmpty();        // no memory: nothing is written to address 0
