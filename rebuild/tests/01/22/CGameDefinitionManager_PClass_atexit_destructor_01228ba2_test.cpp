#define FABLE_RETAIL_CCOUNTEDPOINTER_RELEASEDATA_DECL_ONLY
#define FABLE_RETAIL_CDEFINITIONMANAGER
#define FABLE_RETAIL_CRESOURCELIST
#define FABLE_RETAIL_CRESOURCE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_CGAMEDEFINITIONMANAGER_SET_OWNER_PASS30
#include "fable_string.h"
#include "engine/CGameDefinitionManager.h"

#include <cstdio>
#include <cstdlib>
class PClassFixture : public CGameDefinitionManager {
public:
    static void* address() { return &PClass; }
};
static bool armed;
template<> void CCountedPointer<CGameDefinitionManager>::ReleaseData()
{
    if (armed && this==PClassFixture::address()) {
        std::puts("01228ba2_TEST PASS");
        armed=false;
    }
}
int main()
{
    if (!PClassFixture::address()) return 1;
    armed=true;
    return 0;
}
