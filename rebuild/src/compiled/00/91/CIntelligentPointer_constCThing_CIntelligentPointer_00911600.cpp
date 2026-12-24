// CIntelligentPointer<const CThing>::CIntelligentPointer<const CThingGameObject>(CIntelligentPointer<const CThingGameObject>&) -- converting smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??$?0$$CBVCThingGameObject@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@$$CBVCThingGameObject@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00911600, 37 bytes.
// Name: FableWin.pdb, the member-template constructor from a non-const source. Retail keeps ten copies of this body for CIntelligentPointer<const CThing>,
//   and the PDBs name eleven such constructors with 0x0091F990; the plain copy constructor is 0x00654D58. It stands beside CAIStateGroup_Guard::Update (0x00911630), as in FableWin (0x02B82F00 after 0x02B82DD0).
// Vtable 0x01237F1C = .?AV?$CIntelligentPointer@$$CBVCThing@@@@ (RTTI).
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#include "engine/CThingGameObject.h"

template CIntelligentPointer<const CThing>::CIntelligentPointer(CIntelligentPointer<const CThingGameObject>&);
