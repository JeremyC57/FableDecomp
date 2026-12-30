#ifndef FABLE_ENGINE_CVOLUMETEXTURE_H
#define FABLE_ENGINE_CVOLUMETEXTURE_H
// NEW (chunk 2008, row 0x00B54890 CEngineWeatherRenderer::RenderRain). Ego_r.pdb CVolumeTexture (class, 16 bytes): a vptr (??_ECVolumeTexture@@UAEPAXI@Z,
// virtual destructor), PD3DVolumeTexture +0x04, ByteLength +0x08, PData +0x0C. RenderRain reads PD3DVolumeTexture through the inline
// AttachVolumeTextureToStage (0x00B54926 `mov eax,[eax+4]`). Members only; the methods (Ego_r.pdb ?PreLoad@ / ?Unlock@ / ...) are not declared.
#include "rebuild_abi.h"
struct IDirect3DVolumeTexture9;
#if defined(FABLE_RETAIL_CVOLUMETEXTURE_CTORS_DECL) && !defined(FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE)
// Opt-in (rows 0x00A67DD0 / 0x00A695C0, the two constructors): the RTTI base as below, ??0CVolumeTexture@@QAE@XZ and
// ??0CVolumeTexture@@QAE@ABV0@@Z declared, and the destructor's call of Uninitialise in place (expanded in the deleting destructor 0x00A69590).
#include "engine/CBaseClass.h"
class CVolumeTexture : public CBaseClass {
public:
    CVolumeTexture();                                                    // 0x00A695C0
    CVolumeTexture(const CVolumeTexture& other);                         // 0x00A67DD0
    virtual ~CVolumeTexture() { Uninitialise(); }
    void Uninitialise();                                                 // 0x00A68060
#else
#ifdef FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE
// Re-port opt-in (audit h3c2b, 2026-11-20, row 0x00A699D0 CManagedTextureData::CreateVolumeTexture): the real primary base (Fable.exe RTTI
// .?AVCVolumeTexture@@ : CBaseClass@0; the row's inline constructor calls CBaseClass() 0x0099A2D0 before the vtable 0x0129DC18 store),
// FableWin.pdb's inline default constructor ??0CVolumeTexture@@QAE@XZ (retail stores PD3DVolumeTexture = 0 and PData = 0, not
// ByteLength), Ego_r.pdb / FableWin.pdb ?Initialise@CVolumeTexture@@QAE_NABVC3DExtentsI@@JABVCPixelFormat@@KW4EVolumePool@@_N@Z
// (0x00A68370) and Ego_d.pdb's enum EVolumePool (field list 0x22D8). Same 16-byte layout.
#include "engine/CBaseClass.h"
enum EVolumePool { VOLUME_POOL_MANAGED = 1, VOLUME_POOL_SYSTEM_MEM = 2, VOLUME_POOL_DEFAULT_LOCATION = 0 };
class CVolumeTexture : public CBaseClass {
public:
    CVolumeTexture() : PD3DVolumeTexture(0), PData(0) { }
    bool Initialise(const class C3DExtentsI& extents, long no_levels, const class CPixelFormat& format, unsigned long usage, EVolumePool pool, bool flag);   // 0x00A68370
#else
class CVolumeTexture {
public:
#endif
    virtual ~CVolumeTexture();
#endif
#ifdef FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE_SLICES
    // Ego_r and FableWin lib_volume_texture.obj, retail 00A68060, 00A68690 and 00A68250.
    void Uninitialise();
    bool InitialiseSlicesFromTextureList(class CTexture* texture_list, long texture_count);
    unsigned long Sizeof() const;
protected:
    void CalcByteLength();
#ifdef FABLE_RETAIL_CVOLUMETEXTURE_UNINITIALISE
    void ReleaseTexture();                                               // 0x00A67F60, Ego_r.pdb + FableWin.pdb ?ReleaseTexture@CVolumeTexture@@IAEXXZ (NE4 opt-in, row 0x00A68060)
#endif
    bool CreateTexture(const C3DExtentsI& size, long no_levels, unsigned long usage,
                       const CPixelFormat& format, EVolumePool pool, bool flag);
public:
#endif
    IDirect3DVolumeTexture9* PD3DVolumeTexture;                          // +0x04
    long                     ByteLength;                                 // +0x08
    void*                    PData;                                      // +0x0c
#ifdef FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
    // Re-port opt-in (2026-11-19, row 0x00A68910): Ego_r.pdb / FableWin.pdb ?GetAsTextureList@CVolumeTexture@@QAEXPAVCTexture@@@Z (0x00A68910),
    // ?Lock@CVolumeTexture@@QAE?AVCVolumeLockedBox@@KK@Z (0x00A685E0), ?GetVolumeLevel@CVolumeTexture@@QBE?AVCVolume@@J@Z (0x00A67EA0), and the
    // members retail expands in that row: ?Unlock@CVolumeTexture@@QAEXK@Z, ?GetDimensions@CVolumeTexture@@QBE?AVC3DExtentsI@@K@Z,
    // ?GetPixelFormat@CVolumeTexture@@QBE?AVCPixelFormat@@XZ (Ego_r + FableWin) and ?Swizzle@ / ?Unswizzle@CVolumeTexture@@QAEXJAAVCVolumeLockedBox@@@Z
    // (FableWin.pdb / Ego_d.pdb, debug only). Declarations only: the row's TU defines the inline bodies over its own D3D interface model
    // (this header only forward-declares IDirect3DVolumeTexture9). No layout change.
    class CVolumeLockedBox Lock(unsigned long level, unsigned long flags);   // 0x00A685E0
    void Unlock(unsigned long level);
    class CVolume GetVolumeLevel(long level) const;                      // 0x00A67EA0
    void Swizzle(long level, class CVolumeLockedBox& box);
    void Unswizzle(long level, class CVolumeLockedBox& box);
    class C3DExtentsI GetDimensions(unsigned long level) const;
    class CPixelFormat GetPixelFormat() const;
    void GetAsTextureList(class CTexture* textures);                     // 0x00A68910
#endif
#ifdef FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
    long GetNoLevels() const;
    long GetLevelByteLength(long level) const;
    void SaveToDataStream(class CDataOutputStream& stream);
#ifdef FABLE_RETAIL_VOLUME_LOAD_FROM_STREAM_PASS32
    void LoadFromDataStream(class CDataInputStream& stream);
#ifdef FABLE_RETAIL_VOLUME_LOAD_EXISTING_PASS33
    // Ego_r 00BEA700, FableWin 0332D950. Uses the existing D3D resource.
    void LoadFromDataStreamToExistingVolume(class CDataInputStream& stream);
#endif
#endif
#endif
};
FABLE_STATIC_ASSERT_AT(15, sizeof(CVolumeTexture) == 0x10);
#ifdef FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#include "engine/Direct3DVolumeTexture9.h"
#include "engine/C3DExtentsI.h"
#include "engine/CPixelFormat.h"
inline long CVolumeTexture::GetNoLevels() const
{
    return PD3DVolumeTexture->GetLevelCount();
}
inline C3DExtentsI CVolumeTexture::GetDimensions(unsigned long level) const
{
    _D3DVOLUME_DESC desc;
    PD3DVolumeTexture->GetLevelDesc(level, &desc);
    return C3DExtentsI(desc.Width, desc.Height, desc.Depth);
}
inline CPixelFormat CVolumeTexture::GetPixelFormat() const
{
    _D3DVOLUME_DESC desc;
    PD3DVolumeTexture->GetLevelDesc(0, &desc);
    return CPixelFormat(desc.Format);
}
inline void CVolumeTexture::Unlock(unsigned long level)
{
    PD3DVolumeTexture->UnlockBox(level);
}
#endif
#ifdef FABLE_RETAIL_VOLUME_SAVE_LOCK_BODY_PASS30
#include "engine/CVolumeLockedBox.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
#include "engine/CRenderManager.h"
inline CVolumeLockedBox CVolumeTexture::Lock(unsigned long level, unsigned long flags)
{
    C3DExtentsI dimensions = GetDimensions(level);
    _D3DBOX box;
    box.Front = 0;
    box.Top = 0;
    box.Left = 0;
    box.Bottom = dimensions.Y;
    box.Right = dimensions.X;
    box.Back = dimensions.Z;
    CSystemManager* system = GFGetSystemManager();
    system->GetDisplayManager()->GetRenderManager().WaitWhileResourceIsBusy(PD3DVolumeTexture, 1.0f);
    _D3DLOCKED_BOX locked;
    if (PD3DVolumeTexture->LockBox(level, &locked, &box, flags) >= 0) {
        CVolumeLockedBox result;
        result.Dimensions = dimensions;
        result.RowPitch = locked.RowPitch;
        result.SlicePitch = locked.SlicePitch;
        result.PMem = (unsigned char*)locked.pBits;
        return result;
    }
    return CVolumeLockedBox();
}
#endif

#ifdef FABLE_RETAIL_CVOLUMETEXTURE_CREATE_BODY
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
extern "C" long FABLE_STDCALL D3DXCreateVolumeTexture(IDirect3DDevice9* device, UINT width, UINT height,
    UINT depth, UINT mip_levels, DWORD usage, D3DFORMAT format, D3DPOOL pool, IDirect3DVolumeTexture9** volume_texture);
inline bool CVolumeTexture::CreateTexture(const C3DExtentsI& size, long no_levels, unsigned long usage, const CPixelFormat& format,
                                         EVolumePool pool, bool)
{
    IDirect3DDevice9* device = GFGetSystemManager()->GetDisplayManager()->GetD3DDevice();
    return D3DXCreateVolumeTexture(device, size.X, size.Y, size.Z, no_levels, usage, format.GetAsD3DPixelFormat(), (D3DPOOL)pool,
                                   &PD3DVolumeTexture) >= 0 ? true : false;
}
#endif

#ifdef FABLE_RETAIL_CVOLUMETEXTURE_SLICE_BODIES
#include "engine/CMemoryAllocator.h"
#include "engine/GFGetNextPowerOfTwo.h"
extern unsigned long g_VolumeTextureMemoryBytes;

inline unsigned long CVolumeTexture::Sizeof() const
{
    unsigned long size = 0;
    if (PD3DVolumeTexture) {
        if (PData)
            size = CMemoryAllocator::Get()->GetAllocationSize(PData) + 4;
        else
            return ByteLength + 4;
    }
    return size;
}

inline bool CVolumeTexture::Initialise(const C3DExtentsI& extents, long no_levels, const CPixelFormat& format, unsigned long usage,
                                EVolumePool pool, bool flag)
{
    Uninitialise();
    C3DExtentsI size(extents);
    size.X = GFGetNextPowerOfTwo(size.X);
    size.Y = GFGetNextPowerOfTwo(size.Y);
    size.Z = GFGetNextPowerOfTwo(size.Z);
    if (no_levels != 1)
        no_levels = 1;
    if (!CreateTexture(size, no_levels, usage, format, pool, flag))
        return false;
    CalcByteLength();
    g_VolumeTextureMemoryBytes += Sizeof();
    return true;
}

inline void CVolumeTexture::Swizzle(long level, CVolumeLockedBox& box)
{
    GetVolumeLevel(level).Swizzle(box);
}
FABLE_FORCEINLINE void CVolumeTexture::Unswizzle(long level, CVolumeLockedBox& box)
{
    GetVolumeLevel(level).Unswizzle(box);
}
#endif

#endif
