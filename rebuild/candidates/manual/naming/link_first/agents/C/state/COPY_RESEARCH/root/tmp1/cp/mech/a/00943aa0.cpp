// CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer<CVillageTaskCarryCrate>(CIntelligentPointer<CVillageTaskCarryCrate>&) -- converting
//   constructor: base constructor, this instance's table, then SetPItem(other's item)
// Leaf: ??$?0VCVillageTaskCarryCrate@@@?$CIntelligentPointer@VCVillageTaskBase@@@@QAE@AAV?$CIntelligentPointer@VCVillageTaskCarryCrate@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00943AA0, 37 bytes. Callees: CBaseIntelligentPointer() 0x00A01B10, GetPItem 0x00A01B50, SetPItem 0x00A01B90;
//   table 0x0125A8A4.
// Name: FableWin.pdb has seven instances of this constructor for CVillageTaskBase, one in the object of each task's state group; this row stands
//   between functions of CVillageTaskCarryCrate in retail.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CVILLAGETASKCARRYCRATE
#include "engine/CVillageTaskCarryCrate.h"

template CIntelligentPointer<CVillageTaskBase>::CIntelligentPointer(CIntelligentPointer<CVillageTaskCarryCrate>&);

#ifdef _MSC_VER
#pragma optimize("s", on)   // mode at the end of the file = mode of the template copies: size
#endif
