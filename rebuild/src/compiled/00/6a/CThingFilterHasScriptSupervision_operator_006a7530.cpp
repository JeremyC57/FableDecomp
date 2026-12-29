// CThingFilter_HasScriptSupervision::operator()(const CThing&) const -- true when the thing's script supervision is what the filter asks for.
// Leaf: ??RCThingFilter_HasScriptSupervision@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A7530. Name: Ego_r.pdb and FableWin.pdb; member: Ego_r.pdb.
// Name fix (agentNF6 2026-11-10): callee 0x004C7E90 is ?IsUnderScriptSupervision@CThing@@QBE_NXZ (Ego_r.pdb 0x004C9A40 / FableWin.pdb; engine/CThing.h opt-in).
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SCRIPTSUPERVISION
#include "engine/CThing.h"
class CThingFilter_HasScriptSupervision {
public:
    bool operator()(const CThing& test_thing) const;
private:
    bool CheckForActive;
};

bool CThingFilter_HasScriptSupervision::operator()(const CThing& test_thing) const
{
    return test_thing.IsUnderScriptSupervision() == CheckForActive;
}
