// CIntelligentPointer<CThingPlayerCreature>::CIntelligentPointer(CThingPlayerCreature* item) -- a pointer to the item
// Leaf: ??0?$CIntelligentPointer@VCThingPlayerCreature@@@@QAE@PAVCThingPlayerCreature@@@Z
// Name: all three PDBs. Retail: Fable.exe (TLC, VC7.1) @ 0x0048BD00, 32 bytes.
// The class table 0x01231C4C it stores names CIntelligentPointer<CThingPlayerCreature> in its RTTI. Callees: the base constructor 0x00A01B10, SetPItem
// 0x00A01B90.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
#include "engine/CIntelligentPointer.h"

class CThingPlayerCreature;
template CIntelligentPointer<CThingPlayerCreature>::CIntelligentPointer(CThingPlayerCreature*);
