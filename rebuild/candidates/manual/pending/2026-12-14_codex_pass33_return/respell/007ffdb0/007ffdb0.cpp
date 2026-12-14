// Flags: /O2 /Oy /W3
// Leaf: ?RemoveAsUser@CTCGatherPointBase@@QAEXABVCThing@@@Z
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_COPY_NOINLINE
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_BASE_OBJECT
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
#include "engine/CTCGatherPointBase.h"

void CTCGatherPointBase::RemoveAsUser(const CThing& user)
{
    CIntelligentPointer<const CThing> pointer(&user);
    CIntelligentPointer<const CThing>* it = std::remove(Users.begin(), Users.end(), pointer);
    Users.erase(it);
}
