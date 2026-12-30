// CThingManager::GetPThingWithUID(unsigned __int64 uid) @ 0x0051ed80 -- the thing mapped to `uid`, or 0
// Leaf: ?GetPThingWithUID@CThingManager@@QAEPAVCThing@@_K@Z
#define FABLE_RETAIL_STLP_TREE_MFIND_DECL
#include "stlport/fable_map.h"
class CThing;

class CThingManager { public:
    char pad[0x58];
    std::map<unsigned __int64, CThing*> UIDToThingMap;      // +0x58, _M_find 0x00527D80
    CThing* GetPThingWithUID(unsigned __int64 uid);
};

CThing* CThingManager::GetPThingWithUID(unsigned __int64 uid)
{
    std::map<unsigned __int64, CThing*>::iterator it = UIDToThingMap.find(uid);
    if (it != UIDToThingMap.end())
        return it->second;
    return 0;
}
