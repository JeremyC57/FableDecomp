// Leaf: ?GetFollowingEntityList@CGameScriptInterface@@UBE_NABVCScriptThing@@AAV?$vector@VCScriptThing@@V?$allocator@VCScriptThing@@@std@@@std@@@Z
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_STATEACCESS
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CWIDESTRING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_VECTOR
#define FABLE_RETAIL_STLP_FIND_RANDOM_DISPATCH
#define FABLE_RETAIL_STLP_FIND_NOINLINE_BODY
#define FABLE_RETAIL_STLP_VECTOR_PUSHBACK_NOINLINE
#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY
#define FABLE_RETAIL_EMPTY_SCRIPT_THING_CLEANUP_PASS31
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CGameScriptInterface.h"
#include "engine/CTCFollowed.h"
#include "stlport/fable_algorithm.h"

inline CScriptThing::CScriptThing(const CScriptThing& other) : CBaseClass(other), PImp(other.PImp) {}

inline bool CScriptThing::operator==(const CScriptThing& other) const
{
    return PImp->IsEqualTo(*other.PImp);
}

bool CGameScriptInterface::GetFollowingEntityList(const CScriptThing& leader, std::vector<CScriptThing>& followers) const
{
    bool added = false;
    CThing* thing = leader.GetPThing();
    CTCFollowed* followed;
    if (thing && !thing->IsDead() && thing->GetTC(TCI_FOLLOWED, &followed)) {
        std::vector<CThing*> found;
        followed->GetFollowers(found);
        for (CThing** it = found.begin(); it != found.end(); ++it) {
            CThing* follower = *it;
            if (std::find(followers.begin(), followers.end(), follower->GetScriptThing()) == followers.end()) {
                followers.push_back(follower->GetScriptThing());
                added = true;
            }
        }
    }
    return added;
}
