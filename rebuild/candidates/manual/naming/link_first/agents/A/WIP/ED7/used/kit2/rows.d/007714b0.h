//T CTCOpinionSource::PushNewSourceDef: a definition that is accepted goes to the end of the stack, which grows
//P heap grow4
static int g_asked; static bool g_answer; static char g_self[0x20]; extern "C" bool __fastcall Setup(void* self, void*, int def) { CHECK(self == g_self); g_asked = def; return g_answer; }
//A 007713c0 Setup 12
extern "C" bool __fastcall Function(void* self, void*, int def);
//OWN 12
//X 00440990 Grow 28
int main()
{
    for (int turn = 0; turn < 200; ++turn) {
        int model[40], n = 0; Vec* v = &At<Vec>(g_self, 0xC); memset(g_self, 0, sizeof g_self); FreshHeap();
        for (int i = 0; i < 40; ++i) { int def = Random(10000); g_answer = Random(3) != 0; CHECK(Function(g_self, 0, def) == g_answer && g_asked == def); if (g_answer) model[n++] = def; CHECK(Length(v) == n && v->End >= v->Last && SizeOf(v->First) == (unsigned)(v->End - v->First)); if (Length(v) != n) break; }
        CHECK(n == 0 || !memcmp(model, v->First, 4 * n)); CHECK(g_mallocs == g_frees + (n != 0)); free(v->First); HeapIsEmpty();
    }
    GrowthTest();
