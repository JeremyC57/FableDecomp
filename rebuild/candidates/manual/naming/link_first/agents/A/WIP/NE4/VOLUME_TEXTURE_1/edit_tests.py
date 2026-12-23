W = lambda p, t: open(p, 'w', newline='').write(t); C = 'rebuild/tests/00/a6/CVolumeTexture_'
W(C + 'Uninitialise_00a68060_test.cpp', '''// Behaviour test of CVolumeTexture::Uninitialise (0x00A68060). Links the row's own object; the callees are stand-ins that record their calls.
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CRENDERMANAGERCORE
#define FABLE_RETAIL_CRENDERMANAGER2D
#define FABLE_RETAIL_PASS22_CORE_COMPLETE_ORIGINAL_DECLARATION
#define FABLE_RETAIL_PASS22_CORE_ORIGINAL_BUFFER_ACCESSORS
#define FABLE_RETAIL_PASS22_RENDERSTATE_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_PASS22_SHADER_ORIGINAL_METHOD_ORDER
#define FABLE_RETAIL_CVERTEXSHADER
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE_SLICES
#define FABLE_RETAIL_CVOLUMETEXTURE_UNINITIALISE
#include "engine/Direct3D9Types.h"
#include "engine/C3DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/Direct3DVolumeTexture9.h"
#include "engine/CVolumeTexture.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"
#include <stdio.h>
#include <string.h>

static long g_references, g_adds, g_managers, g_waits, g_releases, g_order;
static const void* g_wait_this; static const void* g_wait_texture; static float g_wait_time;
static void* g_release_this; static IDirect3DVolumeTexture9* g_seen;
static unsigned char g_system[0x180], g_display[0x200], g_render[0x20];

// The interface has pure slots only; the row calls slot 1 (+4) and slot 2 (+8), both stdcall with the object as argument.
static unsigned long __stdcall AddRef(void*) { ++g_adds; return ++g_references; }
static unsigned long __stdcall Release(void*) { return --g_references; }
static void* g_table[32]; static void* g_texture[1] = { g_table };

CSystemManager* __fastcall GFGetSystemManager() { ++g_managers; return (CSystemManager*)g_system; }
void CRenderManagerCore::WaitWhileResourceIsBusy(IDirect3DResource9* texture, float time)
{
    ++g_waits; g_wait_this = this; g_wait_texture = texture; g_wait_time = time; g_order = g_releases;
}
void CVolumeTexture::ReleaseTexture() { ++g_releases; g_release_this = this; g_seen = PD3DVolumeTexture; }

int main()
{
    int ok = 1;
    g_table[1] = (void*)AddRef; g_table[2] = (void*)Release;
    *(void**)(g_system + 0x60) = g_display; *(void**)(g_display + 8) = g_render;       // retail 0x00A68086 and 0x00A6808F
    unsigned char memory[sizeof(CVolumeTexture)]; memset(memory, 0, sizeof(memory));   // no constructor: the row does not touch the vptr
    CVolumeTexture* volume = (CVolumeTexture*)memory;

    volume->Uninitialise();                                                            // nothing held: nothing happens
    if (g_adds || g_managers || g_waits || g_releases) ok = 0;

    g_references = 2; volume->PD3DVolumeTexture = (IDirect3DVolumeTexture9*)g_texture; volume->ByteLength = 5; volume->PData = memory;
    volume->Uninitialise();                                                            // another user is left: no wait
    if (g_adds != 1 || g_references != 2 || g_managers || g_waits || g_releases != 1) ok = 0;
    if (g_release_this != volume || g_seen != (IDirect3DVolumeTexture9*)g_texture) ok = 0;   // the texture is still there when it is released
    if (volume->PD3DVolumeTexture || volume->ByteLength || volume->PData) ok = 0;

    g_references = 1; volume->PD3DVolumeTexture = (IDirect3DVolumeTexture9*)g_texture; volume->ByteLength = 6; volume->PData = memory;
    volume->Uninitialise();                                                            // the last user waits first
    if (g_adds != 2 || g_managers != 1 || g_waits != 1 || g_order != 1 || g_releases != 2) ok = 0;
    if (g_wait_this != g_render || g_wait_texture != g_texture || g_wait_time != 1.0f) ok = 0;
    if (volume->PD3DVolumeTexture || volume->ByteLength || volume->PData) ok = 0;
    printf(ok ? "00a68060_TEST PASS\\n" : "00a68060_TEST FAIL\\n");
    return ok ? 0 : 1;
}
''')
W(C + 'CreateTexture_00a68250_test.cpp', '''// Behaviour test of CVolumeTexture::CreateTexture (0x00A68250). Links the row's own object; the callees are stand-ins that record their arguments.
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
    printf(ok ? "00a68250_TEST PASS\\n" : "00a68250_TEST FAIL\\n");
    return ok ? 0 : 1;
}
''')
