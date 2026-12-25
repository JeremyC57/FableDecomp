// CIntelligentPointer<const CThing>::CIntelligentPointer<const CThingCreatureBase>(CIntelligentPointer<const CThingCreatureBase>&) -- converting smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??$?0$$CBVCThingCreatureBase@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@$$CBVCThingCreatureBase@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00910BB0, 37 bytes.
// Name: FableWin.pdb, the member-template constructor from a non-const source. Retail keeps ten copies of this body for CIntelligentPointer<const CThing>,
//   and the PDBs name eleven such constructors with 0x0091F990; the plain copy constructor is 0x00654D58. It stands before IS_THING_DEAD<CIntelligentPointer<const CThingCreatureBase> > (0x00910BE0); FableWin has the same two side by side (0x02899CB0 / 0x02899C60).
// Vtable 0x01237F1C = .?AV?$CIntelligentPointer@$$CBVCThing@@@@ (RTTI).
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#include "engine/CThingCreatureBase.h"

template CIntelligentPointer<const CThing>::CIntelligentPointer(CIntelligentPointer<const CThingCreatureBase>&);
