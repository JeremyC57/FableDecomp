// CIntelligentPointer<CThingAICreature>::CIntelligentPointer(CIntelligentPointer<CThingAICreature>&) -- the constructor from a pointer that is not const: base constructor, own vtable, then the item of the source
// Leaf: ??$?0VCThingAICreature@@@?$CIntelligentPointer@VCThingAICreature@@@@QAE@AAV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D4D10, 37 bytes, thiscall, returns this, `ret 4`; no caller and no stored address in Fable.exe.
// Name: Ego_r.pdb and FableWin.pdb have this template constructor beside the copy constructor. Both give the same bytes; the copy constructor is 0x0050F410, which has callers.
//   It was named as the copy constructor before.
//   The pointer-owner switch gives the copy of the deleting destructor the size code of 0x004D6931; the constructor itself is speed code, aligned to 16.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#define FABLE_RETAIL_TRESPASSER_CREATURE_POINTER_OWNER_PASS32
#include "engine/CIntelligentPointer.h"
class CThingAICreature;
template CIntelligentPointer<CThingAICreature>::CIntelligentPointer(CIntelligentPointer<CThingAICreature>&);
