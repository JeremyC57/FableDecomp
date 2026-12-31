import sys; sys.path.insert(0,'.')
from hd import new,hd; from ed import ed
S='w/06'
new(S,'009825f0','''// bool CAIFilter_NoOtherYellForHelp::operator()() const -- true when the world has no recent message of type 11 (another yell for help)
// Leaf: ??RCAIFilter_NoOtherYellForHelp@@UBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x009825F0, 30 bytes, slot 0 of the class table.
// Name: Ego_d.pdb; the member +0x4 is `const CWorld& World` (Ego_r.pdb), whose PMessageEventManager stands at +0x60.
// Callees: CMessageEventManager::FindMostRecentMessage<CMessageEventFilter_IsOfType> 0x004AB8B0.
#define FABLE_RETAIL_YELL_FILTER_PASS32
#define FABLE_RETAIL_CAISTATEGROUPBASE
#define FABLE_RETAIL_CAISTATEGROUPBASE_MEMBERS
#define FABLE_RETAIL_CAISTATEGROUPBASE_AIACTIONS
#define FABLE_RETAIL_CAISTATEGROUPBASE_FILTER
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER
#define FABLE_RETAIL_CWORLD_MESSAGEEVENTMANAGER_CONST
#define FABLE_RETAIL_CMESSAGEEVENTMANAGER_FINDRECENT_DECL
#include "engine/CAIFilter_NoOtherYellForHelp.h"
#include "engine/CWorld.h"
#include "engine/CMessageEventManager.h"
class CMessageEventFilter_IsOfType { public:
    long Type;
    CMessageEventFilter_IsOfType(long type) : Type(type) { }
};
bool CAIFilter_NoOtherYellForHelp::operator()() const
{
    return World.GetMessageEventManager().FindMostRecentMessage(CMessageEventFilter_IsOfType(11)) == 0;
}
''')
