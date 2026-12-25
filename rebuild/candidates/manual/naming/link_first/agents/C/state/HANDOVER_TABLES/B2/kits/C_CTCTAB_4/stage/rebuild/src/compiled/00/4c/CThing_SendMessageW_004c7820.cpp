// CThing::SendMessageW(const NTCMessages::CMessageBase& message) -- forbid adding components, pass a message to every live thing component, then permit adding components again
// Leaf: ?SendMessageW@CThing@@QAEXABVCMessageBase@NTCMessages@@@Z
// Name: Ego_r.pdb and FableWin.pdb (was ?SendMessageW@CThing@@QAEXPAUCMessage@@@Z). The `W` is the windows.h SendMessage macro baked into the original name.
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C7820, 73 bytes. Callees: CTCBase virtual slot 27 (+0x6c, HandleMessage) on each component not marked ToBeRemoved.
// Shape: AddingTCsPermitted is bit 6 of the +0x93 flag byte (`and cl,0BFh` store, `or byte ptr [..],40h` restore);
// Components {type, component} pairs at retail +0x44/+0x48; the message argument is loaded into ebx after the
// entry test and the last pointer re-read after each call.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_SENDMESSAGEW
#include "fable_string.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"

void CThing::SendMessageW(const NTCMessages::CMessageBase& message)
{
    AddingTCsPermitted = false;
    for (CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >::value_type* it = Components.begin(); it != Components.end(); ++it) {
        CTCBase* tc = it->second;
        if (!tc->ToBeRemoved)
            tc->HandleMessage(message);
    }
    AddingTCsPermitted = true;
}
