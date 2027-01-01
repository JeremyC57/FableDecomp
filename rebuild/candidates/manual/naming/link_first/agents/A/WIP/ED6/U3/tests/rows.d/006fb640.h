//T std::for_each over animation events: those from the start time up to the end time go to the end of the small vector, which grows by one each; its resize keeps the events that fit
//P heap
struct Event { int Id; float Time; }; struct List { Event* First; int Count; }; struct Filter { float Start, End; List* To; };
void* __cdecl operator new[](unsigned int size) { return malloc(size); } void __cdecl operator delete[](void* p) { free(p); }
//D ??_U@YAPAXI@Z
//D ??_V@YAXPAX@Z
extern "C" Filter* __fastcall Function(Filter* result, const Event* first, const Event* last, Filter filter); extern "C" void __fastcall Resize(List* self, void*, int count, const Event* value);
//OWN 24
//X 006fade0 Resize 16
static void Fill(List* l, Event* key, int n) { l->Count = n; l->First = n ? (Event*)malloc(8 * n) : 0; for (int i = 0; i < n; ++i) { key[i].Id = Random(100000); key[i].Time = (float)Random(100); l->First[i] = key[i]; } }
int main()
{
    for (int turn = 0; turn < 3000; ++turn) {
        FreshHeap(); List list; Event key[40], event[12]; int had = Random(6), n = Random(12), i, count = had; Fill(&list, key, had); Filter f = { (float)Random(8), (float)Random(10), &list }, result;
        for (i = 0; i < n; ++i) { event[i].Id = Random(100000); event[i].Time = (float)Random(10); if (event[i].Time >= f.Start && event[i].Time < f.End) key[count++] = event[i]; }
        CHECK(Function(&result, event, event + n, f) == &result && !memcmp(&result, &f, sizeof f)); CHECK(list.Count == count && SizeOf(list.First) == 8u * count && (!count || !memcmp(list.First, key, 8 * count) && EndIsClean(list.First))); free(list.First); HeapIsEmpty();
    }
    for (int turn2 = 0; turn2 < 3000; ++turn2) {
        FreshHeap(); List list; Event key[40]; int had = Random(12), n = Random(14) - 1, i; Fill(&list, key, had); Event value = { Random(100000), 7.5f }; for (i = had; i < n; ++i) key[i] = value; Resize(&list, 0, n, &value); if (n < 0) n = 0;
        CHECK(list.Count == n && SizeOf(list.First) == 8u * n && (!n ? !list.First : !memcmp(list.First, key, 8 * n) && EndIsClean(list.First))); free(list.First); HeapIsEmpty();
    }
