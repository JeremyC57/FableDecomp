// CIntelligentPointer<const CThing>::CIntelligentPointer<CThingDeadCreature>(CIntelligentPointer<CThingDeadCreature>&) -- converting smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??$?0VCThingDeadCreature@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThingDeadCreature@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00936860, 37 bytes.
// Name: FableWin.pdb, the member-template constructor from a non-const source. Retail keeps ten copies of this body for CIntelligentPointer<const CThing>,
//   and the PDBs name eleven such constructors with 0x0091F990; the plain copy constructor is 0x00654D58. It stands with the CThingDeadCreature helpers of CAIStateGroup_MinionWatchFires (0x00936750, 0x00936770, 0x00936910), as in FableWin (0x02B6F690).
// Vtable 0x01237F1C = .?AV?$CIntelligentPointer@$$CBVCThing@@@@ (RTTI).
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#include "engine/CThingDeadCreature.h"

template CIntelligentPointer<const CThing>::CIntelligentPointer(CIntelligentPointer<CThingDeadCreature>&);
