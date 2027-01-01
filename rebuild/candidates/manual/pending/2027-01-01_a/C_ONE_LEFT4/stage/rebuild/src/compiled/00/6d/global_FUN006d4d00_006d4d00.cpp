// CIntelligentPointer<CThingAICreature>::Get() const -- the item as its own type: CBaseIntelligentPointer::GetPItem with a cast that changes nothing
// Leaf: ?Get@?$CIntelligentPointer@VCThingAICreature@@@@QBEPAVCThingAICreature@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D4D00, 5 bytes: `jmp 0x00A01B50` (the tail call of GetPItem). Nothing calls it: the free-standing copy of an inline member.
// Class (proven): the function stands in tc_followed.obj between IS_THING_DEAD<CThingBuilding*> 0x006D4CE0 and the copy constructor 0x006D4D10 of
//   CIntelligentPointer<CThingAICreature> (RTTI of its table 0x0123E7E0). CTCFollowed holds lists of CIntelligentPointer<CThing> and
//   CIntelligentPointer<CThingAICreature> only, and CThing's two copies of this jump stand at 0x004A97C0 and 0x004A97D0.
// Member (best evidence): ?Get@, ??C (operator->) and the private ?GetPointer@ of this class are all in the PDBs and all compile to this one jump; Ego_r.pdb
//   has no free-standing copy of any of them, so the choice of Get is not proven.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_POINTEE_OPAQUE
class CThingAICreature;
#include "engine/CIntelligentPointer.h"

template CThingAICreature* CIntelligentPointer<CThingAICreature>::Get() const;
