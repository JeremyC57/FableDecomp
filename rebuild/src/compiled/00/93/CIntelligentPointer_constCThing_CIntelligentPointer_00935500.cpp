// CIntelligentPointer<const CThing>::CIntelligentPointer<const CThingPlayerCreature>(CIntelligentPointer<const CThingPlayerCreature>&) -- converting smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??$?0$$CBVCThingPlayerCreature@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@$$CBVCThingPlayerCreature@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00935500, 37 bytes.
// Name: FableWin.pdb, the member-template constructor from a non-const source. Retail keeps ten copies of this body for CIntelligentPointer<const CThing>,
//   and the PDBs name eleven such constructors with 0x0091F990; the plain copy constructor is 0x00654D58. It stands beside CAIStateGroup_MinionFaceHero (0x00935530), as in FableWin (0x02B6BFE0 after 0x02B6BE50).
// Vtable 0x01237F1C = .?AV?$CIntelligentPointer@$$CBVCThing@@@@ (RTTI).
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#include "engine/CThingPlayerCreature.h"

template CIntelligentPointer<const CThing>::CIntelligentPointer(CIntelligentPointer<const CThingPlayerCreature>&);
