// C3DMeshMaterial::C3DMeshMaterial() -- CBaseClass base, this class's vtable, MaterialIndex -1, default Name, every id/index/flag zero, four false flags, null Filenames
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABF7B0, length 80 bytes.
// Callees: 0x0099A2D0 CBaseClass::CBaseClass, 0x0099E4B0 CCharString::CCharString()
// Layout from the PDB (sizeof 0x30, no engine header generated): the intrusive Filenames pointer at +0x2c is
// CIVCountedPointer<CFilenames> (null by its default constructor).
//
#include "rebuild_abi.h"
#include "fable_compiler.h"

class CCharString { public:
    CCharString();                                      // 0x0099E4B0 default
    ~CCharString();                                     // 0x0099EAE0
    void* m_pStringData;                                // CCharStringData*
};

#include "engine/CBaseClass.h"                         // CBaseClass() 0x0099A2D0, ~CBaseClass 0x0099A2E0 (slot 0), implicit copy
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
// Inline-budget: FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30 -- ~CIVCountedPointer forced inline; without it 0x00ABFAA0 is 54 bytes with a call.
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30         // ~CIVCountedPointer forced inline: expanded at 0x00ABFAA9, else a call
#include "engine/CIVCountedPointer.h"
class C3DMeshMaterial : public CBaseClass { public:
    long                   MaterialIndex;            // +0x04
    CCharString            Name;                     // +0x08
    long                   DecalID;                  // +0x0c
    unsigned long          DiffuseMapBankIndex;      // +0x10
    unsigned long          BumpMapBankIndex;         // +0x14
    unsigned long          ReflectionMapBankIndex;   // +0x18
    unsigned long          IlluminationMapBankIndex; // +0x1c
    unsigned long          MapFlags;                 // +0x20
    unsigned long          SelfIllumination;         // +0x24
    bool                   TwoSided;                 // +0x28
    bool                   Transparent;              // +0x29
    bool                   BooleanAlpha;             // +0x2a
    bool                   DegenerateTriangles;      // +0x2b
    class CFilenames;
    CIVCountedPointer<CFilenames> Filenames;         // +0x2c   sizeof == 0x30
    C3DMeshMaterial();
    // Inline-budget: FABLE_FORCEINLINE -- the deleting destructor 0x00ABFAA0 has this destructor expanded (without it: 30 bytes, a call of
    // ??1C3DMeshMaterial), with the release of Filenames in place.
    FABLE_FORCEINLINE virtual ~C3DMeshMaterial() { }
};
FABLE_STATIC_ASSERT(sizeof(C3DMeshMaterial) == 0x30);
C3DMeshMaterial::C3DMeshMaterial()
    : MaterialIndex(-1), DecalID(0), DiffuseMapBankIndex(0), BumpMapBankIndex(0), ReflectionMapBankIndex(0),
      IlluminationMapBankIndex(0), MapFlags(0), SelfIllumination(0),
      TwoSided(false), Transparent(false), BooleanAlpha(false), DegenerateTriangles(false), Filenames()
{
}