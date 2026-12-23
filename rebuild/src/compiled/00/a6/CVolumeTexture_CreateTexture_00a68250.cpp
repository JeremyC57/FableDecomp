// CVolumeTexture::CreateTexture(size, no_levels, usage, format, pool, flag) -- makes the Direct3D volume texture; true when D3DX made it
// Leaf: ?CreateTexture@CVolumeTexture@@IAE_NABVC3DExtentsI@@JKABVCPixelFormat@@W4EVolumePool@@_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A68250, 80 bytes, `ret 18h`; the last argument is not used. Name: Ego_r.pdb and FableWin.pdb.
// Callees: GFGetSystemManager 0x009A4EC0, D3DXCreateVolumeTexture 0x00BFEFF2. The Direct3D format comes from GD3DFormats 0x0129BA40.
// Shape: the body is the shared inline one of engine/CVolumeTexture.h, which 0x00A68370 and 0x00A68690 expand; `cond ? true : false` gives `test eax,eax ; setge al`.
// Home: rule 3, shape (b) (owner, 2026-12-19): this object emits that body as a pick-any COMDAT, like the two rows above.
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
#define FABLE_RETAIL_CVOLUMETEXTURE_CREATE_BODY
#include "engine/Direct3D9Types.h"
#include "engine/C3DExtentsI.h"
#include "engine/CPixelFormat.h"
#include "engine/Direct3DVolumeTexture9.h"
#include "engine/CVolumeTexture.h"
#include "engine/CSystemManager.h"
#include "engine/CDisplayManager.h"
namespace {
// Fidelity: scaffolding, not retail: makes this object emit the shared CVolumeTexture::CreateTexture out of line as a pick-any COMDAT (retail 0x00A68250 is
// that out-of-line copy). The derived name only reaches the protected member. Internal to this TU; never called.
struct SReferenceCreateTexture : CVolumeTexture {
    static bool (CVolumeTexture::* Get())(const C3DExtentsI&, long, unsigned long, const CPixelFormat&, EVolumePool, bool);
};
bool (CVolumeTexture::* SReferenceCreateTexture::Get())(const C3DExtentsI&, long, unsigned long, const CPixelFormat&, EVolumePool, bool)
{
    return &SReferenceCreateTexture::CreateTexture;
}
}
