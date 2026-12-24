// CIntelligentPointer<const CThing>::CIntelligentPointer<CThingPlayerCreature>(CIntelligentPointer<CThingPlayerCreature>&) -- converting smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??$?0VCThingPlayerCreature@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThingPlayerCreature@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00930D20, 37 bytes.
// Name: FableWin.pdb, the member-template constructor from a non-const source. Retail keeps ten copies of this body for CIntelligentPointer<const CThing>,
//   and the PDBs name eleven such constructors with 0x0091F990; the plain copy constructor is 0x00654D58. Landed 0x00932B50 and 0x009334F0 bind it so; every caller passes a CIntelligentPointer<CThingPlayerCreature>.
// Vtable 0x01237F1C = .?AV?$CIntelligentPointer@$$CBVCThing@@@@ (RTTI).
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#include "engine/CThingPlayerCreature.h"

template CIntelligentPointer<const CThing>::CIntelligentPointer(CIntelligentPointer<CThingPlayerCreature>&);
