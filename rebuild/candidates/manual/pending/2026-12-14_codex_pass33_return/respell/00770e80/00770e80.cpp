// Flags: /O2 /Oy /W3
// Leaf: ?FrameUpdate@CTCSolidToThing@@UAEXXZ
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_VECTOR_ERASE_RANGE_OUTOFLINE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CTCSOLIDTOTHING
#define FABLE_RETAIL_CTCSOLIDTOTHING_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CTCSOLIDTOTHING_FRAME_PASS33
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCTARGETINGPLAYER_UPDATE_LIST
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN_DIRECT
#include "fable_compiler.h"
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "engine/CIntelligentPointer.h"
#include "stlport/targeting_algorithms.h"
class CThing;
#include "engine/CThing.h"
#include "engine/CWorld.h"
#include "engine/CTCSolidToThing.h"

void CTCSolidToThing::FrameUpdate()
{
    CWorld& world = GetWorld();
    unsigned __int64 uid = ParentThing->GetUniqueID();
    if ((uid + world.GetFrame()) % 75 == 0 && !NotSolidToThings.empty()) {
        NotSolidToThings.erase(std::remove(NotSolidToThings.begin(), NotSolidToThings.end(),
                                           CIntelligentPointer<const CThing>(0)),
                               NotSolidToThings.end());
    }
}
