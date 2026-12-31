// Links the row's object: CPSCRenderMesh::GetComponentCost. With a mesh bank: the triangles of the mesh per particle, the area of the ball around the larger of the start and end sizes (three times 11 bits for 0 to 20, two
// decimals, scaled by the system), and the materials times the triangles; the mesh's counted pointer is released. With a trail bank as for a sprite. The mesh bank's functions are bound here.
#include <cstdio>
#include <cstring>
#include <cstdlib>
static int g_bad = 0;
#define CHECK(c) do { if (!(c)) { ++g_bad; std::printf("line %d: %s\n", __LINE__, #c); } } while (0)
struct Count { long Refs; void (__fastcall* Gone)(void*); void* Object; };
struct Pointer { void* Object; Count* Info; };
struct Cost { float Polys, Pixels, Two, Render; };
struct System { unsigned char a[0x50]; unsigned long Flags; unsigned char b[0xC]; float Scale[3]; unsigned long After; };         // bit 7 of the flags: particles are scaled
static unsigned long g_self[0x20]; static System g_system;
static double Near(double a, double b) { double d = a - b; if (d < 0) d = -d; double m = b < 0 ? -b : b; return d <= m * 1e-5 + 1e-5; }
static double Rounded(double value) { double v = value * 100; long n = (long)(v + 0.5); return n / 100.0; }              // two decimals
static double Largest(double s) { return s * (g_system.Flags & 0x80 ? (g_system.Scale[0] > g_system.Scale[1] ? (g_system.Scale[0] > g_system.Scale[2] ? g_system.Scale[0] : g_system.Scale[2]) : (g_system.Scale[1] > g_system.Scale[2] ? g_system.Scale[1] : g_system.Scale[2])) : 1.0); }
static void Field(int offset, int shift, int bits, unsigned long value) { unsigned long& w = g_self[offset / 4]; unsigned long mask = ((1u << bits) - 1) << shift; w = (w & ~mask) | (value << shift & mask); }
extern "C" void __fastcall Row(void* self, int, Cost* cost, const System* system, float particles, float);
#pragma comment(linker, "/alternatename:@Row@24=?GetComponentCost@CPSCRenderMesh@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z")
static const float g_scales[4][3] = { { 1, 1, 1 }, { 2, 0.5f, 0.25f }, { 0.5f, 3, 1.5f }, { 0.5f, 0.75f, 4 } };
static void Trail(double* want, double particles, unsigned long width, unsigned long length)
{
    double w = Largest(Rounded(width * 10.0 / 1023)), l = length * 0.001; if (l > 2) l = 2; l = Largest(l * 0.5); double area = w * l * particles; want[0] += 2 * particles; want[1] += area; want[3] += area + 2 * particles;
}
static unsigned long g_mesh[0x30]; static Count g_count; static int g_gone = 0, g_deleted = 0, g_bank = 0, g_info = 0; static bool g_found = true; static unsigned long g_triangles = 0;
static void __fastcall Gone(void* object) { CHECK(object == g_mesh); ++g_gone; }
void __cdecl operator delete(void* p) { CHECK(p == &g_count && g_gone == 1); ++g_deleted; }
extern "C" void* __fastcall Bank() { return &g_bank; }
extern "C" void* __fastcall Peek(void* self, int, unsigned long index) { CHECK(self == &g_bank && index == 7); return &g_info; }
extern "C" bool __fastcall Mesh(void* self, int, Pointer* out, unsigned long a, unsigned long b) { CHECK(self == &g_info && a == 0 && b == 0 && out->Object == 0 && out->Info == 0); if (g_count.Refs) { out->Object = g_mesh; out->Info = &g_count; } return g_found; }
extern "C" unsigned long __fastcall Triangles(void* self, int) { CHECK(self == g_mesh); return g_triangles; }
#pragma comment(linker, "/alternatename:?GetMeshBank@NParticleEngine@@YIABVCMeshDataBank@@XZ=@Bank@0")
#pragma comment(linker, "/alternatename:?PeekMeshInfo@CMeshDataBank@@QBEPBVC3DMeshInfo@@K@Z=@Peek@12")
#pragma comment(linker, "/alternatename:?GetMesh@C3DMeshInfo@@QBE_NAAV?$CCountedPointer@$$CBVC3DMesh2@@@@KK@Z=@Mesh@20")
#pragma comment(linker, "/alternatename:?GetTriangleCount@C3DMesh2@@QBEKXZ=@Triangles@8")
int main()
{
    static const unsigned long sizes[6] = { 0, 3, 700, 1234, 2046, 2047 }; int bank, i, j, k, f;
    for (bank = 0; bank < 4; ++bank) for (i = 0; i < 6; ++i) for (j = 0; j < 6; ++j) for (k = 0; k < 4; ++k) for (f = 0; f < 4; ++f) {
        std::memset(g_self, f & 1 ? 0xFF : 0, sizeof(g_self)); std::memset(&g_system, 0x5A, sizeof(g_system)); g_system.Flags = f & 2 ? 0x80 : 0xFFFFFF7F; std::memcpy(g_system.Scale, g_scales[k], 12);
        unsigned long s[3], e[3], length = (unsigned long)(j == 0 ? 4095 : 511 * j), width = sizes[i] / 2; s[0] = sizes[i]; s[1] = sizes[(i + 2) % 6]; s[2] = sizes[(i + 5) % 6]; e[0] = sizes[(j + 1) % 6]; e[1] = sizes[j]; e[2] = sizes[(j * 5) % 6];
        g_self[3] = bank & 1 ? 7 : 0; g_self[4] = bank & 2 ? 9 : 0; Field(0x34, 0, 11, s[0]); Field(0x34, 11, 11, s[1]); Field(0x38, 0, 11, s[2]); Field(0x38, 13, 11, e[0]); Field(0x3C, 0, 11, e[1]); Field(0x3C, 11, 11, e[2]); Field(0x44, 8, 10, width); Field(0x30, 0, 12, length);
        g_found = (i + j + k) % 5 != 0; g_count.Refs = (i + k) % 3; long refs = g_count.Refs; if (!refs) g_found = false; g_count.Gone = Gone; g_count.Object = g_mesh; g_gone = g_deleted = 0; g_triangles = 100 * j + 1; g_mesh[0x88 / 4] = k + 2;
        Cost c = { 10, 20, 30, 40 }; double want[4] = { 10, 20, 30, 40 }, particles = 1.5 + 3 * k, a = 0, b = 0, r = 0; int n;
        for (n = 0; n < 3; ++n) { double x = Rounded(s[n] * 20.0 / 2047), y = Rounded(e[n] * 20.0 / 2047); a += x * x; b += y * y; }
        for (n = 0; n < 3; ++n) { double x = Rounded((a > b ? s : e)[n] * 20.0 / 2047) * (f & 2 ? g_scales[k][n] : 1); r += x * x; }
        if (bank & 1 && g_found) { double polys = g_triangles * particles, area = r * 3.14159265 * particles; want[0] += polys; want[1] += area; want[3] += (k + 2) * polys + area; } if (bank & 2) Trail(want, particles, width, length);
        Row(g_self, 0, &c, &g_system, (float)particles, 77.0f); CHECK(Near(c.Polys, want[0]) && Near(c.Pixels, want[1]) && c.Two == 30 && Near(c.Render, want[3]));
        if (bank & 1) CHECK(refs ? g_count.Refs == refs - 1 && g_gone == (refs == 1) && g_deleted == (refs == 1) : g_gone == 0); else CHECK(g_count.Refs == refs);
    }
    if (g_bad) { std::printf("FAIL\n"); return 1; }
    std::printf("00b00db0_TEST PASS\n");
    return 0;
}
