// C3DSkeletalMorphParameter::CShared::~CShared() -- the implicit member destruction of a morph parameter's shared targets: NegativeTarget +0x10, then PositiveTarget +0x00
// Leaf: ??1CShared@C3DSkeletalMorphParameter@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A46D90, 107 bytes, thiscall.
// Name: FableWin.pdb 0x0321F1F0 ??1CShared@C3DSkeletalMorphParameter@@QAE@XZ (.\Debug\lib_3d_skeletal_morph.obj). Callers: CCountedPointer<CShared>::DeleteData 0x00A47040 and
//   the scalar deleting destructor 0x00A46FA0. Was the stand-in ?CMiniMapDisplay_ClearPrimitiveHandles@@YIXPAVCMiniMapDisplay@@@Z.
// Layout: Ego_r.pdb CShared {PositiveTarget, NegativeTarget, SignedFlag}, retail +0x00 / +0x10 / +0x20 (the `new` of 0x24 in 0x00A454F0); C3DSkeletalMorphTarget {CCharString
//   Name +0x00, CArray<C3DSkeletalBoneMorph> BoneMorphs +0x04}; C3DSkeletalBoneMorph is 0x14 bytes with its BoneName first.
// Callees: CCharString::~CCharString 0x0099EAE0 (each bone morph's name, each target's Name), free 0x00BFEA14 (each vector's block).
// Shape: each target's destructor is inline: the element loop, `if (_M_start) free(_M_start)`, then ~CCharString of Name.
#pragma optimize("t", on)
extern "C" void __cdecl free(void* block);         // 0x00BFEA14
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_CSHARED
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"

C3DSkeletalMorphParameter::CShared::~CShared()
{
}
