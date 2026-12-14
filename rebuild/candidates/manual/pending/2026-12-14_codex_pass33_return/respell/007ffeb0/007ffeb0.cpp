// Flags: /O2 /Oy /W3
// Leaf: ?AddAsUser@CTCGatherPointBase@@QAE_NABVCThing@@@Z
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_OUTOFLINE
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

bool CTCGatherPointBase::AddAsUser(const CThing& user)
{
    typedef CIntelligentPointer<const CThing> User;
    User* it = std::find(Users.begin(), Users.end(), User(&user));
    if (it == Users.end()) {
        if (Users.size() <= static_cast<unsigned long>(MaxOccupation))
            Users.push_back(User(&user));
        else
            return false;
    }
    return true;
}
