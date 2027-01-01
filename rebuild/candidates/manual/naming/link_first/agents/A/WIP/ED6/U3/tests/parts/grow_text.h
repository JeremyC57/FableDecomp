// the growth of a vector of strings, called by itself: room for twice the size (or size + n), every string moves with its count right, the old strings destroyed and their block freed once; without memory nothing is written to address 0
extern "C" void __fastcall Grow(Vec* self, void*, Str* place, const Str* x, const void* tag, unsigned int n, bool end);
static void GrowthTest()
{
    for (int turn = 0; turn < 3000; ++turn) {
        int size = Random(9), at = Random(size + 1), n = Random(5), i, len = size + (size > n ? size : n); const char* key[16]; bool end = at == size && Random(2); FreshHeap(); g_strings = 0;
        Str* c = size || Random(2) ? (Str*)malloc(4 * size + 4 * Random(2)) : 0, other; StrMake(&other, 0, g_text[Random(6)], 0); for (i = 0; i < size; ++i) StrMake(&c[i], 0, key[i] = g_text[Random(6)], 0);
        const Str* x = &other; if (size && Random(3) == 0) x = c + Random(size); const char* k = x->Text; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) }; int before = g_frees;
        Grow(&v, 0, c + at, x, 0, n, end); Str* d = (Str*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = k; size += n;
        CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == 4 * (unsigned)len && (!d || EndIsClean(d)) && g_strings == size + 1);
        if (v.Last == (char*)(d + size) && d) for (i = 0; i < size; ++i) { CHECK(d[i].Text == key[i]); StrDtor(&d[i]); } StrDtor(&other); CHECK(g_strings == 0); free(d); HeapIsEmpty();
    }
    Str x; FreshHeap(); g_strings = 0; StrMake(&x, 0, g_text[2], 0); Vec v = { 0, 0, 0 }; g_refuse = 0; Grow(&v, 0, 0, &x, 0, 1, true); CHECK(v.First == 0 && v.Last == (char*)4 && v.End == (char*)4 && g_strings == 1); HeapIsEmpty();
}
static int Length(const Vec* v) { return (v->Last - v->First) / 4; }
static void Drop(Vec* v) { for (char* p = v->First; p != v->Last; p += 4) StrDtor((Str*)p); free(v->First); }
