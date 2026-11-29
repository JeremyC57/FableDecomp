#ifndef FABLE_ENGINE_CVOLUME_H
#define FABLE_ENGINE_CVOLUME_H
// New header (HP4, 2026-11-29; booked by HP2 Q4 / the HP2 landing's whole-set link): CVolume, from the five landed local models it
// replaces (0x00A67410 Unlock, 0x00A677D0 Lock, 0x00A67860 CopyFromMemoryAutoSwizzle, 0x00A67950 Clear, 0x00A67A20 DrawBox; the
// models were identical) and the PDB layout: Ego_r.pdb (struct_layouts_egor.tsv) CVolume, 8 bytes: the CBaseClass vptr +0,
// PD3DVolume (IDirect3DVolume9*) +4. Member spellings: Ego_r.pdb + FableWin.pdb (`?...@CVolume@@`).
// Retail opt-in FABLE_RETAIL_CVOLUME: without it the header declares nothing (the other landed CVolume rows keep their local models).
//   - Lock (0x00A677D0) is out of line in retail, and its four TU-mates (0x00A67860, 0x00A67950, 0x00A67A20, the owner itself) call it.
//     Each of them carried a same-TU STRONG copy (`// Fidelity: same-TU strong definition of 0x00A677D0`), which was the whole-set
//     LNK2005 on ?Lock@CVolume@@QAE?AVCVolumeLockedBox@@K@Z. Measured on 0x00A67950: a declaration-only Lock changes the caller
//     (NEQ 188 v 194 B: VC7.1 hoists the box's dimension loads); the same body as a noinline inline (pick-any) COMDAT keeps the caller
//     EQ and its own copy EQ at 0x00A677D0. FABLE_RETAIL_CVOLUME_LOCK_BODY gives that body; without it Lock is a declaration.
//   - FABLE_RETAIL_CVOLUME_DESC_ACCESSORS: the inline GetPixelFormat / GetWidth / GetHeight / GetDepth (FableWin.pdb QBE, each re-reads
//     the description; DrawBox 0x00A67A20 expands them). Needs engine/CPixelFormat.h (FABLE_RETAIL_CPIXELFORMAT) first.
// HP5 (2026-11-29; RHP4-4, the nine landed rows that modelled CVolume locally): the rest of the PDB member list those rows define or call.
//   All add-only opt-ins (the six landed includers define none of them). Spellings: Ego_r.pdb + FableWin.pdb unless noted.
//   - FABLE_RETAIL_CVOLUME_LIFETIME: declarations only (no body, no slot): Uninitialise(bool) 0x00A67460, InitialiseFromVolumeTexture-
//     Mipmap 0x00A67770, GetByteLength 0x00A674E0, Sizeof, and the protected ReleaseVolume 0x00A67420 (IAE in both PDB sets).
//   - FABLE_RETAIL_CVOLUME_CTORS: the user-declared ctors and assignment (a TU that defines it loses the implicit default ctor):
//     CVolume(IDirect3DVolume9*) 0x00A67DA0 (FableWin.pdb), the copy ctor 0x00A673E0 and operator= 0x00A67730 (Ego_r + FableWin;
//     operator= returns const CVolume&, ??4CVolume@@QAEABV0@ABV0@@Z).
//   - The bodies below need FABLE_RETAIL_CVOLUME_LIFETIME. FABLE_RETAIL_CVOLUME_DTOR_BODY: the destructor's body (Uninitialise(true); retail 0x009FCCF0), forceinline, for the TUs whose
//     vftable / `??_G` (0x009FCD10) expands it. Without it the destructor is a declaration (0x009FCCF0 defines it out of line).
//   - FABLE_RETAIL_CVOLUME_RELEASEVOLUME_BODY / FABLE_RETAIL_CVOLUME_SIZEOF_BODY: the inline bodies 0x00A67770 expands (ReleaseVolume:
//     null test, Release, clear; Sizeof: sizeof(CVolume), plus GetByteLength() + 4 while a volume is held). 0x00A67420 defines
//     ReleaseVolume out of line, without the opt-in.
#ifdef FABLE_RETAIL_CVOLUME
#include "rebuild_abi.h"
#include "engine/Direct3D9Types.h"
#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
#include "engine/C3DExtentsI.h"
// Direct3D: IUnknown and the _D3DRESOURCETYPE / _D3DPOOL enums from engine/Direct3DSurface9.h; the three volume structures from
// engine/Direct3DVolumeTexture9.h when the includer has its PASS30 opt-in, else the same layouts here; IDirect3DVolume9 (IUnknown,
// then its own slots: GetDesc 8, LockBox 9, UnlockBox 10), which no shared header defines yet (Direct3DVolumeTexture9.h forward-declares it).
#include "engine/Direct3DSurface9.h"
#ifdef FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#include "engine/Direct3DVolumeTexture9.h"
#else
struct _D3DVOLUME_DESC { _D3DFORMAT Format; _D3DRESOURCETYPE Type; unsigned long Usage; _D3DPOOL Pool; unsigned int Width, Height, Depth; };
struct _D3DBOX { unsigned int Left, Top, Right, Bottom, Front, Back; };
struct _D3DLOCKED_BOX { int RowPitch, SlicePitch; void* pBits; };
#endif
struct IDirect3DVolume9 : public IUnknown {
    virtual long FABLE_STDCALL GetDevice(IDirect3DDevice9**) = 0;
    virtual long FABLE_STDCALL SetPrivateData(const _GUID&, const void*, unsigned long, unsigned long) = 0;
    virtual long FABLE_STDCALL GetPrivateData(const _GUID&, void*, unsigned long*) = 0;
    virtual long FABLE_STDCALL FreePrivateData(const _GUID&) = 0;
    virtual long FABLE_STDCALL GetContainer(const _GUID&, void**) = 0;
    virtual long FABLE_STDCALL GetDesc(_D3DVOLUME_DESC*) = 0;                                  // slot 8
    virtual long FABLE_STDCALL LockBox(_D3DLOCKED_BOX*, const _D3DBOX*, unsigned long) = 0;    // slot 9
    virtual long FABLE_STDCALL UnlockBox() = 0;                                                // slot 10
};
// engine/CVolumeLockedBox.h models the class under its PASS30 opt-ins (with the inline ctors); they are switched on around the include
// only. Limit: if that header was already included without them, its guard is set and CVolumeLockedBox is undefined here (a compile
// error, never a silent change).
#ifndef FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_ENGINE_CVOLUME_H_SET_PASS30
#endif
#ifndef FABLE_RETAIL_VOLUME_LOCKED_BOX_CTORS_PASS30
#define FABLE_RETAIL_VOLUME_LOCKED_BOX_CTORS_PASS30
#define FABLE_ENGINE_CVOLUME_H_SET_CTORS
#endif
#include "engine/CVolumeLockedBox.h"                    // Ego_r layout: Dimensions, RowPitch, SlicePitch, PMem (24 bytes)
#ifdef FABLE_ENGINE_CVOLUME_H_SET_CTORS
#undef FABLE_RETAIL_VOLUME_LOCKED_BOX_CTORS_PASS30
#undef FABLE_ENGINE_CVOLUME_H_SET_CTORS
#endif
#ifdef FABLE_ENGINE_CVOLUME_H_SET_PASS30
#undef FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#undef FABLE_ENGINE_CVOLUME_H_SET_PASS30
#endif
class CRGBColour;
class C3DBoxI;
class CVolume : public CBaseClass {
public:
    IDirect3DVolume9* PD3DVolume;                                        // +0x04
    virtual ~CVolume();                                                  // slot 0
#ifdef FABLE_RETAIL_CVOLUME_CTORS
    CVolume(IDirect3DVolume9* volume);                                   // 0x00A67DA0 ??0CVolume@@QAE@PAUIDirect3DVolume9@@@Z
    CVolume(const CVolume& other);                                       // 0x00A673E0 ??0CVolume@@QAE@ABV0@@Z
    const CVolume& operator=(const CVolume& other);                      // 0x00A67730 ??4CVolume@@QAEABV0@ABV0@@Z
#endif
#ifdef FABLE_RETAIL_CVOLUME_LIFETIME
    void Uninitialise(bool flag);                                        // 0x00A67460 ?Uninitialise@CVolume@@QAEX_N@Z
    void InitialiseFromVolumeTextureMipmap(IDirect3DVolume9* volume);    // 0x00A67770
    unsigned long GetByteLength() const;                                 // 0x00A674E0 ?GetByteLength@CVolume@@QBEKXZ
    unsigned long Sizeof() const;                                        // ?Sizeof@CVolume@@QBEKXZ (inline: FABLE_RETAIL_CVOLUME_SIZEOF_BODY)
#endif
    C3DExtentsI GetDimensions() const                                    // Ego_r ?GetDimensions@CVolume@@QBE?AVC3DExtentsI@@XZ (inline here)
    {
        _D3DVOLUME_DESC desc;
        PD3DVolume->GetDesc(&desc);
        return C3DExtentsI(desc.Width, desc.Height, desc.Depth);
    }
    CVolumeLockedBox Lock(unsigned long flags);                          // 0x00A677D0 ?Lock@CVolume@@QAE?AVCVolumeLockedBox@@K@Z
    CVolumeLockedBox ReadOnlyLock(unsigned long flags) const;            // ?ReadOnlyLock@CVolume@@QBE?AVCVolumeLockedBox@@K@Z
    void Unlock() const { PD3DVolume->UnlockBox(); }                     // 0x00A67410 ?Unlock@CVolume@@QBEXXZ (inline; pick-any)
#ifdef FABLE_RETAIL_CVOLUME_DESC_ACCESSORS
    CPixelFormat GetPixelFormat() const { _D3DVOLUME_DESC desc; PD3DVolume->GetDesc(&desc); return CPixelFormat(desc.Format); }
    unsigned long GetWidth() const { _D3DVOLUME_DESC desc; PD3DVolume->GetDesc(&desc); return desc.Width; }
    unsigned long GetHeight() const { _D3DVOLUME_DESC desc; PD3DVolume->GetDesc(&desc); return desc.Height; }
    unsigned long GetDepth() const { _D3DVOLUME_DESC desc; PD3DVolume->GetDesc(&desc); return desc.Depth; }
#endif
    void CopyFromMemoryAutoSwizzle(void* data, long rowPitch, long slicePitch);   // 0x00A67860
    void Clear(const CRGBColour& colour);                                // 0x00A67950
    void DrawBox(const C3DBoxI& area, const CRGBColour& colour);         // 0x00A67A20
#ifdef FABLE_RETAIL_CVOLUME_LIFETIME
protected:
    void ReleaseVolume();                                                // 0x00A67420 ?ReleaseVolume@CVolume@@IAEXXZ
#endif
#ifdef FABLE_RETAIL_CVOLUME_HP7_DECLS   // HP7 (2026-11-29): add-only member declarations (both PDB sets), defined by no landed row
public:
    void Swizzle(class CVolumeLockedBox &);   // 0x00A67440 Ego_r.pdb / FableWin.pdb
public:
    void Unswizzle(class CVolumeLockedBox &);   // 0x00A67450 Ego_r.pdb / FableWin.pdb
#endif
};
FABLE_STATIC_ASSERT_AT(86, sizeof(C3DExtentsI) == 12);
FABLE_STATIC_ASSERT_AT(87, sizeof(CVolumeLockedBox) == 24);
FABLE_STATIC_ASSERT_AT(88, sizeof(CVolume) == 8);
#ifdef FABLE_RETAIL_CVOLUME_DTOR_BODY
#include "fable_compiler.h"                     // FABLE_FORCEINLINE
FABLE_FORCEINLINE CVolume::~CVolume()
{
    Uninitialise(1);
}
#endif
#ifdef FABLE_RETAIL_CVOLUME_RELEASEVOLUME_BODY
inline void CVolume::ReleaseVolume()
{
    if (PD3DVolume) {
        PD3DVolume->Release();
        PD3DVolume = 0;
    }
}
#endif
#ifdef FABLE_RETAIL_CVOLUME_SIZEOF_BODY
inline unsigned long CVolume::Sizeof() const
{
    unsigned long size = sizeof(CVolume);
    if (PD3DVolume)
        size += GetByteLength() + 4;
    return size;
}
#endif
#ifdef FABLE_RETAIL_CVOLUME_LOCK_BODY
// The landed owner 0x00A677D0's body, verbatim (GetDimensions, then a box from the origin to the extents, LockBox, and on success the
// locked box; otherwise a default one). noinline inline: one pick-any COMDAT per TU, never expanded (retail calls 0x00A677D0).
__declspec(noinline) inline CVolumeLockedBox CVolume::Lock(unsigned long flags)
{
    C3DExtentsI dimensions = GetDimensions();
    _D3DBOX box; box.Front = 0; box.Top = 0; box.Left = 0; box.Bottom = dimensions.Y; box.Right = dimensions.X; box.Back = dimensions.Z;
    _D3DLOCKED_BOX locked;
    if (PD3DVolume->LockBox(&locked, &box, flags) >= 0) {
        CVolumeLockedBox result; result.Dimensions = dimensions; result.RowPitch = locked.RowPitch; result.SlicePitch = locked.SlicePitch;
        result.PMem = (unsigned char*)locked.pBits; return result;
    }
    return CVolumeLockedBox();
}
#endif
#endif // FABLE_RETAIL_CVOLUME
#endif // FABLE_ENGINE_CVOLUME_H
