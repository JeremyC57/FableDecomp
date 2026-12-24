// CCountedPointer<C3DSkeletalMorphParameter::CShared>::~CCountedPointer() -- release one counted pointer
// Leaf: ??1?$CCountedPointer@VCShared@C3DSkeletalMorphParameter@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A45D20, 53 bytes. Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
//
// The shared count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is
// freed. Data and then Info are cleared (the destructor's Data-first order, engine/CCountedPointer.h: retail emits one
// ~CCountedPointer COMDAT per T). The catalog's "Release" placeholder and the earlier _Dest_val label name this body; the
// order of the two stores is the destructor's, not ReleaseData's (Info first).
// Name: FableWin.pdb. Caller: the deleting destructor of C3DSkeletalMorphParameter 0x00A46420 (slot 0 of the class table 0x0129D490) destroys the member at
//   +0x0C with it, and that member is a CCountedPointer<C3DSkeletalMorphParameter::CShared> in Ego_r.pdb.
// Matching: `this` in ecx; DeleteFunc is __fastcall (Data in ecx); the block goes back through operator delete.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_CSHARED
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"   // the pointee class; includes engine/CCountedPointer.h
template CCountedPointer<C3DSkeletalMorphParameter::CShared>::~CCountedPointer();
