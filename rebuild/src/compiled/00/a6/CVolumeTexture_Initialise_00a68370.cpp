// CVolumeTexture::Initialise(const C3DExtentsI& extents, long no_levels, const CPixelFormat& format, unsigned long usage, EVolumePool pool, bool flag) -- create the D3D volume texture: uninitialise, round each extent up to a power of two, force one mip level, D3DXCreateVolumeTexture, then count its size
// Leaf: ?Initialise@CVolumeTexture@@QAE_NABVC3DExtentsI@@JABVCPixelFormat@@KW4EVolumePool@@_N@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A68370, 613 bytes, thiscall `ret 18h`.
// Identity: Ego_r.pdb / FableWin.pdb `?Initialise@CVolumeTexture@@QAE_NABVC3DExtentsI@@JABVCPixelFormat@@KW4EVolumePool@@_N@Z`
//   (the manifest row carries the same signature); Ego_r donor order CalcByteLength, Uninitialise, ..., CreateTexture,
//   operator=, InitialiseFromPreallocatedVolumeTexture, Initialise matches retail 0xA67FF0, 0xA68060, ..., 0xA68250,
//   0xA682A0, 0xA682E0, 0xA68370.
// Callees: CVolumeTexture::Uninitialise @ 0x00A68060, GFGetSystemManager @ 0x009A4EC0 (device = PDisplayManager->D3DDevice,
//   +0x60 / +0x58), D3DXCreateVolumeTexture @ 0x00BFEFF2, CVolumeTexture::CalcByteLength @ 0x00A67FF0 (protected),
//   CMemoryAllocator::GetAllocationSize @ 0x009F2390 (inline Sizeof()).
// Globals: format table 0x0129BA40 (36-byte Ego_r CD3DFormatInfo entries), the global allocator 0x013CAA90,
//   the volume-texture byte counter 0x013D28E0 (descriptive names, the spellings the landed siblings bind).
// Shape: CreateTexture (0x00A68250, protected, its retail body) is defined in this TU and auto-inlined (/Ob2), as in
//   retail. The three `1 << top-bit search` blocks are FableWin's GFGetNextPowerOfTwo / GFGetTopBit (both __fastcall
//   there, inline here: they need __forceinline). `C3DExtentsI size(extents);` (FableWin's user copy ctor) loads X, Y, Z
//   up front; X lands in the push-ecx slot, Y in the dead `extents` slot, Z in edi. `if (no_levels != 1) no_levels = 1;`
//   gives retail's `cmp ebx,1 ; je ; mov ebx,1`; the device is read as `PDisplayManager.Data->D3DDevice` (operator-> adds `add eax,60h`). Sizeof() (Ego_r `?Sizeof@CVolumeTexture@@QBEKXZ`) is the landed
//   InitialiseFromPreallocatedVolumeTexture's inline size body.
// Naming (NF161, 2026-11-20, q4196): the global allocator 0x013CAA90 is the protected static ?PMemoryAllocator@CMemoryAllocator@@1PAV1@A
//   (Ego_r.pdb / FableWin.pdb / Ego_d.pdb), reached through the public inline ?Get@CMemoryAllocator@@SIPAV1@XZ (FableWin.pdb / Ego_d.pdb) of
//   the shared engine/CMemoryAllocator.h; was the descriptive extern ?g_pGlobalAllocator_013caa90@@3PAVCMemoryAllocator@@A on a row-local model.
// Coordinator fix (C32W, ruling R-LNK2005-HEADER, 2026-12-11): the row defined CVolumeTexture::Initialise strongly out of line, so the includers that
//   emit the shared header body as a pick-any COMDAT (Codex pass 32 row 0x00A68690, whose header set this row now uses) gave LNK2005 in
//   the /FORCE link. The row now includes that body and makes this object emit it out of line through an anonymous-namespace
//   helper, so it emits the one pick-any COMDAT like every includer (GOTCHAS nf86 / nf88; the form of 0x008C7A70).
#define FABLE_RETAIL_SCOPED_PTR
#define FABLE_RETAIL_CPIXELFORMAT_SIGNED
#define FABLE_RETAIL_CMEMORYALLOCATOR_VARIABLESIZE
#define FABLE_RETAIL_CMEMORYALLOCATOR_GETALLOCATIONSIZE
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_CPIXELFORMAT
#define FABLE_RETAIL_CPIXELFORMAT_INIT
#define FABLE_RETAIL_CPIXELFORMAT_BYTECOLOURDEPTH_OUTOFLINE
#define FABLE_RETAIL_CTEXTURE
#define FABLE_RETAIL_CTEXTURE_LOCK
#define FABLE_RETAIL_CTEXTURE_SWIZZLE_RECT
#define FABLE_RETAIL_CTEXTURE_EXTENTS_INLINE
#define FABLE_RETAIL_CTEXTURE_SIZED
#define FABLE_RETAIL_CTEXTURE_LEVELS
#define FABLE_RETAIL_CVOLUME
#define FABLE_RETAIL_CVOLUME_LIFETIME
#define FABLE_RETAIL_CVOLUME_CTORS
#define FABLE_RETAIL_CVOLUME_HP7_DECLS
#define FABLE_RETAIL_CVOLUME_DTOR_BODY
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE
#define FABLE_RETAIL_CVOLUMETEXTURE_GETASTEXTURELIST
#define FABLE_RETAIL_CVOLUMETEXTURE_INITIALISE_SLICES
#define FABLE_RETAIL_C2DEXTENTSI_ORIGINAL_CTOR_BODIES_PASS22
#define FABLE_RETAIL_ASSERT_DEAD_ARM
#define FABLE_RETAIL_GFGETNEXTPOWEROFTWO_FORCEINLINE
#define FABLE_RETAIL_GFGETTOPBIT_FORCEINLINE
#define FABLE_RETAIL_CSYSTEMMANAGER
#define FABLE_RETAIL_CDISPLAYMANAGER
#define FABLE_RETAIL_CVOLUMETEXTURE_CREATE_BODY
#define FABLE_RETAIL_CVOLUMETEXTURE_SLICE_BODIES
#include "fable_assert.h"
#include "engine/Direct3D9Types.h"
#include "engine/C2DExtentsI.h"
#include "engine/C3DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/CSurfaceLockedRect.h"
#include "engine/CTexture.h"
#include "engine/CVolume.h"
#include "engine/CVolumeTexture.h"
#include <string.h>
#pragma intrinsic(memcpy)
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CVolumeTexture::Initialise out of line as a pick-any COMDAT (retail 0x00A68370 is
// that out-of-line copy). Internal to this TU; never called.
bool (CVolumeTexture::* ReferenceInitialise())(const C3DExtentsI&, long, const CPixelFormat&, unsigned long, EVolumePool, bool)
{
    return &CVolumeTexture::Initialise;
}
}
