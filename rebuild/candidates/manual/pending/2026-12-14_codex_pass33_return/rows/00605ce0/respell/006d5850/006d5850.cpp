// Leaf: ?GetFollowers@CTCFollowed@@QAEXAAV?$vector@PAVCThing@@V?$allocator@PAVCThing@@@std@@@std@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#include "engine/CThing.h"
#include "engine/CTCFollowed.h"

void CTCFollowed::GetFollowers(std::vector<CThing*>& followers)
{
    CullNullFollowers();
    for (std::list<CIntelligentPointer<CThing> >::iterator it = Followers.begin(); it != Followers.end(); ++it)
        followers.push_back((*it).Get());
}
