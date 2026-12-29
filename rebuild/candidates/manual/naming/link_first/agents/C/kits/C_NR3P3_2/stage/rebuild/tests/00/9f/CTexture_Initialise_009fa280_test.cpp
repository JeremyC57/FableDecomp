// Behaviour test for 0x009FA280 CTexture::Initialise(const C2DExtentsI&, long, const CPixelFormat&, unsigned long, ESurfacePool, bool, bool), linked with the row object.
// The row is called through its linker name on raw storage; what it calls is a function of the test.
#include <stdio.h>
#include <string.h>

extern "C" const long g_formats[4][9] = { { 21 }, { 22 }, { 23 }, { 24 } };      // GD3DFormats: 0x24 bytes each, the D3DFORMAT first
static int g_wrong = 0, g_releases = 0, g_creates = 0, g_calcs = 0;
static long g_result = 0, g_args[8];
static long __stdcall WrongSlot(void*) { ++g_wrong; return 0; }
static long __stdcall Release(void* self);
static void* g_texture_slots[4] = { (void*)WrongSlot, (void*)WrongSlot, (void*)Release, (void*)WrongSlot };
static void* g_old[1] = { g_texture_slots };
static void* g_made[1] = { g_texture_slots };
static long __stdcall Release(void* self) { ++g_releases; if (self != g_old) ++g_wrong; return 0; }                       // slot 2
static void* g_device_slots[24];
static void* g_device[1] = { g_device_slots };
static long __stdcall CreateTexture(void* self, long width, long height, long levels, long usage, long format, long pool, void** texture, void* shared)   // slot 23
{
    long args[7] = { width, height, levels, usage, format, pool, (long)shared };
    memcpy(g_args, args, sizeof args); ++g_creates;
    if (self != g_device || *texture != 0) ++g_wrong;                         // the old texture is out before
    if (g_result >= 0) *texture = g_made;
    return g_result;
}
static long g_display[0x60 / 4], g_system[0x64 / 4];
extern "C" void* __fastcall SystemManager() { return g_system; }
extern "C" void __fastcall CalcByteLength(unsigned long* self) { ++g_calcs; if (self[1] >> 28 != 1) ++g_wrong; }                  // after the source is set
extern "C" unsigned char __fastcall Row(void* self, void*, const long* size, long levels, const long* format, unsigned long usage, long pool, long, long);
#pragma comment(linker, "/alternatename:@Row@36=?Initialise@CTexture@@QAE_NABVC2DExtentsI@@JABVCPixelFormat@@KW4ESurfacePool@@_N3@Z")
#pragma comment(linker, "/alternatename:?GD3DFormats@@3QBVCD3DFormatInfo@@B=_g_formats")
#pragma comment(linker, "/alternatename:?CalcByteLength@CTexture@@AAEXXZ=@CalcByteLength@4")
#pragma comment(linker, "/alternatename:?GFGetSystemManager@@YIPAVCSystemManager@@XZ=@SystemManager@0")

#define CHECK(x) if (!(x)) { printf("009fa280_TEST FAIL: %s\n", #x); return 1; }

static bool Made(long width, long height, long levels, long usage, long format, long pool)
{ return g_args[0] == width && g_args[1] == height && g_args[2] == levels && g_args[3] == usage && g_args[4] == format && g_args[5] == pool && g_args[6] == 0; }

int main()
{
    for (int i = 0; i < 24; ++i) g_device_slots[i] = (void*)WrongSlot;
    g_device_slots[23] = (void*)CreateTexture;
    g_display[0x58 / 4] = (long)g_device; g_system[0x60 / 4] = (long)g_display;

    long texture[3] = { 0, 0x00012345, 0x55555555 }, format = 2;
    static const long wide[2] = { 64, 32 };
    CHECK(Row(texture, 0, wide, 3, &format, 0x10, 1, 0, 1) == 1);                                          // the number of levels is given
    CHECK(g_creates == 1 && Made(64, 32, 3, 0x10, 23, 1) && g_releases == 0 && g_calcs == 1);
    CHECK(texture[0] == (long)g_made && texture[1] == 0x10012345 && texture[2] == 0x55555555);

    texture[0] = (long)g_old; texture[1] = 0x70012345; format = 3;
    CHECK(Row(texture, 0, wide, 0, &format, 0, 2, 1, 0) == 1);                                             // no number: 64x32 32x16 16x8 8x4
    CHECK(g_creates == 2 && Made(64, 32, 4, 0, 24, 2) && g_releases == 1 && g_calcs == 2 && texture[1] == 0x10012345);
    static const long sizes[5][3] = { { 7, 7, 1 }, { 8, 8, 2 }, { 1024, 7, 1 }, { 7, 1024, 1 }, { 256, 1024, 7 } };   // both sides at least 8
    for (int n = 0; n < 5; ++n) { texture[0] = 0; Row(texture, 0, sizes[n], n ? -1 : 0, &format, 0, 0, 0, 0); CHECK(Made(sizes[n][0], sizes[n][1], sizes[n][2], 0, 24, 0)); }

    texture[0] = (long)g_old; texture[1] = 0x10012345; g_result = (long)0x8876086C; g_calcs = 0;           // the device refuses
    CHECK(Row(texture, 0, wide, 1, &format, 0, 0, 0, 0) == 0);
    CHECK(g_releases == 2 && texture[0] == 0 && texture[1] == 0x00012345 && g_calcs == 0 && g_wrong == 0);
    printf("009fa280_TEST PASS\n");
    return 0;
}
