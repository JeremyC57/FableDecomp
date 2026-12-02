#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"

#include <cassert>
#include <cstdio>
CCountedPointer<CGameDefinitionManager> CGameDefinitionManager::PClass;
class Probe : public CGameDefinitionManager {
public:
    static void set(CGameDefinitionManager* p) { PClass.Data=p; }
};
int main()
{
    union Storage { double align; char data[sizeof(CGameDefinitionManager)]; } storage[8];
    for(int i=0;i<8;++i) {
        CGameDefinitionManager* p=reinterpret_cast<CGameDefinitionManager*>(&storage[i]);
        Probe::set(p);
        assert(CGameDefinitionManager::IsAllocated());
        Probe::set(0);
        assert(!CGameDefinitionManager::IsAllocated());
    }
    std::puts("0044c6b6_TEST PASS");
    return 0;
}
