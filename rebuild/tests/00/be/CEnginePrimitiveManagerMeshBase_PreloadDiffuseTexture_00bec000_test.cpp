// Behaviour test for CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture (0x00BEC000), compiled from the row itself over the shared headers:
// no diffuse map does nothing; without a morph only the material's own bank frame is judged (loaded at or finer than the acceptable preload
// mipmap: not preloading; coarser or not there yet: preloading); with a morph, the texture decal keyed (diffuse index, decal id) has each
// overlaid blend's frame judged the same way (an index past the graphic list skipped), then a composed surface that serves the map
// returns before the own frame is read; a decal id with no decal reads no blend. Raw buffers carry the retail layouts (C3DMeshMaterial
// DecalID +0xC / diffuse +0x10; morph TextureDecals +0 (28-byte key + decal entries), CompositeSurfaces +0x10; CEngineTextureDecal
// OverlaidBlends +8, 16-byte CCompositeBlendDesc with TextureIndex +0; CGraphicDataBank GraphicList +0x1E0, CGraphicInfo 0x2C / Frames +0x28,
// CGraphicInfoFrame 0x10, CFrameData 0x44); GetComposedTexture 0x00BEBED0, GetAcceptablePreloadMipmap 0x00BEBBE0 and CFrameData::BeginLoading
// 0x009FDE80 are recorders.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/be/CEnginePrimitiveManagerMeshBase_PreloadDiffuseTexture_00bec000.cpp"
#undef private
#undef protected

static int g_composedCalls, g_acceptableCalls, g_beginCalls;
static const CTexture* g_composed;
static long g_composedIndex;
static bool g_composedIsBump;
static unsigned long g_acceptable, g_beginMip, g_beginFlags, g_acceptableMip;
static const CGraphicInfoFrame* g_acceptableFrame;
static void* g_composedMap;

const CTexture* FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetComposedTexture(long& index,
    CVectorMap<long,CCompositeSurfaceInfo,CKeyPairCompareLess<long,CCompositeSurfaceInfo> >& map, unsigned long, bool is_bump, const CGraphicDataBank*)
{ ++g_composedCalls; g_composedIndex = index; g_composedIsBump = is_bump; g_composedMap = &map; return g_composed; }
unsigned long FABLE_FASTCALL CEnginePrimitiveManagerMeshBase::GetAcceptablePreloadMipmap(unsigned long mipmap, const CGraphicInfoFrame* frame)
{ ++g_acceptableCalls; g_acceptableMip = mipmap; g_acceptableFrame = frame; return g_acceptable; }
void CGraphicInfoFrame::CFrameData::BeginLoading(unsigned long mipmap, unsigned long flags) { ++g_beginCalls; g_beginMip = mipmap; g_beginFlags = flags; }

// Out-of-line callees the inline GetTexture / TouchFrame name but these cases never reach (no LRU touch: touched frame = bank frame, touched
// level finer; no frame-data creation: Data set; no forced load: flags 0), bound by /alternatename to counting stand-ins.
static int g_unreached;
struct Unreached {
    Unreached* Construct(const void*);
    bool Forced(unsigned long) const;
    void Remove();
    void Insert(void*, void*);
};
Unreached* Unreached::Construct(const void*) { ++g_unreached; return this; }
bool Unreached::Forced(unsigned long) const { ++g_unreached; return false; }
void Unreached::Remove() { ++g_unreached; }
void Unreached::Insert(void*, void*) { ++g_unreached; }
#pragma comment(linker, "/alternatename:??0CFrameData@CGraphicInfoFrame@@QAE@PBV1@@Z=?Construct@Unreached@@QAEPAU1@PBX@Z")
#pragma comment(linker, "/alternatename:?InternalGetFrameForcedLoading@CGraphicInfoFrame@@QBE_NK@Z=?Forced@Unreached@@QBE_NK@Z")
#pragma comment(linker, "/alternatename:?ListRemove@CResource@@QAEXXZ=?Remove@Unreached@@QAEXXZ")
#pragma comment(linker, "/alternatename:?ListInsert@CResource@@QAEXPAV1@0@Z=?Insert@Unreached@@QAEXPAX0@Z")

template<class T> static T& At(void* base, unsigned off) { return *(T*)((char*)base + off); }
static int Fail(int n) { printf("PRELOAD_DIFFUSE_TEXTURE_TEST FAIL %d\n", n); return 1; }
static void Reset() { g_composedCalls = g_acceptableCalls = g_beginCalls = 0; g_composed = 0; g_composedMap = 0; g_acceptableFrame = 0; g_beginMip = 99; }

static unsigned g_material[16], g_morph[16], g_bank[0x200 / 4], g_infos[3][0x2C / 4], g_frames[3][4], g_dataA[0x44 / 4], g_dataB[0x44 / 4],
    g_frameData[8], g_decals[2][28 / 4], g_blends[3][4];

