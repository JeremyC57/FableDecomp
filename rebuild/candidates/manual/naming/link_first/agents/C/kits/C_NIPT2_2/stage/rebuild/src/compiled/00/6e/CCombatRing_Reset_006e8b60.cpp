// CCombatRing::Reset() -- zero the ring thickness and clear every prong's occupier pointer
// Leaf: ?Reset@CCombatRing@CDefendingCombatantInfo@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x006E8B60, 103 bytes (112 with padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer 0x00A01B10, ::SetPItem 0x00A01B90,
//          ::GetPItem 0x00A01B50, ::~CBaseIntelligentPointer 0x00A01C10; CIntelligentPointer<CThingCreatureBase> vtable 0x0123E7D8.
//
// Shape: `POccupier = 0` for every prong; the end pointer is read again in every iteration (the calls may change it).
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PRONG
#define FABLE_RETAIL_CDEFENDINGCOMBATANTINFO_PASS22_INIT
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "stlport/fable_containers.h"
#include "engine/CThing.h"
#include "engine/CThingCreatureBase.h"
#include "engine/CIntelligentPointer.h"
#define FABLE_SIZE_DELETING_DTOR_ITEM CThingCreatureBase
#include "engine/CIntelligentPointer_SizeDeletingDtor.h"   // the deleting destructor 0x004D6915 is size-mode code
#include "engine/CDefendingCombatantInfo.h"

void CDefendingCombatantInfo::CCombatRing::Reset()
{
    RingThickness = 0.0f;
    for (std::vector<CProng>::iterator prong = Prongs.begin(); prong != Prongs.end(); ++prong)
        prong->POccupier = 0;
}
