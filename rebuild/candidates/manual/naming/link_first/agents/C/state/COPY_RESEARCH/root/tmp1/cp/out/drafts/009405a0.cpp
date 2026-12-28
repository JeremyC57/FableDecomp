// CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer<CVillageTaskPickCrops>(CIntelligentPointer<CVillageTaskPickCrops>&) -- converting
//   constructor: base constructor, this instance's table, then SetPItem(other's item)
// Leaf: ??$?0VCVillageTaskPickCrops@@@?$CIntelligentPointer@VCVillageTaskBase@@@@QAE@AAV?$CIntelligentPointer@VCVillageTaskPickCrops@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x009405A0, 37 bytes. Callees: CBaseIntelligentPointer() 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90;
//   table 0x0125A8A4.
// Name: FableWin.pdb has seven instances of this constructor for CVillageTaskBase, one in the object of each task's state group; this row stands
//   between functions of CVillageTaskPickCrops in retail.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGETASKPICKCROPS
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_OWNER_POINTEE CVillageTaskBase
#include "engine/CIntelligentPointer_SizeOwner.inl"
#include "engine/CVillageTaskPickCrops.h"

template CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer(CIntelligentPointer<CVillageTaskPickCrops>&);

