// CVolumeTexture::CVolumeTexture(const CVolumeTexture& other) -- copy constructor: base, vtable, copy texture/format/levels, AddRef the shared texture
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A67DD0, length 58 bytes.
// Leaf: ??0CVolumeTexture@@QAE@ABV0@@Z
// Callees: CBaseClass::CBaseClass() @ 0x0099A2D0, COM AddRef (slot 1, +0x04). Vtable 0x0129DC18 = CVolumeTexture (rtti-vtables.tsv).
// Shape: three member copies through ecx/edx/ecx, then the OTHER's pointer is re-read for the null test (`[eax+4]`) while the
// AddRef goes through this object's copy (`[esi+4]`): `if (other.PD3DVolumeTexture) PD3DVolumeTexture->AddRef();`.
#define FABLE_RETAIL_CVOLUMETEXTURE_CTORS_DECL
#include "engine/CVolumeTexture.h"
#define FABLE_RETAIL_PASS22_D3D_TEXTURE_ORIGINAL_BASES
#define FABLE_RETAIL_VOLUME_SERIALIZATION_PASS30   // IDirect3DVolumeTexture9 in full
#include "engine/Direct3DVolumeTexture9.h"

CVolumeTexture::CVolumeTexture(const CVolumeTexture& other)
    : PD3DVolumeTexture(other.PD3DVolumeTexture), ByteLength(other.ByteLength), PData(other.PData)
{
    if (other.PD3DVolumeTexture)
        PD3DVolumeTexture->AddRef();
}
