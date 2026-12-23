// CIntelligentPointer<const CThing>::CIntelligentPointer<const CThing>(CIntelligentPointer<const CThing>&) -- converting smart-pointer constructor: base CBaseIntelligentPointer(), this instantiation's vtable, then SetPItem
// Leaf: ??$?0$$CBVCThing@@@?$CIntelligentPointer@$$CBVCThing@@@@QAE@AAV0@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00926660, 37 bytes.
// Name: FableWin.pdb, the member-template constructor from a non-const source. Retail keeps ten copies of this body for CIntelligentPointer<const CThing>,
//   and the PDBs name eleven such constructors with 0x0091F990; the plain copy constructor is 0x00654D58. It stands among the sort helpers of CIntelligentPointer<const CThing> (0x009265C0, 0x00926690), whose copies read non-const elements: for those the template wins over the copy constructor.
// Vtable 0x01237F1C = .?AV?$CIntelligentPointer@$$CBVCThing@@@@ (RTTI).
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_CONVERT_MUTABLE
#include "engine/CThing.h"
#include "engine/CIntelligentPointer.h"

template CIntelligentPointer<const CThing>::CIntelligentPointer(CIntelligentPointer<const CThing>&);
