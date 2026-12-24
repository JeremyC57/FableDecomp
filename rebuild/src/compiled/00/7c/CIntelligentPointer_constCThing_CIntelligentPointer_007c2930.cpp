// CIntelligentPointer<const CThing>::CIntelligentPointer<CThing>(CIntelligentPointer<CThing>&) -- converting smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??$?0VCThing@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV?$CIntelligentPointer@VCThing@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007C2930, 37 bytes.
// Name: FableWin.pdb, the member-template constructor from a non-const source. Retail keeps ten copies of this body for CIntelligentPointer<const CThing>,
//   and the PDBs name eleven such constructors with 0x0091F990; the plain copy constructor is 0x00654D58. Five landed callers (0x009552C0, 0x00955C90, 0x009663A0, 0x00983770, 0x00986830) bind it so.
// Vtable 0x01237F1C = .?AV?$CIntelligentPointer@$$CBVCThing@@@@ (RTTI).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<const CThing>::CIntelligentPointer(CIntelligentPointer<CThing>&);
