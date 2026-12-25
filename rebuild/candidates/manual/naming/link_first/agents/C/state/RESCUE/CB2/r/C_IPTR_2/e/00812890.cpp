#define FABLE_RETAIL_BASE_OBJECT
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CCOUNTEDPOINTER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#include "stlport/fable_containers.h"
// CGroupMemberData::CGroupMemberData(const CThingAICreature*, bool isActive, unsigned long joinedFrame, unsigned long deactivatedFrame) -- constructor: CIntelligentPointer<const CThingAICreature> PMember at +0 built from the pointer, then IsActive +8, JoinedFrame +0xc, DeactivatedFrame +0x10
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00812890, length 53 bytes.
// Callees: CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10, CBaseIntelligentPointer::SetPItem @ 0x00A01B90.
// The manifest label (CActiveDialogueInfo) is propagated; the layout written (intelligent pointer
// at +0, bool at +8, two ulongs at +0xc/+0x10, 0x14 bytes, ret 0x10) is the PDB's CGroupMemberData
// {PMember, IsActive, JoinedFrame, DeactivatedFrame}. The vtable stored at +0 (0x01264BAC) is
// CIntelligentPointer<const CThingAICreature>'s own, so the pointer is a MEMBER at +0 and the class itself is not
// polymorphic. CIntelligentPointer<const CThingAICreature>(p) is the inlined family-44 shape: base ctor, vtable, SetPItem(p).
class CBaseObject;

#include "engine/CIntelligentPointer.h"
#include "engine/CThingAICreature.h"
class CThingAICreature;


class CGroupMemberData { public:
    CIntelligentPointer<const CThingAICreature> PMember;                                 // +0x00 CIntelligentPointer<const CThingAICreature>
    bool                IsActive;                                // +0x08
    unsigned long       JoinedFrame;                             // +0x0c
    unsigned long       DeactivatedFrame;                        // +0x10
    CGroupMemberData(const CThingAICreature* member, bool isActive, unsigned long joinedFrame, unsigned long deactivatedFrame);
};

CGroupMemberData::CGroupMemberData(const CThingAICreature* member, bool isActive, unsigned long joinedFrame, unsigned long deactivatedFrame)
    : PMember(member)
    , IsActive(isActive)
    , JoinedFrame(joinedFrame)
    , DeactivatedFrame(deactivatedFrame)
{
}