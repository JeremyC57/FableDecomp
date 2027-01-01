// Behaviour test for 0x00761560, NShape::DrawPrimitiveLineOverLandscape draws a line over the ground in pieces: the further the middle is from the eye the longer a piece; each piece starts where the last one ended, 0.15 above the ground. Runs the row's object.
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
static int g_fails;
#define CHECK(c) do { if (!(c)) { if (++g_fails < 20) printf("line %d: %s\n", __LINE__, #c); } } while (0)
template<class T> static T& At(const void* object, int offset) { return *(T*)((char*)object + offset); }
static unsigned int g_random = 1;
static int Random(int n) { g_random = g_random * 1103515245u + 12345u; return (int)((g_random >> 12) % (unsigned int)n); }
#include <math.h>
struct V3 { float X, Y, Z; }; struct Piece { int Kind, Zero; unsigned char Flags[4]; V3 From, To; unsigned char Colour[4]; float Width; int Zeroes[3]; unsigned char One; }; struct Canvas { void** Table; };
static Piece g_piece[400]; static int g_pieces, g_asks, g_ground[4]; static Canvas g_canvas; static V3 g_ask[401];
extern "C" float __fastcall Ground(const void* map, void*, const V3* at) { CHECK(map == g_ground); if (g_asks < 401) g_ask[g_asks] = *at; ++g_asks; return at->X * 0.25f - at->Y * 0.5f; }
#pragma comment(linker, "/alternatename:?GetGroundSizeZAt@CWorldMap@@QBEMABVC3DVector@@@Z=@Ground@12")
static void __fastcall Draw(Canvas* self, void*, const Piece* p) { CHECK(self == &g_canvas && p->Kind == 6); if (g_pieces < 400) g_piece[g_pieces] = *p; ++g_pieces; }
extern "C" void __fastcall Line(const void* info, const void* map, const V3* from, const V3* to, const V3* eye, const unsigned char* colour);
#pragma comment(linker, "/alternatename:@Line@24=?DrawPrimitiveLineOverLandscape@NShape@@YIXABVCEnginePrimitivePrepareInfo@@ABVCWorldMap@@ABVC3DVector@@22ABVCRGBColour@@@Z")
static bool Near(double a, double b) { return fabs(a - b) < 0.02; }
int main()
{
    CHECK(sizeof(Piece) == 0x3C); static void* table[21]; table[20] = (void*)Draw; g_canvas.Table = table; static char info[0x38]; At<Canvas*>(info, 0x34) = &g_canvas; static const double tanh_step = 0.05; int most = 0;
    for (int turn = 0; turn < 4000; ++turn) {
        V3 a = { (float)Random(400) / 4, (float)Random(400) / 4, (float)Random(40) }, b = { a.X + Random(40) - 20, a.Y + Random(40) - 20, a.Z + Random(10) - 5 }, eye = { a.X + Random(80) - 40, a.Y + Random(80) - 40, a.Z + Random(40) }; if (a.X == b.X && a.Y == b.Y && a.Z == b.Z) b.X += 1; unsigned char colour[4]; for (int i = 0; i < 4; ++i) colour[i] = (unsigned char)Random(256);
        V3 d = { b.X - a.X, b.Y - a.Y, b.Z - a.Z }, m = { (a.X + b.X) / 2 - eye.X, (a.Y + b.Y) / 2 - eye.Y, (a.Z + b.Z) / 2 - eye.Z }; double away = sqrt(m.X * m.X + m.Y * m.Y + m.Z * m.Z), step = tanh(away * tanh_step) * 5 + 0.25, length = sqrt(d.X * d.X + d.Y * d.Y + d.Z * d.Z), ratio = length / step; if (ratio - floor(ratio) < 0.001 || ratio - floor(ratio) > 0.999) continue;
        int n = (int)ratio + 1; g_pieces = g_asks = 0; Line(info, g_ground, &a, &b, &eye, colour); CHECK(g_pieces == n && g_asks == n + 1 && g_ask[0].X == a.X && g_ask[0].Y == a.Y && g_ask[0].Z == a.Z); if (n > most) most = n;
        for (int k = 0; k < n && k < 400; ++k) { const Piece& p = g_piece[k]; double t = (k + 1) * step / length; V3 e = k == n - 1 ? b : a; if (k < n - 1) { e.X = (float)(a.X + d.X * t); e.Y = (float)(a.Y + d.Y * t); }
            CHECK(Near(p.To.X, e.X) && Near(p.To.Y, e.Y) && Near(p.To.Z, e.X * 0.25 - e.Y * 0.5 + 0.15)); V3 s = { a.X, a.Y, a.X * 0.25f - a.Y * 0.5f + 0.15f }; if (k) s = g_piece[k - 1].To; CHECK(p.From.X == s.X && p.From.Y == s.Y && Near(p.From.Z, s.Z));
            CHECK(p.Zero == 0 && !p.Flags[0] && !p.Flags[1] && !p.Flags[2] && !memcmp(p.Colour, colour, 4) && p.Width == 0.05f && !p.Zeroes[0] && !p.Zeroes[1] && !p.Zeroes[2] && p.One == 1); }
        if (g_fails > 10) break;
    }
    CHECK(most > 12);
    printf(g_fails ? "00761560_TEST FAIL\n" : "00761560_TEST PASS\n");
    return g_fails ? 1 : 0;
}
