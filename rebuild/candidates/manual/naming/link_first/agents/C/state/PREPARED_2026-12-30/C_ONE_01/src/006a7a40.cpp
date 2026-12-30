// CThingFilter_IsAnAlly::operator()(const CThing& test_thing) const -- true when the filter's thing and the tested one are allies
// Leaf: ??RCThingFilter_IsAnAlly@@QBE_NABVCThing@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006A7A40, 14 bytes, thiscall, `ret 4`: `mov edx,[esp+4] ; mov ecx,[ecx] ; call 0x0076D4F0 ; ret 4`.
// Name: Ego_r.pdb and FableWin.pdb; landed callers 0x00937420 and 0x00937690 (GetPBestThingInRoughArea with this filter).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTCENEMY_QUERIES
#include "fable_string.h"
#include "engine/CTCEnemy.h"
class CThingFilter_IsAnAlly {
public:
    const CThing& Thing;                                    // +0x00
    bool operator()(const CThing& test_thing) const;
};

bool CThingFilter_IsAnAlly::operator()(const CThing& test_thing) const
{
    return CTCEnemy::AreThingsAllies(Thing, test_thing);
}
