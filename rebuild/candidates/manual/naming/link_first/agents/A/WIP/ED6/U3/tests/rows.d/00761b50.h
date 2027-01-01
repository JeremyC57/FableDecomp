//T CTCShapeManager::GetBestTrack: the first shape of the list whose type is 1 (a track), found in lists of every length; false and nothing written without one; the count of every shape is unchanged
struct Shape { void** Table; int Type; }; struct Pointer { Shape* Data; int* Info; }; static int g_asked; static Shape g_shapes[40]; static Pointer g_list[41]; static int g_info[40][3];
extern "C" long __fastcall TypeOf(const Shape* s) { ++g_asked; return s->Type; } extern "C" void __fastcall Never(void*) { CHECK(!"a shape was deleted"); }
extern "C" bool __fastcall Function(const void* self, void*, const Shape** out);
//OWN 12
int main()
{
    static void* table[2] = { (void*)Never, (void*)TypeOf }; static Pointer* self[8]; int found = 0;
    for (int turn = 0; turn < 6000; ++turn) {
        int n = turn % 41, want = -1, odds = 1 + Random(40), i; for (i = 0; i < n; ++i) { g_shapes[i].Table = table; g_shapes[i].Type = Random(odds) ? Random(2) * 2 : 1; if (g_shapes[i].Type == 1 && want < 0) want = i; g_info[i][0] = 1 + Random(3); g_info[i][1] = (int)Never; g_info[i][2] = g_info[i][0]; g_list[i].Data = &g_shapes[i]; g_list[i].Info = g_info[i]; }
        self[3] = g_list; self[4] = g_list + n; self[5] = g_list + 41; const Shape *mark = (const Shape*)0x77, *out = mark; g_asked = 0;
        bool got = Function(self, 0, &out); CHECK(got == (want >= 0) && out == (want >= 0 ? &g_shapes[want] : mark) && g_asked == (want >= 0 ? want + 1 : n)); found += got; for (i = 0; i < n; ++i) CHECK(g_info[i][0] == g_info[i][2]);
    }
    CHECK(found > 1500);
