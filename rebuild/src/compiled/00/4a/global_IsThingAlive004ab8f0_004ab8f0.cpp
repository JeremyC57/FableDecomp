// IS_THING_ALIVE<CIntelligentPointer<CThingAICreature> >(const CIntelligentPointer<CThingAICreature>& thing) -- true when the pointer holds a thing that is not dead
// Leaf: ??$IS_THING_ALIVE@V?$CIntelligentPointer@VCThingAICreature@@@@@@YI_NABV?$CIntelligentPointer@VCThingAICreature@@@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x004AB8F0, 36 bytes, __fastcall.
// Identity: the callers 0x0065AC83, 0x0065AD37, 0x0065C36E and 0x0065FBE1 pass the elements of CTCVillage::VillagePeople, a list<CIntelligentPointer<CThingAICreature> >.
// Callee: CBaseIntelligentPointer::GetPItem 0x00A01B50 (twice: the null test, then the dead bit at +0x91).
// Body: the shared engine/ThingAlive.h, explicitly instantiated.
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_COMPARE_NULL_INT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_IS_THING_ALIVE
#include "engine/CThingAICreature.h"
#include "engine/ThingAlive.h"
template bool FABLE_FASTCALL IS_THING_ALIVE<CIntelligentPointer<CThingAICreature> >(const CIntelligentPointer<CThingAICreature>&);
