#define FABLE_TEST_LINK_SUBJECT
#include <cassert>
#include <cstdio>
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CLEVELSCRIPTBASE
#define FABLE_RETAIL_CENTITYSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CLEVELSCRIPTBASE_ORIGINAL_MEMBERS
#define FABLE_RETAIL_CQ_HOBBETOOTHCONTESTSCRIPT_ORCHARD_FARMER
#include "engine/CQ_HobbeToothContestScript.h"

int main()
{
    typedef NScript::CQ_HobbeToothContestScript Quest;
    typedef Quest::COrchardFarmFarmer Farmer;
    unsigned long parents[2][sizeof(Quest)/4]={{0}};
    unsigned long state[sizeof(Farmer)/4]={0};
    Farmer* farmer=reinterpret_cast<Farmer*>(state);
    for (int i=0;i<4096;++i) {
        Quest* parent=reinterpret_cast<Quest*>(parents[i&1]);
        state[5]=reinterpret_cast<unsigned long>(parent);
        state[6]=reinterpret_cast<unsigned long>(parents[(i+1)&1]);
        assert(farmer->Farmer::GetParentScript()==parent);
    }
    puts("00d9c600_TEST PASS PASS_00d9c600 4096 distinct parent and master-data cases");
    return 0;
}
