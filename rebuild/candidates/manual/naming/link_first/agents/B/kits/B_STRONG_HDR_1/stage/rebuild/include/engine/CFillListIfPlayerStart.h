#ifndef FABLE_ENGINE_CFILLLISTIFPLAYERSTART_H
#define FABLE_ENGINE_CFILLLISTIFPLAYERSTART_H
// Rows 0x0048D5C0 / 0x0048D0D0. Ego_r.pdb CFillListIfPlayerStart, 4 bytes: vector<CThingHolySite*>& Sites +0x0. FableWin.pdb 0x01ACFCF0
// ??0CFillListIfPlayerStart@@QAE@AAV?$vector@PAVCThingHolySite@@...@Z and 0x01AD9160 ??RCFillListIfPlayerStart@@QAEXPAVCClass@@@Z,
// both expanded in retail (the for_each over the thing manager's list<CClass*>). Needs FABLE_RETAIL_CTHINGHOLYSITE_ISPLAYERSTART.
#include "stlport/fable_containers.h"
#include "engine/CThingHolySite.h"
class CFillListIfPlayerStart {
    std::vector<CThingHolySite*>& Sites;
public:
    CFillListIfPlayerStart(std::vector<CThingHolySite*>& sites) : Sites(sites) { }
    void operator()(CClass* thing) {
        CThingHolySite* site = static_cast<CThingHolySite*>(thing);
        if (site->IsPlayerStart())
            Sites.push_back(site);
    }
};
FABLE_STATIC_ASSERT(sizeof(CFillListIfPlayerStart) == 4);
#endif
