// Leaf: ?UpdateBrain@CThingAICreature@@IAE_NJAAVCBrainOutput@@@Z
// CThingAICreature::UpdateBrain @ 006d5a90
// if(!g_flag) return false; else tail-call sub_88bcb0(this->f1a8, a, p)

// Naming (NF481 gen): 0x01375756 ?EnableUpdateAI@NGlobalConsole@@3_NA (was ?g_updateBrainEnabled@@3EA, DATA)
namespace NGlobalConsole { extern bool EnableUpdateAI; }  /* NF481: PDB declaration (bodiless, r3) */ // [0x1375756]

#define FABLE_RETAIL_CAIBRAIN_UPDATE_ONE
#include "engine/CAIBrain.h"
class CThingAICreature { public:
    char pad[0x1a8];
    CAIBrain* Brain;                                    // +0x1a8
protected:
    bool UpdateBrain(long zone, CBrainOutput& output);
};

bool CThingAICreature::UpdateBrain(long zone, CBrainOutput& output)
{
    if (!NGlobalConsole::EnableUpdateAI)
        return false;
    return Brain->Update(zone, output);
}
