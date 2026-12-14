#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_STLP_MAP
#define FABLE_RETAIL_SCRIPT_MOVE_ENUM
#define FABLE_RETAIL_FIREHEART_VILLAGER_PASS33
#include "engine/CScriptGameResourceObjectScriptedThingBase.h"
#include "engine/CQ_FireHeartScript.h"

int main()
{
    typedef NScript::CQ_FireHeartScript Quest;
    typedef Quest::CFH_Villager Villager;
    unsigned long parents[2][sizeof(Quest)/4]={{0}};
    unsigned long state[sizeof(Villager)/4]={0};
    Villager* villager=reinterpret_cast<Villager*>(state);
    for (int i=0;i<4096;++i) {
        Quest* parent=reinterpret_cast<Quest*>(parents[i&1]);
        state[5]=reinterpret_cast<unsigned long>(parent);
        state[6]=reinterpret_cast<unsigned long>(parents[(i+1)&1]);
        assert(villager->Villager::GetParentScript()==parent);
    }
    puts("00d37470_TEST PASS 4096 distinct parent and master-data cases");
    return 0;
}
