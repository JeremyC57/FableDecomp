// Test for CAIStateGroupBase::GetThingManager() const (0x008FCF60): returns the brain's thing manager, i.e. the reference at
// [[this+4]+0x1C] (PBrain at +4, CAIBrain's manager at +0x1C). C32X k2 port (2026-12-12): HEAD's test called the retired
// made-up CPixelShader_CountReferences, which the respelt row no longer defines (LINK_FAIL). This test takes the declarations
// from the row's shared headers and calls the real ?GetThingManager@CAIStateGroupBase@@IBEAAVCThingManager@@XZ, so it links with
// the row object (the body follows Codex's respell test, 64 owner / brain / manager combinations; no assert, explicit checks).
#define FABLE_TEST_LINK_SUBJECT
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
#include <stdio.h>

class Probe : public CAIStateGroupBase {
public:
    using CAIStateGroupBase::GetThingManager;   // protected in the PDB (IBE)
};

int main()
{
    unsigned long owners[4][8] = {{0}}, brains[4][44] = {{0}}, managers[4] = {0};
    unsigned checks = 0;
    for (unsigned i = 0; i != 4; ++i)
        for (unsigned j = 0; j != 4; ++j)
            for (unsigned k = 0; k != 4; ++k) {
                owners[i][1] = reinterpret_cast<unsigned long>(brains[j]);
                brains[j][7] = reinterpret_cast<unsigned long>(managers + k);
                const Probe* self = reinterpret_cast<const Probe*>(owners[i]);
                if (&self->GetThingManager() != reinterpret_cast<CThingManager*>(managers + k)) {
                    printf("FAIL owner %u brain %u manager %u\n", i, j, k);
                    return 1;
                }
                ++checks;
            }
    printf("%u checks\nOK_008fcf60\n", checks);
    return 0;
}
