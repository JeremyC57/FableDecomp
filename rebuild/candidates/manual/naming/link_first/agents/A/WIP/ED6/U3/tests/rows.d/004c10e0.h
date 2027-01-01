//T CTCGraphicAppearance::GetStaticFocalPos: the main focal point at rest, or the place of the thing; what it is away from that place is kept; GetHelperPoint by itself with all flags
//P heap meshes
extern "C" V3* __fastcall Function(Look* self, void*, V3* result);
//OWN 12
int main()
{
    HelperTest(); int good = 0;
    for (int turn = 0; turn < 12000; ++turn) { NewLook(); int loads = 0; unsigned char flags = g_look.Flags; V3 want, got = { 1, 2, 3 }, far = { 0, 0, 0 }, place = { 500, 1, -1 }; if (Want(g_main, 0, 4, &want, 1, &loads)) { far.X = want.X - 500; far.Y = want.Y - 1; far.Z = want.Z + 1; ++good; } else want = place; Before(1); CHECK(Function(&g_look, 0, &got) == &got && Same(got, want) && Same(g_look.Offset, far) && g_look.Flags == (flags | 0x20)); After(loads); if (g_fails > 10) break; }
    CHECK(good > 2000);
