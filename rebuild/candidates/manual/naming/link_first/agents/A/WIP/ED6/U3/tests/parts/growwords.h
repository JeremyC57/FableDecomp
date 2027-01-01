// the growth of a vector of values of W words, called by itself: room for twice the size (or size + n), the old block freed once, the order kept; n values, the value may stand in the old block
template<int W> struct Words { int At[W]; };
template<int W> static void GrowthOf(void (__fastcall *grow)(Vec*, void*, void*, const void*, const void*, unsigned int, bool))
{
    typedef Words<W> T; for (int turn = 0; turn < 3000; ++turn) {
        int size = Random(9), at = Random(size + 1), n = Random(5), i, k, len = size + (size > n ? size : n); T key[16], other; bool end = at == size && Random(2); FreshHeap(); T* c = size || Random(2) ? (T*)malloc(sizeof(T) * (size + Random(2))) : 0;
        for (k = 0; k < W; ++k) { other.At[k] = Random(100000); for (i = 0; i < size; ++i) c[i].At[k] = key[i].At[k] = Random(100000); } const T* x = &other; if (size && Random(3) == 0) x = c + Random(size); T value = *x; Vec v = { (char*)c, (char*)(c + size), (char*)(c + size) };
        int before = g_frees; grow(&v, 0, c + at, x, 0, n, end); T* d = (T*)v.First; for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = at; i < at + n; ++i) key[i] = value; size += n;
        CHECK(g_frees == before + (c != 0) && (!c || d != c) && v.Last == (char*)(d + size) && v.End == (char*)(d + len) && SizeOf(d) == sizeof(T) * len && (!d || EndIsClean(d))); if (v.Last == (char*)(d + size) && d) CHECK(!memcmp(d, key, sizeof(T) * size)); free(d); HeapIsEmpty(); if (g_fails > 10) return;
    }
}
