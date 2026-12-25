// COpinionPersonalityDef::COpinionPersonalityDef() -- default constructor: def base, own vtable, the attitude-enabled map, then a fresh array of five personality-trait records and "attitudes enabled by default" set
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00456F71, length 71 bytes. Callees: CParentDefClassBase::CParentDefClassBase
// @ 0x00430370, the AttitudeEnabled map constructor std::map<EOpinionAttitudeType, bool>::map @ 0x004534A6,
// operator new[] @ 0x00BFEB22 (0xB4 bytes), `vector constructor iterator' @ 0x004038C0 with
// COpinionPersonalityTraits::COpinionPersonalityTraits @ 0x0044C26D (5 x 0x24 bytes).
// Layout: the PDB COpinionPersonalityDef (92 bytes) has PersonalityTraits +0x40, AttitudeEnabledDefaultForNotNone +0x44,
// AttitudeEnabled (map) +0x48, ToleranceToBeingHit +0x58; retail is 4 bytes lower (0x3C-byte def base) and the map is
// 12 bytes. Vtable 0x01233F8C = COpinionPersonalityDef (rtti-vtables.tsv). COpinionPersonalityTraits is 0x24 bytes
// (PDB) with an out-of-line constructor and no destructor, so `new T[5]` carries no count cookie (exactly 0xB4 bytes)
// and goes through the non-EH vector constructor iterator. Shape: a size-optimised module (#pragma optimize("s", on):
// `pop ecx` after operator new); the two scalar stores follow the member constructor, so they are body assignments.
// Leaf: ??0COpinionPersonalityDef@@QAE@XZ
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_STLP_TREE_DTOR_DECL_ONLY
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_ATTITUDEMAP
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_RETAIL_SIZE
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_COPY_DECLS
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_DEF_OVERRIDES
#define FABLE_RETAIL_COPINIONPERSONALITYDEF_DTOR_DECL
#define FABLE_RETAIL_OPINION_TRAITS_CTOR
#include "engine/COpinionPersonalityDef.h"
void* __cdecl operator new[](unsigned int size);   // MSVCR71 import thunk 0x00BFEB22 (the lane <new> lacks it)
// Fidelity: scaffolding, not retail. VC7.1 writes the vector constructor iterator with the setting of the first function that uses it; this one, before the
// pragma, makes it the 48 bytes of the home 0x004038C0. Never called.
namespace {
struct CPersonalityTraitsArray { COpinionPersonalityTraits Traits[2]; CPersonalityTraitsArray(); };
CPersonalityTraitsArray::CPersonalityTraitsArray()
{
}
}
#pragma optimize("s", on)
template <> std::map<EOpinionAttitudeType, bool>::map();   // 0x004534A6

COpinionPersonalityDef::COpinionPersonalityDef()
{
    PersonalityTraits = new COpinionPersonalityTraits[5];
    AttitudeEnabledDefaultForNotNone = true;
}
