// CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer<CVillageTaskTorch>(CIntelligentPointer<CVillageTaskTorch>&) -- converting constructor:
//   base constructor, this instance's table, then SetPItem(other's item)
// Leaf: ??$?0VCVillageTaskTorch@@@?$CIntelligentPointer@VCVillageTaskBase@@@@QAE@AAV?$CIntelligentPointer@VCVillageTaskTorch@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x0093E870, 37 bytes. Callees: CBaseIntelligentPointer() 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90;
//   table 0x0125A8A4.
// Name: FableWin.pdb has seven instances of this constructor for CVillageTaskBase, one in the object of each task's state group; this row stands
//   between functions of CVillageTaskTorch in retail.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGETASKTORCH
#include "engine/CVillageTaskTorch.h"

#pragma optimize("s", on)
template CIntelligentPointer<CVillageTaskBase>::~CIntelligentPointer();
#pragma optimize("", on)
template CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer(CIntelligentPointer<CVillageTaskTorch>&);
