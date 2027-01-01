//T CGPUScratchBufferTextureManager::FreeMemoryPage: every texture of the page is freed, the page goes to the list of free slots, which grows
//P heap grow4
struct Page { int Resource; Vec Slots; char Rest[0xC]; }; static char g_self[0x44]; static Page g_pages[6]; static int g_freed;
extern "C" void __fastcall FreeEntry(void* self, void*, int index) { CHECK(self == g_self); int q; for (q = 0; q < 6 && !(Length(&g_pages[q].Slots) && At<int>(g_pages[q].Slots.First, 0) == index); ++q) { } CHECK(q < 6); if (q == 6) exit(4); Vec* v = &g_pages[q].Slots; memmove(v->First, v->First + 4, v->Last - v->First - 4); v->Last -= 4; ++g_freed; }
//A 00f36f40 FreeEntry 12
extern "C" void __fastcall Function(void* self, void*, int page);
//OWN 12
//X 00440990 Grow 28
int main()
{
    for (int turn = 0; turn < 300; ++turn) {
        static int slots[6][8]; int model[40], n = 0, next = 1, i; memset(g_self, 0, sizeof g_self); FreshHeap(); At<Vec>(g_self, 0x10).First = (char*)g_pages; At<Vec>(g_self, 0x10).Last = (char*)(g_pages + 6); Vec* v = &At<Vec>(g_self, 0x28);
        for (int k = 0; k < 20; ++k) {
            int count[6]; for (i = 0; i < 6; ++i) { count[i] = Random(8); g_pages[i].Resource = 5; for (int q = 0; q < count[i]; ++q) slots[i][q] = next++; g_pages[i].Slots.First = (char*)slots[i]; g_pages[i].Slots.Last = g_pages[i].Slots.End = (char*)(slots[i] + count[i]); }
            int page = Random(6); g_freed = 0; Function(g_self, 0, page); model[n++] = page; CHECK(g_freed == count[page]); for (i = 0; i < 6; ++i) CHECK(g_pages[i].Resource == (i == page ? -1 : 5) && Length(&g_pages[i].Slots) == (i == page ? 0 : count[i]));
            CHECK(Length(v) == n && SizeOf(v->First) == (unsigned)(v->End - v->First)); if (Length(v) != n) break;
        }
        CHECK(!memcmp(model, v->First, 4 * Length(v))); CHECK(g_mallocs == g_frees + 1); free(v->First); HeapIsEmpty();
    }
    GrowthTest();
