// CArray<T> is a vector {first, last, end}. The stand-in of DeallocateMemory gives the block back and empties the array.
static int g_dropped; extern "C" void __fastcall DropMemory(Vec* v) { ++g_dropped; free(v->First); v->First = v->Last = v->End = 0; }
//A 009b4ae0 DropMemory 4
//A 009b4a90 DropMemory 4
extern "C" void __fastcall Function(Vec* self); extern "C" void __fastcall Insert(Vec* self, void*, void* place, const void* first, const void* last, const void* tag);
template<class T> static void ArrayTest(T*)
{
    for (int turn = 0; turn < 4000; ++turn) {
        int size = Random(20), room = size + Random(3) * Random(12), i, n = Random(12), at = Random(size + 1); T key[40], more[12]; FreshHeap(); g_dropped = 0; T* c = room ? (T*)malloc(room * sizeof(T)) : 0; Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; for (i = 0; i < size; ++i) c[i] = key[i] = (T)(Random(100000) * 7919);
        if (turn % 2) { Function(&v); int want = room > size ? size : room; CHECK(g_dropped == (room > size) && (room > size || v.First == (char*)c)); room = want; }        // the spare room goes, the items stay
        else {        // n items from elsewhere go in front of the place; the room becomes twice the size or size + n if they do not fit
            for (i = 0; i < n; ++i) more[i] = (T)(Random(100000) * 104729); Insert(&v, 0, c + at, more, more + n, 0); if (size + n > room) { room = size + (size > n ? size : n); CHECK(v.First != (char*)c || !c); } else CHECK(v.First == (char*)c); for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = 0; i < n; ++i) key[at + i] = more[i]; size += n;
        }
        T* d = (T*)v.First; CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + room) && SizeOf(d) == room * sizeof(T) && (!room || EndIsClean(d)) && g_mallocs == g_frees + (d != 0)); if (v.Last == (char*)(d + size)) for (i = 0; i < size; ++i) CHECK(d[i] == key[i]); free(d); HeapIsEmpty();
    }
}
