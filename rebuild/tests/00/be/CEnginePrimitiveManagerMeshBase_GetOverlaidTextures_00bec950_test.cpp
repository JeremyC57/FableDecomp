// Behaviour test for CEnginePrimitiveManagerMeshBase::GetOverlaidTextures (0x00BEC950), compiled from the row itself over the shared headers:
// the texture array is resized to the decal's overlaid blend count; each blend whose bank frame has its texture stores it in its slot and
// the result stays true; a frame whose texture is not there yet (frame data without a frame: BeginLoading at the level, no forced load
// under flags 0) makes the result false; a blend index past the graphic list leaves its slot as the resize filled it and the result
// alone; no blends gives an empty array and true. Raw buffers carry the retail layouts (CEngineTextureDecal OverlaidBlends +8, 16-byte
// CCompositeBlendDesc with TextureIndex +0; CGraphicDataBank GraphicList +0x1E0, CGraphicInfo 0x2C / Frames +0x28, CGraphicInfoFrame 0x10,
// CFrameData 0x44 with the frame +0x1C, CGraphicFrameData PTexture +8); CFrameData::BeginLoading 0x009FDE80 is a recorder.
#include <stdio.h>
#include <string.h>
#define private public
#define protected public
#include "../src/compiled/00/be/CEnginePrimitiveManagerMeshBase_GetOverlaidTextures_00bec950.cpp"
#undef private
#undef protected

static int g_beginCalls;
static unsigned long g_beginMip, g_beginFlags;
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

// vector<const CTexture*>::_M_fill_insert (retail keeps it out of line; the shared header declares it only): a stand-in over the STLport
// layout (start, finish, end of storage) for the end-of-array fill resize makes; main points the array at a static
// 8-slot buffer (and never destroys it).
static int g_fillOverflow;
struct FillStub { const void** Start; const void** Finish; const void** EndOfStorage; void Fill(const void** pos, unsigned n, const void* const& x); };
void FillStub::Fill(const void** pos, unsigned n, const void* const& x)
{
    if (pos != Finish || (unsigned)(EndOfStorage - Finish) < n) { ++g_fillOverflow; return; }
    for (unsigned k = 0; k < n; ++k) *Finish++ = x;
}
#pragma comment(linker, "/alternatename:?_M_fill_insert@?$vector@PBVCTexture@@V?$allocator@PBVCTexture@@@std@@@std@@QAEXPAPBVCTexture@@IABQBV3@@Z=?Fill@FillStub@@QAEXPAPBXIABQBX@Z")

template<class T> static T& At(void* base, unsigned off) { return *(T*)((char*)base + off); }
static int Fail(int n) { printf("GET_OVERLAID_TEXTURES_TEST FAIL %d\n", n); return 1; }

static unsigned g_decal[5], g_bank[0x200 / 4], g_infos[3][0x2C / 4], g_frames[3][4], g_dataA[0x44 / 4], g_dataB[0x44 / 4], g_frameData[8], g_blends[3][4];
static int g_texture;

int main()
{
    At<void*>(g_bank, 0x1E0) = g_infos; At<void*>(g_bank, 0x1E4) = g_infos + 3;
    for (int k = 1; k < 3; ++k) {
        At<void*>(g_infos[k], 0x20) = g_bank; At<void*>(g_infos[k], 0x28) = g_frames[k]; At<void*>(g_frames[k], 0xC) = g_infos[k];
    }
    At<void*>(g_frames[1], 8) = g_dataA; At<void*>(g_frames[2], 8) = g_dataB;
    At<void*>(g_frameData, 8) = &g_texture;                                            // CGraphicFrameData::PTexture
    CGraphicInfoFrame::CFrameData* a = (CGraphicInfoFrame::CFrameData*)g_dataA;      // frame 1: loaded at level 2, no LRU touch
    a->Frame.FrameData = (CGraphicFrameData*)g_frameData; a->CurrentMipmapLevel = 2; a->TouchedMipmapLevel = 0;
    CGraphicInfoFrame::CFrameData* b = (CGraphicInfoFrame::CFrameData*)g_dataB;      // frame 2: data without a frame
    b->CurrentMipmapLevel = 2; b->TouchedMipmapLevel = 0;
    const CEngineTextureDecal& decal = *(const CEngineTextureDecal*)g_decal;
    const CGraphicDataBank* bank = (const CGraphicDataBank*)g_bank;
    static const CTexture* storage[8];
    CArray<const CTexture*>& textures = *new CArray<const CTexture*>;
    At<const CTexture**>(&textures, 0) = storage; At<const CTexture**>(&textures, 4) = storage + 1; At<const CTexture**>(&textures, 8) = storage + 8;

    storage[0] = (const CTexture*)g_bank;                // one stale entry; no blends: emptied, true
    if (!CEnginePrimitiveManagerMeshBase::GetOverlaidTextures(decal, textures, 3, bank) || textures.size() != 0 || g_beginCalls) return Fail(1);

    At<void*>(g_decal, 8) = g_blends; At<void*>(g_decal, 0xC) = g_blends + 2; At<void*>(g_decal, 0x10) = g_blends + 3;
    g_blends[0][0] = 1; g_blends[1][0] = 7; g_blends[2][0] = 2;                       // loaded, past the list, (third added below)
    if (!CEnginePrimitiveManagerMeshBase::GetOverlaidTextures(decal, textures, 3, bank)) return Fail(2);
    if (textures.size() != 2 || textures[0] != (const CTexture*)&g_texture || textures[1] != 0 || g_beginCalls) return Fail(3);

    At<void*>(g_decal, 0xC) = g_blends + 3;              // frame 2's texture not there: false, loading begun at the level
    if (CEnginePrimitiveManagerMeshBase::GetOverlaidTextures(decal, textures, 4, bank)) return Fail(4);
    if (textures.size() != 3 || textures[0] != (const CTexture*)&g_texture || g_beginCalls != 1 || g_beginMip != 4 || g_beginFlags != 0) return Fail(5);
    if (g_unreached || g_fillOverflow) return Fail(6);
    printf("GET_OVERLAID_TEXTURES_TEST PASS\n");
    return 0;
}
