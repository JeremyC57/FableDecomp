// CTCHeroAttachableAppearanceModifiers::HandleMessage(const NTCMessages::CMessageBase&) -- a message of type 3 marks the modifiers as changed
// Leaf: ?HandleMessage@CTCHeroAttachableAppearanceModifiers@@UAEXABVCMessageBase@NTCMessages@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00705FE0, 25 bytes, thiscall `ret 4`: the message's GetType (slot 1), `cmp eax,3`, `or byte ptr [esi+14h],1`.
// Identity: Ego_r.pdb 0x0055B3A0 (27 bytes, first function of tc_hero_attachable_appearance_modifiers.obj after the constructor) and FableWin.pdb; slot 27 of the
//   class table 0x01264F0C, where CTCBase has HandleMessage 0x006869B0.
// Member: Changed is the first bit of the flag byte +0x14 (Ego_r.pdb).
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_LIST
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_HANDLEMESSAGE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CTCBASE
#include "fable_string.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
namespace NTCMessages {
class CMessageBase {                                // Ego_r + FableWin: virtual ~CMessageBase (slot 0), virtual GetType (slot 1); no shared header, as in 0x0072E560
public:
    virtual ~CMessageBase();
    virtual long GetType() const;
};
}

void CTCHeroAttachableAppearanceModifiers::HandleMessage(const NTCMessages::CMessageBase& message)
{
    if (message.GetType() == 3)
        Changed = true;
}
