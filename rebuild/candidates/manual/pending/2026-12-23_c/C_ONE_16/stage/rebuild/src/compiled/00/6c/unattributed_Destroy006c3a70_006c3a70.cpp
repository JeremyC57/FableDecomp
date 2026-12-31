// CCountedPointer<C3DSkeletalMorphTarget>::DeleteData(void*) -- the deleter stored in the count block: delete the morph target (its bone morphs and its name)
// Leaf: ?DeleteData@?$CCountedPointer@VC3DSkeletalMorphTarget@@@@SIXPAX@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006C3A70, 69 bytes.
// Address taken by Reset 0x006C3AC0.
// Callees: CCharString::~CCharString 0x0099EAE0, free 0x00BFE9F9, operator delete 0x00BFEAAF.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_SKELETAL_MORPH_FILE_PASS30
#define FABLE_RETAIL_C3DSKELETALMORPHPARAMETER_CSHARED   // ~vector<C3DSkeletalBoneMorph> expanded in place
#include "fable_string.h"
#include "engine/C3DSkeletalMorph.h"
template void FABLE_FASTCALL CCountedPointer<C3DSkeletalMorphTarget>::DeleteData(void*);
