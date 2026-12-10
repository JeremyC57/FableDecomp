// behaviour test for 0x00BEBED0 CEnginePrimitiveManagerMeshBase::GetComposedTexture: an unknown index returns 0 untouched; a known index
// whose morph has one blend, or with composition disabled, is redirected to the first blend's texture index; with several blends and
// composition enabled the composition manager is asked (info, mipmap, is_bump) and on success its frame's texture is returned (the frame
// released: Uninitialise when initialised, freed on the last reference); on failure the frame is released and the index redirected.
#include <stdio.h>
#include <string.h>
#include <new>
#define private public   // the row is a private static; the test calls it directly
#include "../src/compiled/00/be/CEnginePrimitiveManagerMeshBase_GetComposedTexture_00bebed0.cpp"

namespace NEngineInternal { CEngineSurfaceCompositionManager* GPSurfaceCompositionManager; }
static unsigned char g_Manager[sizeof(CEngineSurfaceCompositionManager)];
static int g_ComposeCalls, g_Uninitialised;
static bool g_ComposeResult;
static void* g_ComposeInfo; static unsigned long g_ComposeMip; static bool g_ComposeBump;
static unsigned char* g_NextFrame;

bool CEngineSurfaceCompositionManager::GetComposedSurface(CGraphicFrame& frame, CCompositeSurfaceInfo& info, unsigned long mip, bool bump)
{
    ++g_ComposeCalls; g_ComposeInfo = &info; g_ComposeMip = mip; g_ComposeBump = bump;
    frame.FrameData = reinterpret_cast<CGraphicFrameData*>(g_NextFrame);
    return g_ComposeResult;
}
void CGraphicFrameData::Uninitialise() { ++g_Uninitialised; }

// raw retail layouts: map entry = key +0, CCompositeSurfaceInfo +4 (Cache.Data at info +4); cache Blends begin +0x28 / end +0x2C;
// CCompositeBlendDesc 16 bytes, TextureIndex +0; CGraphicFrameData ReferenceCount +0, PTexture.Data +8, PTexture.Info +0xC, flags +0x1A.
static unsigned char g_Entries[3][16];
static unsigned char g_Cache[2][0x68];
static unsigned long g_Blends[2][3][4];
static unsigned char g_Map[16];
static void Put(void* p, int off, unsigned long v) { memcpy((unsigned char*)p + off, &v, 4); }
static unsigned long Get(void* p, int off) { unsigned long v; memcpy(&v, (unsigned char*)p + off, 4); return v; }
static unsigned char* NewFrame(unsigned long refs, unsigned long texture, unsigned char flags)
{
    unsigned char* f = (unsigned char*)::operator new(0x1b); memset(f, 0, 0x1b);
    Put(f, 0, refs); Put(f, 8, texture); f[0x1a] = flags; return f;
}
typedef CVectorMap<long, CCompositeSurfaceInfo, CKeyPairCompareLess<long, CCompositeSurfaceInfo> > Map;

int main()
{
    NEngineInternal::GPSurfaceCompositionManager = reinterpret_cast<CEngineSurfaceCompositionManager*>(g_Manager);
    long keys[3] = { 5, 9, 14 };
    for (int i = 0; i < 3; ++i) { Put(g_Entries[i], 0, keys[i]); Put(g_Entries[i], 8, (unsigned long)(i < 2 ? g_Cache[i] : g_Cache[0])); }
    g_Blends[0][0][0] = 101; g_Blends[1][0][0] = 201; g_Blends[1][1][0] = 202;
    Put(g_Cache[0], 0x28, (unsigned long)&g_Blends[0][0]); Put(g_Cache[0], 0x2c, (unsigned long)&g_Blends[0][1]);   // one blend
    Put(g_Cache[1], 0x28, (unsigned long)&g_Blends[1][0]); Put(g_Cache[1], 0x2c, (unsigned long)&g_Blends[1][2]);   // two blends
    Put(g_Map, 0, (unsigned long)g_Entries[0]); Put(g_Map, 4, (unsigned long)&g_Entries[3]);
    Map& map = *reinterpret_cast<Map*>(g_Map);
    const CGraphicDataBank* bank = reinterpret_cast<const CGraphicDataBank*>(0x77);

    long index = 7;                                    // absent
    if (CEnginePrimitiveManagerMeshBase::GetComposedTexture(index, map, 3, true, bank) != 0 || index != 7 || g_ComposeCalls) return 1;
    index = 5; g_Manager[0x10d4] = 1;                  // one blend: redirected, no composition
    if (CEnginePrimitiveManagerMeshBase::GetComposedTexture(index, map, 3, true, bank) != 0 || index != 101 || g_ComposeCalls) return 2;
    index = 9; g_Manager[0x10d4] = 0;                  // two blends, composition disabled
    if (CEnginePrimitiveManagerMeshBase::GetComposedTexture(index, map, 3, true, bank) != 0 || index != 201 || g_ComposeCalls) return 3;
    index = 9; g_Manager[0x10d4] = 1; g_ComposeResult = true; g_NextFrame = NewFrame(1, 0xABCD, 0x10);
    if (CEnginePrimitiveManagerMeshBase::GetComposedTexture(index, map, 3, true, bank) != (const CTexture*)0xABCD || index != 9) return 4;
    if (g_ComposeCalls != 1 || g_ComposeInfo != g_Entries[1] + 4 || g_ComposeMip != 3 || !g_ComposeBump || g_Uninitialised != 1) return 5;
    unsigned char* kept = NewFrame(2, 0x1234, 0x10); g_NextFrame = kept; g_ComposeResult = false;
    if (CEnginePrimitiveManagerMeshBase::GetComposedTexture(index, map, 0, false, bank) != 0 || index != 201) return 6;
    if (g_ComposeCalls != 2 || g_ComposeMip != 0 || g_ComposeBump || Get(kept, 0) != 1 || g_Uninitialised != 1) return 7;
    index = 9; g_NextFrame = 0;                        // failure with no frame
    if (CEnginePrimitiveManagerMeshBase::GetComposedTexture(index, map, 1, false, bank) != 0 || index != 201 || g_ComposeCalls != 3) return 8;
    printf("COMPOSED_TEXTURE_TEST PASS\n");
    return 0;
}
