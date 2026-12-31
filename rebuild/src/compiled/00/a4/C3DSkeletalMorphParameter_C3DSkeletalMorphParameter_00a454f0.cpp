// C3DSkeletalMorphParameter::C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& positive, const C3DSkeletalMorphTarget& negative) -- create the shared target pair, copy both targets in, mark it valid and start at value 0
// Leaf: ??0C3DSkeletalMorphParameter@@QAE@ABVC3DSkeletalMorphTarget@@0@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8). Also: the local CCountedPointer members Object->Data, Block->Info are the header CCountedPointer's (same offsets).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A454F0, length 172 bytes (`ret 8`). Vtable 0x0129D490 (rtti-vtables:
// C3DSkeletalMorphParameter slot 0 = 0x00A46420). Animation/mesh layer.
// Callees: CBaseClassNonCopyable::CBaseClassNonCopyable @ 0x0099A2F0 (polymorphic root), operator new @ 0x00BFEA1A (0x24 bytes = retail CShared),
// CCharString::CCharString() @ 0x0099E4B0, CCountedPointer<CShared>::Reset(CShared*) @ 0x00A47060 (manifest names the
// CIPhysicsFacesSegmentBase instantiation), CCharString::operator= @ 0x0099EFB0, CArray<C3DSkeletalBoneMorph>::operator=
// @ 0x00A46790 (manifest "CCombatWheel::operator_assign" is propagated).
// Retail offsets: CurrentValue +0x04, SkeletalMorph +0x08, SharedData +0x0c {Object, block}; CShared = PositiveTarget
// +0x00, NegativeTarget +0x10 (each 0x10: Name + 12-byte bone-morph array), Valid +0x20.
// Shape: the bone-morph arrays use the STLport `_Vector_base` + `_STLP_alloc_proxy` model (fixes the `lea` of the
// second target before its last zero store); one `xor ebp,ebp` zero for every zero store; the counted pointer zeroes inline before the allocation; the
// target assignment is an inline memberwise operator= (Name, then BoneMorphs); CurrentValue/SkeletalMorph are body
// assignments after the copies.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_C3DSKELETALMORPH_PARAMETER_CALLS
#define FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_IMPLICIT_DTOR_ONE
#define FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_POSITIVE_NEGATIVE_CTOR_ONE
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"

class C3DSkeletalMorphParameter::CShared {   // 36 bytes
public:
    C3DSkeletalMorphTarget PositiveTarget;   // +0x00
    C3DSkeletalMorphTarget NegativeTarget;   // +0x10
    bool SignedFlag;                         // +0x20
};

C3DSkeletalMorphParameter::C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& positive,
                                                     const C3DSkeletalMorphTarget& negative)
{
    SharedData.Reset(new CShared);
    SharedData->PositiveTarget = positive;
    SharedData->NegativeTarget = negative;
    SharedData->SignedFlag = true;
    CurrentValue = 0;
    SkeletalMorph = 0;
}