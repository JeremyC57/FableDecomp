// CAIStateGroupWithBuilding_0091c080::Cleanup() -- clear two flags, then drop the building pointer at +0x68.
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0091C080, length 74 bytes (+ int3 padding).
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer() @ 0x00A01B10, SetPItem @ 0x00A01B90, GetPItem
// @ 0x00A01B50, ~CBaseIntelligentPointer @ 0x00A01C10 -- all on the 8-byte frame temporary (vtable 0x0123E7D8).
//
// Shape: the two byte flags at +0x58 / +0x59 are cleared first (scheduled between the temporary's address
// formation and its constructor call), then `PBuilding = 0` goes through a converting CIntelligentPointer<CThingCreatureBase>
// temporary (base constructor, vtable store, SetPItem(0)), the inline `SetPItem(other.GetPItem())` assignment
// and the temporary's destructor. The manifest label "CAIStateGroup_MinionPutOutFires::Cleanup" is
// propagated (that class is 28 bytes, pointer at +0x14); the owner is modelled locally and named descriptively.
#define FABLE_RETAIL_TARGET_CREATURE_POINTER_OWNER_PASS32
#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CDEFPOINTER
class CThing;

class CBaseObject;
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER_ASSIGN
#include "engine/CIntelligentPointer.h"
#include "engine/CThingCreatureBase.h"
class CThingCreatureBase;


struct CAIStateGroupWithBuilding_0091c080 {
    unsigned char _pad[0x58];                   // vtable, CAIStateGroupBase members, earlier state
    bool m_flag58;                              // +0x58
    bool m_flag59;                              // +0x59
    unsigned char _pad5a[0xe];
    CIntelligentPointer<CThingCreatureBase> PBuilding;              // +0x68
    void Cleanup();
};

void CAIStateGroupWithBuilding_0091c080::Cleanup()
{
    m_flag58 = false;
    m_flag59 = false;
    PBuilding = 0;
}