// CThing::SetInLimbo(bool inLimbo) -- when the limbo state changes: store it, refresh the thing-scan inclusion, tell every live component (with adding forbidden meanwhile), run the virtual limbo hook and broadcast a clear-primitives message to the components
// Leaf: ?SetInLimbo@CThing@@QAEX_N@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x004C8CF0, 173 bytes (+3 int3). `ret 4`.
// Callees: CThing::UpdateThingScanInclusion 0x004C8C00, CTCBase virtual slot 16 (+0x40, bool) per live component, own
//          virtual slot 14 (+0x38, bool), CBaseClass::CBaseClass 0x0099A2D0 / ~CBaseClass 0x0099A2E0 around the message (vtable
//          0x01239A8C NTCMessages::CMessageClearPrimitives), CThing::SendMessageW(const NTCMessages::CMessageBase&) 0x004C7820.
// Shape: InLimbo is bit 5 of the +0x91 flag byte: the compare extracts it (`shr cl,5 ; and cl,1 ; cmp cl,bl`) and the
//        store merges the new bit (`shl dl,5 ; xor ; and 20h ; xor`); AddingTCsPermitted (bit 6 of +0x93) is cleared
//        before the loop and restored (`or ..,40h`) just before the slot-14 call; the message lives in the frame.
// Layout: Components pairs +0x44/+0x48; CTCBase ToBeRemoved +0x08.
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_CTHING_ORIGINAL_VTABLE
#define FABLE_RETAIL_CTHING_SENDMESSAGEW
#define FABLE_RETAIL_CTHING_STATEACCESS
#include "fable_string.h"
#include "engine/CTCBase.h"
#include "engine/CThing.h"
#include "engine/NTCMessages_CMessageBase.h"
namespace NTCMessages {
class CMessageClearPrimitives : public CMessageBase { public:             // vtable 0x01239A8C
    CMessageClearPrimitives() { }                          // 0x004CB750, in line here
    virtual unsigned long GetType() const;                 // slot 1, the row of its own
};
}

void CThing::SetInLimbo(bool inLimbo)
{
    if (InLimbo != inLimbo) {
        InLimbo = inLimbo;
        UpdateThingScanInclusion();
        AddingTCsPermitted = false;
        for (CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> >::value_type* it = Components.begin(); it != Components.end(); ++it) {
            CTCBase* tc = it->second;
            if (!tc->ToBeRemoved)
                tc->OnSetInLimbo(inLimbo);
        }
        AddingTCsPermitted = true;
        OnSetInLimbo(inLimbo);
        SendMessageW(NTCMessages::CMessageClearPrimitives());
    }
}
