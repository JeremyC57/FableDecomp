// CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::~CCountedPointer() -- release one counted pointer
// Leaf: ??1?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071EE70, 53 bytes. Callees: the count block's DeleteFunc (indirect), operator delete 0x00BFE9BC.
// Name: FableWin.pdb. Ego_r.pdb's member record agrees: CTCSimpleAppearanceMorph +0x0C is CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>, and the only
//   caller, the deleting destructor 0x007276D0 of that class, passes this + 0x0C (0x007276D3).
// The shared count block's RefCount drops by one; at zero its DeleteFunc runs on the block's Data and the block is
// freed. Data and then Info are cleared (the destructor's order, engine/CCountedPointer.h: retail emits one copy per T).
// Matching: `this` in ecx; DeleteFunc is __fastcall (Data in ecx); the block goes back through operator delete.
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CEngineTextureMorph.h"
#include "engine/CCountedPointer.h"
#include "engine/CTCAppearanceMorphBase.h"
template CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::~CCountedPointer();
