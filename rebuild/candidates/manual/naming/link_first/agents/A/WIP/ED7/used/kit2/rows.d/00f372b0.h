//T CGPUScratchBufferTextureManager::AllocResourceEntry: the last free slot or a new one, its number goes to the page's list, which grows
//P heap grow4
struct Entry { int Type; void *Texture, *Surface; int Page, Width, Height, Levels, Format, Samples; unsigned long Usage; int Pool; }; struct Page { int Pool; Vec List; char Rest[0xC]; };
static char g_self[0x40]; static Entry g_entries[80]; static Page g_pages[4]; static int g_resized;
extern "C" void __fastcall Resize(Vec* v, void*, unsigned int n, const Entry* x) { CHECK(v == &At<Vec>(g_self, 4) && n == (unsigned)(v->Last - v->First) / sizeof(Entry) + 1); CHECK(x->Type == 0 && !x->Texture && !x->Surface && x->Page == -1 && x->Format == -1); ((Entry*)v->First)[n - 1] = *x; v->Last += sizeof(Entry); ++g_resized; }
//A 00f385a0 Resize 16
extern "C" int __fastcall Function(void* self, void*, int page);
//OWN 12
//X 00440990 Grow 28
int main()
{
    CHECK(sizeof(Entry) == 0x2C && sizeof(Page) == 0x1C);
    for (int turn = 0; turn < 300; ++turn) {
        int model[4][80], n[4] = { 0 }, used = 0, spare[4], spares, i; memset(g_self, 0, sizeof g_self); memset(g_entries, 0x77, sizeof g_entries); memset(g_pages, 0, sizeof g_pages); FreshHeap(); g_resized = 0;
        At<char*>(g_self, 4) = At<char*>(g_self, 8) = (char*)g_entries; At<char*>(g_self, 0x10) = (char*)g_pages; At<char*>(g_self, 0x14) = (char*)(g_pages + 4); spares = Random(4); used = spares ? 10 : 0; At<char*>(g_self, 8) += used * sizeof(Entry);
        for (i = 0; i < spares; ++i) spare[i] = 9 - 2 * i; At<char*>(g_self, 0x34) = (char*)spare; At<char*>(g_self, 0x38) = (char*)(spare + spares);
        for (int k = 0; k < 40; ++k) {
            int page = Random(4), want = spares ? spare[--spares] : used++, before = g_resized; bool fresh = want == used - 1 && want >= 10 || used <= 10 && At<char*>(g_self, 0x38) == (char*)spare; CHECK(Function(g_self, 0, page) == want); CHECK(g_resized == before + fresh); model[page][n[page]++] = want;
            CHECK(g_entries[want].Page == page && !g_entries[want].Surface && !g_entries[want].Texture); CHECK(At<char*>(g_self, 0x38) == (char*)(spare + spares)); if (Length(&g_pages[page].List) != n[page]) break;
        }
        for (i = 0; i < 4; ++i) { Vec* v = &g_pages[i].List; CHECK(Length(v) == n[i] && SizeOf(v->First) == (unsigned)(v->End - v->First)); CHECK(Length(v) != n[i] || !memcmp(model[i], v->First, 4 * n[i])); free(v->First); } HeapIsEmpty();
    }
    GrowthTest();
