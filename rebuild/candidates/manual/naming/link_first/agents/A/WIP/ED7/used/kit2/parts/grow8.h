// the growth of a vector of eight-byte pairs, called by itself: room for twice the size (or size + n), the old block freed once, the order kept; n values, the value may stand in the old block; without memory nothing is written to address 0
struct Pair8 { int Key, Value; }; extern "C" void __fastcall Grow(Vec* self, void*, Pair8* place, const Pair8* x, const void* tag, unsigned int n, bool end);
static Pair8 NewPair() { Pair8 p; p.Key = Random(100000); p.Value = Random(2); return p; } static bool Same(const Pair8& a, const Pair8& b) { return a.Key == b.Key && a.Value == b.Value; }
static int Length(const Vec* v) { return (v->Last - v->First) / 8; }
static void GrowthTest()
{
    for (int turn = 0; turn < 3000; ++turn) {
        int size = Random(9), at = Random(size + 1), n = Random(5), i, len = size + (size > n ? size : n); Pair8 key[16]; bool end = at == size && Random(2); FreshHeap();
        Pair8 *c = size || Random(2) ? (Pair8*)malloc(8 * size + 8 * Random(2)) : 0, other = NewPair(); for (i = 0; i < size; ++i) c[i] = key[i] = NewPair();
        const Pair8* x = &other; if (size && Random(3) == 0) x = c + Random(size); Pair8 k = *x; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) }; int before = g_frees;
        Grow(&v, 0, c + at, x, 0, n, end); Pair8* d = (Pair8*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n;
        CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == 8 * (unsigned)len && (!d || EndIsClean(d)));
        if (v.Last == (char*)(d + size) && d) for (i = 0; i < size; ++i) CHECK(Same(d[i], key[i])); free(d); HeapIsEmpty();
    }
    Pair8 x = NewPair(); FreshHeap(); Vec v = { 0, 0, 0 }; g_refuse = 0; Grow(&v, 0, 0, &x, 0, 1, true); CHECK(v.First == 0 && v.Last == (char*)8 && v.End == (char*)8); HeapIsEmpty();
}
