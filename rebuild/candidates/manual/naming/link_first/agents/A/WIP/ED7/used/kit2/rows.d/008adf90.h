//T vector<CScriptThing>::push_back: every script thing is a counted holder of its thing; the list grows, the old things are ended and their block freed
//P heap
struct Info { int Count; void (__fastcall *Delete)(void*); void* Object; }; struct Holder { void** Table; void* Object; Info* Count; }; static Info g_info[6]; static char g_thing[6]; static int g_ended, g_bases;
extern "C" void __fastcall Deleted(void*) { CHECK(!"a thing that is still held was deleted"); } extern "C" void __fastcall BaseEnd(void*) { ++g_bases; }
//A 0099a2e0 BaseEnd 4
static Holder* const DEAD = (Holder*)0xDEAD0005; extern "C" void* __fastcall EndHolder(Holder* h, void*, int flags) { CHECK(!(flags & 1) && h->Object != DEAD); if (h->Count) --h->Count->Count; h->Object = DEAD; h->Count = 0; ++g_ended; return h; }
static void* g_table[1] = { (void*)EndHolder }; static void Take(Holder* h, int k) { h->Table = g_table; h->Object = k < 0 ? 0 : &g_thing[k]; h->Count = k < 0 ? 0 : &g_info[k]; if (h->Count) ++h->Count->Count; }
static bool Holds(const Holder* h, int k) { return h->Object == (k < 0 ? 0 : &g_thing[k]) && h->Count == (k < 0 ? 0 : &g_info[k]) && h->Table && h->Table != (void**)0x5B5B5B5B; }
static bool Counts(const int* key, int n, int more) { int c[6], i; for (i = 0; i < 6; ++i) c[i] = 1; for (i = 0; i < n; ++i) if (key[i] >= 0) ++c[key[i]]; if (more >= 0) ++c[more]; for (i = 0; i < 6; ++i) if (g_info[i].Count != c[i]) return false; return true; }
typedef void* (__fastcall *Delete)(Holder*, void*, int); static void Drop(Vec* v) { for (Holder* h = (Holder*)v->First; h != (Holder*)v->Last; ++h) ((Delete)h->Table[0])(h, 0, 0); free(v->First); }
static void Start() { FreshHeap(); g_ended = 0; for (int i = 0; i < 6; ++i) { g_info[i].Count = 1; g_info[i].Delete = Deleted; g_info[i].Object = &g_thing[i]; } }
extern "C" void __fastcall Function(Vec* self, void*, const Holder* x); extern "C" void __fastcall Grow(Vec* self, void*, Holder* place, const Holder* x, const void* tag, unsigned int n, bool end);
//OWN 12
//X 008ad5f0 Grow 28
int main()
{
    CHECK(sizeof(Holder) == 12); int turn, i;
    for (turn = 0; turn < 500; ++turn) {        // one after the other, some of them copies of one that the list holds
        Start(); Vec v = { 0, 0, 0 }; int key[24], n = Random(24);
        for (i = 0; i < n; ++i) { Holder x; int k = Random(7) - 1; const Holder* from = &x; if (i && Random(3) == 0) { int q = Random(i); k = key[q]; from = (Holder*)v.First + q; } else Take(&x, k); key[i] = k; Function(&v, 0, from); if (from == &x) EndHolder(&x, 0, 0);
            CHECK((v.Last - v.First) / 12 == i + 1 && SizeOf(v.First) == (unsigned)(v.End - v.First) && g_mallocs == g_frees + 1 && Counts(key, i + 1, -1)); if (g_fails) return 1; } for (i = 0; i < n; ++i) CHECK(Holds((Holder*)v.First + i, key[i])); Drop(&v); CHECK(Counts(key, 0, -1)); HeapIsEmpty();
    }
    for (turn = 0; turn < 3000; ++turn) {        // the growth by itself: n things at any place
        int size = Random(9), at = Random(size + 1), n = Random(5), key[16], len = size + (size > n ? size : n), k = Random(7) - 1; bool end = at == size && Random(2); Start(); Holder *c = size || Random(2) ? (Holder*)malloc(12 * size + 12) : 0, other; for (i = 0; i < size; ++i) Take(&c[i], key[i] = Random(7) - 1);
        Take(&other, k); const Holder* x = &other; if (size && Random(3) == 0) { int q = Random(size); x = c + q; EndHolder(&other, 0, 0); Take(&other, k = key[q]); } Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) }; int ended = g_ended, before = g_frees; Grow(&v, 0, c + at, x, 0, n, end);
        Holder* d = (Holder*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; CHECK(g_ended == ended + size && g_frees == before + (c != 0)); size += n;
        CHECK((!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == 12 * (unsigned)len && (!d || EndIsClean(d)) && Counts(key, size, k)); if (g_fails) return 1; for (i = 0; i < size; ++i) CHECK(Holds(&d[i], key[i])); Drop(&v); EndHolder(&other, 0, 0); CHECK(Counts(key, 0, -1)); HeapIsEmpty();
    }
    Holder x; Start(); Take(&x, 2); Vec v = { 0, 0, 0 }; g_refuse = 0; Function(&v, 0, &x); CHECK(v.First == 0 && v.Last == (char*)12 && v.End == (char*)12 && g_info[2].Count == 2); HeapIsEmpty();        // no memory: nothing is written to address 0, nothing counted
