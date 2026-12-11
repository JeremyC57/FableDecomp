#ifndef FABLE_TEST_LINK_SUBJECT
#include "008fcf60.cpp"
#else
// CAIStateGroupBase::GetThingManager() const. FableWin at 0288D830 calls CAIBrain::GetThingManager at 0288D6C0.
// Leaf: ?GetThingManager@CAIStateGroupBase@@IBEAAVCThingManager@@XZ
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_GETTHINGMANAGER_PASS24
#define FABLE_RETAIL_SEEK_PERCEPTION_MANAGER_PASS32
#include "fable_string.h"
#include "engine/fable_ai_action_enums.h"
class CThingManager;
#include "engine/CAIStateGroupBase.h"
#include "engine/CAIBrain.h"

#endif
#include <assert.h>
#include <stdio.h>
class Probe: public CAIStateGroupBase {
public:
    using CAIStateGroupBase::GetThingManager;
};
int main() {
    unsigned long owners[4][8]={0}, brains[4][44]={0}, managers[4]={0};
    for(unsigned i=0;i!=4;++i) for(unsigned j=0;j!=4;++j) for(unsigned k=0;k!=4;++k) {
        owners[i][1]=reinterpret_cast<unsigned long>(brains[j]);
        brains[j][7]=reinterpret_cast<unsigned long>(managers+k);
        assert(&reinterpret_cast<Probe*>(owners[i])->GetThingManager()==reinterpret_cast<CThingManager*>(managers+k));
    }
    puts("008fcf60_TEST PASS");
}
