// Behaviour test of CVolumeTexture::CreateTexture (0x00A68250). Links the row's own object; the callees are stand-ins that record their arguments.
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE_SLICES
#include "engine/Direct3D9Types.h"
#include "engine/C3DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/Direct3DVolumeTexture9.h"
#include "engine/CVolumeTexture.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include <stdio.h>
#include <string.h>

static unsigned char g_system[0x180], g_display[0x200], g_device[4], g_texture[4];
static const void* g_seen_device; static unsigned long g_seen[7]; static long g_result; static int g_calls;
const CD3DFormatInfo GD3DFormats[3] = { { (_D3DFORMAT)21 }, { (_D3DFORMAT)22 }, { (_D3DFORMAT)50 } };

CSystemManager* __fastcall GFGetSystemManager() { return (CSystemManager*)g_system; }
extern "C" long __stdcall D3DXCreateVolumeTexture(IDirect3DDevice9* device, UINT width, UINT height, UINT depth, UINT mip_levels, DWORD usage,
    D3DFORMAT format, D3DPOOL pool, IDirect3DVolumeTexture9** volume_texture)
{
    ++g_calls; g_seen_device = device; g_seen[0] = width; g_seen[1] = height; g_seen[2] = depth; g_seen[3] = mip_levels;
    g_seen[4] = usage; g_seen[5] = format; g_seen[6] = pool;
    if (g_result >= 0) *volume_texture = (IDirect3DVolumeTexture9*)g_texture;
    return g_result;
}
struct STest : CVolumeTexture {                                                        // reaches the protected member
    static bool Create(CVolumeTexture* volume, const C3DExtentsI& size, long levels, unsigned long usage, const CPixelFormat& format, EVolumePool pool)
    {
        return ((STest*)volume)->CreateTexture(size, levels, usage, format, pool, true);
    }
};

int main()
{
    int ok = 1;
    *(void**)(g_system + 0x60) = g_display; *(void**)(g_display + 0x58) = g_device;    // retail 0x00A68258 and 0x00A6825B
    unsigned char memory[sizeof(CVolumeTexture)]; memset(memory, 0, sizeof(memory));   // no constructor: the row does not touch the vptr
    CVolumeTexture* volume = (CVolumeTexture*)memory;
    long extents[3] = { 8, 16, 32 }; long format = 2;                                  // X, Y, Z; the index into GD3DFormats
    const C3DExtentsI& size = *(const C3DExtentsI*)extents; const CPixelFormat& pixels = *(const CPixelFormat*)&format;

    static const unsigned long expected[7] = { 8, 16, 32, 3, 0x200, 50, 2 };
    if (!STest::Create(volume, size, 3, 0x200, pixels, VOLUME_POOL_SYSTEM_MEM)) ok = 0;
    if (g_calls != 1 || g_seen_device != g_device || memcmp(g_seen, expected, sizeof(expected))) ok = 0;
    if (volume->PD3DVolumeTexture != (IDirect3DVolumeTexture9*)g_texture || volume->ByteLength || volume->PData) ok = 0;

    g_result = 1; volume->PD3DVolumeTexture = 0;                                       // a positive result counts as success
    if (!STest::Create(volume, size, 1, 0, pixels, VOLUME_POOL_MANAGED) || !volume->PD3DVolumeTexture) ok = 0;
    g_result = -5; volume->PD3DVolumeTexture = 0;
    if (STest::Create(volume, size, 1, 0, pixels, VOLUME_POOL_MANAGED) || volume->PD3DVolumeTexture) ok = 0;
    printf(ok ? "00a68250_TEST PASS\n" : "00a68250_TEST FAIL\n");
    return ok ? 0 : 1;
}
