// Behaviour test of CVolumeTexture::Uninitialise (0x00A68060). Links the row's own object; the callees are stand-ins that record their calls.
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
    printf(ok ? "00a68060_TEST PASS\n" : "00a68060_TEST FAIL\n");
    return ok ? 0 : 1;
}
