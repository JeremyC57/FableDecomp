//T CTCGraphicAppearance::GetFocalPos: the main focal point of a mesh, else the point for the targeting cursor, else the place of the thing; GetHelperPoint by itself with all flags
//P heap meshes
extern "C" V3* __fastcall Function(const Look* self, void*, V3* result, float time);
//OWN 16
int main()
{
    HelperTest(); int kinds[3] = { 0, 0, 0 };
    for (int turn = 0; turn < 12000; ++turn) { NewLook(); int loads = 0; float time = (float)Random(64) / 64; V3 want, got = { 1, 2, 3 }; int k = Want(g_main, 0, 0, &want, time, &loads) ? 0 : Want(g_cursor, 0, 0, &want, time, &loads) ? 1 : 2; if (k == 2) { want.X = 500; want.Y = time; want.Z = -time; } Before(time); CHECK(Function(&g_look, 0, &got, time) == &got && Same(got, want)); After(loads); ++kinds[k]; if (g_fails > 10) break; }
    CHECK(kinds[0] > 1000 && kinds[1] > 1000 && kinds[2] > 1000);
