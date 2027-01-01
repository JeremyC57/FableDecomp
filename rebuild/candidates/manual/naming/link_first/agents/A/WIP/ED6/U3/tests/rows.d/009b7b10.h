//T CArray<pair<unsigned long, unsigned long> >::DeallocateUnusedMemory: the spare room goes, the pairs stay; the insertion of a range in every place and with every room
//P heap range
namespace std { template<class A, class B> struct pair { A first; B second; }; typedef pair<unsigned long, unsigned long> Pair; template<class I, class O> O __fastcall copy(I first, I last, O result); template<> Pair* __fastcall copy(const Pair* first, const Pair* last, Pair* result) { while (first != last) *result++ = *first++; return result; } }
//D ??$copy@PBU?$pair@KK@std@@PAU12@@std@@YIPAU?$pair@KK@0@PBU10@0PAU10@@Z
//OWN 4
//X 009b54e0 Insert 24
//X 009b4eb0 Reserve 12
//X 009b5fb0 Empty 4
extern "C" void __fastcall Reserve(Vec* self, void*, unsigned int room); extern "C" void __fastcall Empty(Vec* self);
int main()
{
    g_dropped = 0; for (int turn = 0; turn < 4000; ++turn) {        // the function by itself: DeallocateMemory stands in its object
        int size = Random(12), room = size + Random(5), i; __int64 key[12]; FreshHeap(); __int64* c = room ? (__int64*)malloc(8 * room) : 0; for (i = 0; i < size; ++i) c[i] = key[i] = (__int64)Random(100000) * 104729 * 65537;
        Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; Function(&v); __int64* d = (__int64*)v.First;
        CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + size) && (room == size) == (d == c && g_mallocs == (c != 0)) && SizeOf(d) == 8 * (unsigned)size && (!d || EndIsClean(d)));
        if (g_fails) break;
        for (i = 0; i < size; ++i) CHECK(d[i] == key[i]);
        free(d); HeapIsEmpty();
    }
    for (int turn2 = 0; turn2 < 4000; ++turn2) {        // n pairs from elsewhere go in front of the place; the room becomes twice the size or size + n if they do not fit
        int size = Random(20), room = size + Random(3) * Random(12), i, n = Random(12), at = Random(size + 1); __int64 key[40], more[12]; FreshHeap(); __int64* c = room ? (__int64*)malloc(8 * room) : 0; Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) };
        for (i = 0; i < size; ++i) c[i] = key[i] = (__int64)Random(100000) * 7919 * 65537; for (i = 0; i < n; ++i) more[i] = (__int64)Random(100000) * 104729 * 65537;
        Insert(&v, 0, c + at, more, more + n, 0); if (size + n > room) { room = size + (size > n ? size : n); CHECK(v.First != (char*)c || !c); } else CHECK(v.First == (char*)c);
        for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = 0; i < n; ++i) key[at + i] = more[i]; size += n; __int64* d = (__int64*)v.First;
        CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + room) && SizeOf(d) == 8 * (unsigned)room && (!room || EndIsClean(d)) && g_mallocs == g_frees + (d != 0));
        if (v.Last == (char*)(d + size)) for (i = 0; i < size; ++i) CHECK(d[i] == key[i]);
        free(d); HeapIsEmpty(); if (g_fails) break;
    }
    for (int turn3 = 0; turn3 < 4000; ++turn3) {        // room for n pairs: a new block only if they do not fit; then the whole array is emptied
        int size = Random(12), room = size + Random(5), n = Random(20), i; __int64 key[12]; FreshHeap(); __int64* c = room ? (__int64*)malloc(8 * room) : 0; for (i = 0; i < size; ++i) c[i] = key[i] = (__int64)Random(100000) * 7919 * 65537;
        Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) }; Reserve(&v, 0, n); __int64* d = (__int64*)v.First; if (n > room) { room = n; CHECK(d != c); } else CHECK(d == c);
        CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + room) && SizeOf(d) == 8 * (unsigned)room && (!room || EndIsClean(d)) && g_mallocs == g_frees + (d != 0)); if (g_fails) break;
        for (i = 0; i < size; ++i) CHECK(d[i] == key[i]);
        Empty(&v); CHECK(!v.First && !v.Last && !v.End && g_mallocs == g_frees); HeapIsEmpty(); if (g_fails) break;
    }