int main()
{
    At<void*>(g_bank, 0x1E0) = g_infos; At<void*>(g_bank, 0x1E4) = g_infos + 3;      // GraphicList begin / end
    for (int k = 1; k < 3; ++k) {
        At<void*>(g_infos[k], 0x20) = g_bank; At<void*>(g_infos[k], 0x28) = g_frames[k]; At<void*>(g_frames[k], 0xC) = g_infos[k];
    }
    At<void*>(g_frames[1], 8) = g_dataA; At<void*>(g_frames[2], 8) = g_dataB;       // CGraphicInfoFrame::Data
    CGraphicInfoFrame::CFrameData* a = (CGraphicInfoFrame::CFrameData*)g_dataA;      // frame 1: loaded at level 2, no LRU touch
    a->Frame.FrameData = (CGraphicFrameData*)g_frameData; a->CurrentMipmapLevel = 2; a->TouchedMipmapLevel = 0;
    CGraphicInfoFrame::CFrameData* b = (CGraphicInfoFrame::CFrameData*)g_dataB;      // frame 2: data without a frame (texture not there)
    b->CurrentMipmapLevel = 2; b->TouchedMipmapLevel = 0;
    const C3DMeshMaterial* material = (const C3DMeshMaterial*)g_material;
    CEngineInternalPrimitiveMorphInfo* morph = (CEngineInternalPrimitiveMorphInfo*)g_morph;
    const CGraphicDataBank* bank = (const CGraphicDataBank*)g_bank;
    bool preloading = false;

    Reset();                                            // no diffuse map
    CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture(material, morph, 3, preloading, bank);
    if (g_composedCalls || g_acceptableCalls || preloading) return Fail(1);

    At<long>(g_material, 0x10) = 1; At<long>(g_material, 0xC) = 4;
    Reset(); g_acceptable = 2;                          // no morph: own frame 1, level 2 <= 2
    CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture(material, 0, 3, preloading, bank);
    if (g_composedCalls || g_acceptableCalls != 1 || g_acceptableFrame != (CGraphicInfoFrame*)g_frames[1] || g_acceptableMip != 3 || preloading) return Fail(2);
    Reset(); g_acceptable = 1;                          // level 2 > 1
    CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture(material, 0, 3, preloading, bank);
    if (g_acceptableCalls != 1 || !preloading) return Fail(3);

    preloading = false; Reset(); g_acceptable = 2; g_composed = (const CTexture*)&g_frameData;   // morph, no decals, composed serves it
    CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture(material, morph, 3, preloading, bank);
    if (g_composedCalls != 1 || g_composedIndex != 1 || g_composedIsBump || g_composedMap != (char*)g_morph + 0x10 || g_acceptableCalls || preloading) return Fail(4);

    // decal map: (1,3) then (1,4); the (1,4) decal overlays blends 7 (past the list), 1 (loaded), 1 (loaded)
    At<long>(g_decals[0], 0) = 1; At<long>(g_decals[0], 4) = 3; At<long>(g_decals[1], 0) = 1; At<long>(g_decals[1], 4) = 4;
    At<void*>(g_decals[1], 0x10) = g_blends; At<void*>(g_decals[1], 0x14) = g_blends + 3; At<void*>(g_decals[1], 0x18) = g_blends + 3;
    g_blends[0][0] = 7; g_blends[1][0] = 1; g_blends[2][0] = 1;
    At<void*>(g_morph, 0) = g_decals; At<void*>(g_morph, 4) = g_decals + 2; At<void*>(g_morph, 8) = g_decals + 2;
    Reset(); g_acceptable = 2; g_composed = (const CTexture*)&g_frameData;           // both blends fine, composed serves the map
    CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture(material, morph, 3, preloading, bank);
    if (g_acceptableCalls != 2 || g_composedCalls != 1 || preloading) return Fail(5);
    g_blends[2][0] = 2; Reset(); g_acceptable = 2;      // third blend's frame not there: preloading; composed does not serve: own frame judged
    CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture(material, morph, 3, preloading, bank);
    if (g_acceptableCalls != 3 || g_composedCalls != 1 || g_beginCalls != 1 || g_beginMip != 3 || !preloading) return Fail(6);
    At<long>(g_material, 0xC) = 9; preloading = false; Reset(); g_acceptable = 2;      // no decal for (1,9): blends not read
    CEnginePrimitiveManagerMeshBase::PreloadDiffuseTexture(material, morph, 3, preloading, bank);
    if (g_acceptableCalls != 1 || g_composedCalls != 1 || g_beginCalls || preloading) return Fail(7);
    if (g_unreached) return Fail(8);
    printf("PRELOAD_DIFFUSE_TEXTURE_TEST PASS\n");
    return 0;
}
