// Behaviour test for CEnginePrimitiveManagerMeshBase::PreloadBumpTexture (0x00BEC470), compiled from the row itself over the shared headers:
// no bump map does nothing; a morph whose composed surface serves the map returns before the bank is read; an index past the graphic list
// does nothing; a loaded frame at or finer than the acceptable preload mipmap leaves `preloading` alone, a coarser one sets it; a frame
// whose texture is not there yet (frame data without a frame: BeginLoading, no forced load under flags 0) sets it. Raw buffers carry the
// retail layouts (CGraphicDataBank GraphicList +0x1E0, CGraphicInfo 0x2C / Frames +0x28, CGraphicInfoFrame 0x10, CFrameData 0x44);
// GetComposedTexture 0x00BEBED0, GetAcceptablePreloadMipmap 0x00BEBBE0 and CFrameData::BeginLoading 0x009FDE80 are recorders.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/be/CEnginePrimitiveManagerMeshBase_PreloadBumpTexture_00bec470.cpp"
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
static int Fail(int n) { printf("PRELOAD_BUMP_TEXTURE_TEST FAIL %d\n", n); return 1; }
static void Reset() { g_composedCalls = g_acceptableCalls = g_beginCalls = 0; g_composed = 0; g_composedMap = 0; g_acceptableFrame = 0; g_beginMip = 99; }

static unsigned g_material[16], g_morph[16], g_bank[0x200 / 4], g_infos[2][0x2C / 4], g_frames[2][4], g_data[0x44 / 4], g_frameData[8];

int main()
{
    At<void*>(g_bank, 0x1E0) = g_infos; At<void*>(g_bank, 0x1E4) = g_infos + 2;      // GraphicList begin / end
    At<void*>(g_infos[1], 0x20) = g_bank; At<void*>(g_infos[1], 0x28) = g_frames[1];  // Bank, Frames
    At<void*>(g_frames[1], 0xC) = g_infos[1];                                          // CGraphicInfoFrame::GraphicInfo
    const C3DMeshMaterial* material = (const C3DMeshMaterial*)g_material;
    CEngineInternalPrimitiveMorphInfo* morph = (CEngineInternalPrimitiveMorphInfo*)g_morph;
    const CGraphicDataBank* bank = (const CGraphicDataBank*)g_bank;
    CGraphicInfoFrame* frame = (CGraphicInfoFrame*)g_frames[1];
    CGraphicInfoFrame::CFrameData* data = (CGraphicInfoFrame::CFrameData*)g_data;
    bool preloading = false;

    Reset();                                            // no bump map
    CEnginePrimitiveManagerMeshBase::PreloadBumpTexture(material, morph, 3, preloading, bank);
    if (g_composedCalls || g_acceptableCalls || preloading) return Fail(1);

    At<long>(g_material, 0x14) = 1; Reset(); g_composed = (const CTexture*)&g_frameData;   // composed surface serves it
    CEnginePrimitiveManagerMeshBase::PreloadBumpTexture(material, morph, 3, preloading, bank);
    if (g_composedCalls != 1 || g_composedIndex != 1 || !g_composedIsBump || g_composedMap != (char*)g_morph + 0x10 || g_acceptableCalls || preloading) return Fail(2);

    At<long>(g_material, 0x14) = 5; Reset();            // past the graphic list: no frame (no morph: GetComposedTexture skipped)
    CEnginePrimitiveManagerMeshBase::PreloadBumpTexture(material, 0, 3, preloading, bank);
    if (g_composedCalls || g_acceptableCalls || preloading) return Fail(3);

    // loaded frame: Data set, its frame initialised, loaded level 2; touched frame = bank frame 0 and touched level 0 (no LRU touch)
    At<long>(g_material, 0x14) = 1;
    At<void*>(g_frames[1], 8) = data; data->Frame.FrameData = (CGraphicFrameData*)g_frameData; data->CurrentMipmapLevel = 2; data->TouchedMipmapLevel = 0;
    Reset(); g_acceptable = 2;                          // level 2 <= acceptable 2: not preloading (composed surface does not serve it)
    CEnginePrimitiveManagerMeshBase::PreloadBumpTexture(material, morph, 3, preloading, bank);
    if (g_composedCalls != 1 || g_acceptableCalls != 1 || g_acceptableMip != 3 || g_acceptableFrame != frame || g_beginCalls || preloading) return Fail(4);
    Reset(); g_acceptable = 1;                          // level 2 > acceptable 1: preloading
    CEnginePrimitiveManagerMeshBase::PreloadBumpTexture(material, 0, 3, preloading, bank);
    if (g_acceptableCalls != 1 || g_beginCalls || !preloading) return Fail(5);
    preloading = false; Reset(); g_acceptable = 5;      // finer level wanted (1 < 2): loading begun, texture still returned, 2 <= 5
    CEnginePrimitiveManagerMeshBase::PreloadBumpTexture(material, 0, 1, preloading, bank);
    if (g_beginCalls != 1 || g_beginMip != 1 || g_beginFlags != 0 || preloading) return Fail(6);
    // frame data without a frame: BeginLoading, no forced load (flags 0) -> texture missing -> preloading
    data->Frame.FrameData = 0; preloading = false; Reset(); g_acceptable = 5;
    CEnginePrimitiveManagerMeshBase::PreloadBumpTexture(material, 0, 3, preloading, bank);
    if (g_beginCalls != 1 || g_beginMip != 3 || !preloading) return Fail(7);
    if (g_unreached) return Fail(8);
    printf("PRELOAD_BUMP_TEXTURE_TEST PASS\n");
    return 0;
}
