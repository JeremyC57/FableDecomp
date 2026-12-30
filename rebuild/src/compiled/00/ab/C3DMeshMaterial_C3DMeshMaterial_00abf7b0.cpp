// C3DMeshMaterial::C3DMeshMaterial() -- CBaseClass base, this class's vtable, MaterialIndex -1, default Name, every id/index/flag zero, four false flags, null Filenames
// Leaf: ??0C3DMeshMaterial@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00ABF7B0, 71 bytes.
// Callees: 0x0099A2D0 CBaseClass::CBaseClass, 0x0099E4B0 CCharString::CCharString()
// Layout: engine/C3DMeshMaterial.h (sizeof 0x30): the intrusive Filenames pointer at +0x2c is
// CIVCountedPointer<CFilenames> (null by its default constructor).
#include "rebuild_abi.h"
#include "fable_compiler.h"
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CIVCOUNTEDPOINTER
// Inline-budget: FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30 -- ~CIVCountedPointer forced inline; without it 0x00ABFAA0 is 54 bytes with a call.
#define FABLE_RETAIL_PROJECTILE_COUNTED_DTOR_PASS30         // ~CIVCountedPointer forced inline: expanded at 0x00ABFAA9, else a call
#define FABLE_RETAIL_C3DMESHMATERIAL_CTOR
#include "engine/C3DMeshMaterial.h"

C3DMeshMaterial::C3DMeshMaterial()
    : MaterialIndex(-1), DecalID(0), DiffuseMapBankIndex(0), BumpMapBankIndex(0), ReflectionMapBankIndex(0),
      IlluminationMapBankIndex(0), MapFlags(0), SelfIllumination(0),
      TwoSided(false), Transparent(false), BooleanAlpha(false), DegenerateTriangles(false), Filenames()
{
}
