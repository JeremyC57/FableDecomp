//T CTCTavernGameCardBase::CardsMoving collects cards with vector<CCard*>::insert(place, first, last): a range from elsewhere in every place and with every room
//P heap
extern "C" void __fastcall Insert(Vec* self, void*, int* place, int* first, int* last, const void* tag);
//X 008f28a0 Insert 24
int main()
{
    for (int turn = 0; turn < 8000; ++turn) {        // the room becomes twice the size or size + n if the cards do not fit
        int size = Random(20), room = size + Random(3) * Random(12), i, n = Random(12), at = Random(size + 1), key[40], more[13]; FreshHeap(); int* c = room ? (int*)malloc(4 * room) : 0; Vec v = { (char*)c, (char*)(c + size), (char*)(c + room) };
        for (i = 0; i < size; ++i) c[i] = key[i] = Random(100000); for (i = 0; i < n; ++i) more[i] = Random(100000) + 200000; more[n] = -1;
        Insert(&v, 0, c + at, more, more + n, 0); if (size + n > room) { room = size + (size > n ? size : n); CHECK(v.First != (char*)c || !c); } else CHECK(v.First == (char*)c);
        for (i = size - 1; i >= at; --i) key[i + n] = key[i]; for (i = 0; i < n; ++i) key[at + i] = more[i]; size += n; int* d = (int*)v.First;
        CHECK(v.Last == (char*)(d + size) && v.End == (char*)(d + room) && SizeOf(d) == 4u * room && (!room || EndIsClean(d)) && g_mallocs == g_frees + (d != 0));
        if (v.Last == (char*)(d + size)) for (i = 0; i < size; ++i) CHECK(d[i] == key[i]);
        free(d); HeapIsEmpty(); if (g_fails) break;
    }
