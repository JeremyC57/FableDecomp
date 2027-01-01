//T CMap::InitThemePalette: 256 empty entries, the first one used, whatever the list held; then the stand-in theme is added
//P heap grow8
static char g_map[0x1A80]; static int g_added; extern "C" unsigned char __fastcall AddTheme(void* map, void*, unsigned long theme) { CHECK(map == g_map && theme == 0x1234567); ++g_added; return 1; }
//A 008f70f0 AddTheme 12
extern "C" void __fastcall Function(void* self);
//OWN 4
//X 008f7390 Grow 28
int main()
{
    static char manager[0xD8], def[0x54]; At<void*>(manager, 0xD0) = def; At<int>(def, 0x50) = 0x1234567; Vec* v = &At<Vec>(g_map, 0x1A6C); At<void*>(g_map, 0x1C) = manager;
    for (int turn = 0; turn < 60; ++turn) {
        FreshHeap(); int room = turn ? Random(400) : 0, old = Random(room + 1); v->First = room ? (char*)malloc(8 * room) : 0; v->Last = v->First + 8 * old; v->End = v->First + 8 * room; g_added = 0;
        Function(g_map); CHECK(g_added == 1 && Length(v) == 256 && SizeOf(v->First) == (unsigned)(v->End - v->First) && g_mallocs == g_frees + 1); if (Length(v) == 256) for (int i = 0; i < 256; ++i) CHECK(At<int>(v->First, 8 * i) == 0 && At<char>(v->First, 8 * i + 4) == (i == 0)); free(v->First); HeapIsEmpty();
    }
    GrowthTest();
