// C3DSkeletalMorphParameter::C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& target) -- CBase(), vtable, a new shared block whose positive target is a copy of `target` (unsigned), value 0, no owning morph
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00A455A0, length 141 bytes.
// Leaf: ??0C3DSkeletalMorphParameter@@QAE@ABVC3DSkeletalMorphTarget@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Callees: 0x0099A2F0 CBaseClassNonCopyable::CBaseClassNonCopyable, 0x00BFEA1A operator new(0x24), 0x0099E4B0 CCharString() (x2, the two target
// names), 0x00A47060 CCountedPointer<CShared>::Reset(CShared*), 0x0099EFB0 CCharString::operator=, 0x00A46790
// CArray<C3DSkeletalBoneMorph>::operator= (propagated label CCombatWheel::operator_assign).
// Vtable 0x0129D490 = C3DSkeletalMorphParameter (rtti-vtables.tsv).
// Layout (PDB, retail 12-byte CArray): C3DSkeletalMorphParameter {CurrentValue +4, SkeletalMorph +8, SharedData
// +0xc}; CShared (0x24) {PositiveTarget +0, NegativeTarget +0x10, SignedFlag +0x20}; C3DSkeletalMorphTarget
// (16 bytes) {Name +0, BoneMorphs +4}.
// Shape: SharedData is addressed once (`lea ebp,[edi+0Ch]`), default-constructed and Reset to the new block (the
// CShared constructor inlined: two targets, each a CCharString plus a zeroed CArray; SignedFlag left alone);
// the CArray must be the real STLport vector (_Vector_base + _STLP_alloc_proxy over an allocator temporary): with
// three plain zeroing words the second name's `lea ecx,[esi+10h]` is scheduled before the +8 store (the "24i" fix);
// the positive target is assigned through C3DSkeletalMorphTarget's inline memberwise operator= on the block read
// once, then SignedFlag, CurrentValue and SkeletalMorph are body assignments from the zero register.
#define FABLE_RETAIL_CCOUNTEDPOINTER_DELETEDATA_DECL_ONLY
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_C3DSKELETALMORPH_PARAMETER_CALLS
#define FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_IMPLICIT_DTOR_ONE
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"

class C3DSkeletalMorphParameter::CShared {   // 36 bytes
public:
    C3DSkeletalMorphTarget PositiveTarget;   // +0x00
    C3DSkeletalMorphTarget NegativeTarget;   // +0x10
    bool SignedFlag;                         // +0x20
};

C3DSkeletalMorphParameter::C3DSkeletalMorphParameter(const C3DSkeletalMorphTarget& target)
    : CBaseClassNonCopyable()
{
    SharedData.Reset(new CShared);
    SharedData->PositiveTarget = target;
    SharedData->SignedFlag = false;
    CurrentValue = 0.0f;
    SkeletalMorph = 0;
}