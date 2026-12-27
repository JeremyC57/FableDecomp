// CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::~CCountedPointer() -- the count goes down by one; at zero the data and the count block are deleted
// Leaf: ??1?$CCountedPointer@VCMeshMorphSet@CTCAppearanceMorphBase@@@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0071EE70, 53 bytes.
// Name: FableWin.pdb and Ego_d.pdb.
// Callees: the DeleteFunc of the count block (indirect), operator delete 0x00BFE9BC.
// Pointee: the member PMeshMorphSet of CTCSimpleAppearanceMorph (class records of Ego_r.pdb and FableWin.pdb); its deleting destructor 0x007276D0 is the only caller
//   in Fable.exe.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_VT_CTCAPPEARANCEMORPHBASE
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_CONSTRUCT
#define FABLE_RETAIL_CTCAPPEARANCEMORPHBASE_MESHMORPHSET
#define FABLE_RETAIL_CENGINETEXTUREMORPHSET
#define FABLE_RETAIL_CCHARSTRING
#include "stlport/fable_map.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CArray.h"
#include "engine/CTCAppearanceMorphBase.h"
#include "engine/CCountedPointer.h"

template CCountedPointer<CTCAppearanceMorphBase::CMeshMorphSet>::~CCountedPointer();
