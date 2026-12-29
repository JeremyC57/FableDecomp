// CConfigOptionsDefaultsDef::operator=(const CConfigOptionsDefaultsDef&) -- def copy with the CDefClassBase/CParentDefClassBase chain inlined (root operator=, manager/index words, three flag bits, instantiation name, sub-def map), then the fourteen video-config defaults; returns *this
// Leaf: ??4CConfigOptionsDefaultsDef@@QAEAAV0@ABV0@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004345A0, length 192 bytes.
// Identity: the manifest label "CThingBuildingDef::operator=" is propagated. The body sits behind the
//   5-byte `jmp` thunk at 0x00434590 = slot 19 of vtable 0x0123125C = CConfigOptionsDefaultsDef
//   (rtti-vtables.tsv); PDB CConfigOptionsDefaultsDef = 14 words after a 0x40 CParentDefClassBase,
//   here at +0x3c..+0x70 (the retail parent base is 0x3c bytes).
// Callees: CDefClassBase's polymorphic root operator= @ 0x00431F60 (copies +0x04..+0x18; the manifest
//   name "CTCPhysicsBase::ConstructFromParams" is propagated) and SubDefInfoMap's 12-byte vector
//   operator= @ 0x00431F90.
// Layout: same def base chain as the landed CFrontEndDef::operator= 0x00432E60 / CEngineVideoOptionsDef
//   0x00434450 -- the retail CParentDefClassBase is byte-packed (dword at +0x25, vector at +0x29, sorted
//   flag at +0x36 are unaligned in the retail copy). The three 1-bit fields give the xor/and/xor read-modify-write byte sequence. This TU (the
//   CDefClassBase module at 0x4345xx) is speed-compiled: copies rotate through eax/ecx/edx.
// Base classes from the shared headers (2026-12-28): engine/CResource.h, CDefClassBase.h, CParentDefClassBase.h and CVectorMap.h, with the switches of the landed
//   0x004321F0 of the same unit. The class of the row itself keeps its small declaration, because the shared one leaves operator= to the compiler
//   (it is compiler-generated in the PDBs) and the function would then be inline.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_PDCB_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CRESOURCE_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

class CConfigOptionsDefaultsDef : public CParentDefClassBase { public:        // vtable 0x0123125C
    unsigned long Antialiasing;                         // +0x3c
    long  ResolutionWidth;                              // +0x40
    long  ResolutionHeight;                             // +0x44
    long  BitDepth;                                     // +0x48
    long  MinResolutionWidth;                           // +0x4c
    long  MinResolutionHeight;                          // +0x50
    float TextureDetail;                                // +0x54
    float MaxTextureDetail;                             // +0x58
    float ShadowDetail;                                 // +0x5c
    float MaxShadowDetail;                              // +0x60
    float MeshDetail;                                   // +0x64
    float MaxMeshDetail;                                // +0x68
    float EffectsDetail;                                // +0x6c
    float MaxEffectsDetail;                             // +0x70
    CConfigOptionsDefaultsDef& operator=(const CConfigOptionsDefaultsDef& other);
};

CConfigOptionsDefaultsDef& CConfigOptionsDefaultsDef::operator=(const CConfigOptionsDefaultsDef& other)
{
    CParentDefClassBase::operator=(other);
    Antialiasing = other.Antialiasing;
    ResolutionWidth = other.ResolutionWidth;
    ResolutionHeight = other.ResolutionHeight;
    BitDepth = other.BitDepth;
    MinResolutionWidth = other.MinResolutionWidth;
    MinResolutionHeight = other.MinResolutionHeight;
    TextureDetail = other.TextureDetail;
    MaxTextureDetail = other.MaxTextureDetail;
    ShadowDetail = other.ShadowDetail;
    MaxShadowDetail = other.MaxShadowDetail;
    MeshDetail = other.MeshDetail;
    MaxMeshDetail = other.MaxMeshDetail;
    EffectsDetail = other.EffectsDetail;
    MaxEffectsDetail = other.MaxEffectsDetail;
    return *this;
}
