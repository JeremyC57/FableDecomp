// CTCHeroAttachableAppearanceModifiers::HandleMessage(const NTCMessages::CMessageBase& message) -- a message of type 3 marks the modifiers as changed
// Leaf: ?HandleMessage@CTCHeroAttachableAppearanceModifiers@@UAEXABVCMessageBase@NTCMessages@@@Z
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00705FE0; slot 27 of the class table 0x01264F0C.
// Name: FableWin.pdb and the class table. The message's type comes from its second virtual function.
#define FABLE_RETAIL_VT_CTCHEROATTACHABLEAPPEARANCEMODIFIERS
#define FABLE_RETAIL_CTCHEROATTACHABLEAPPEARANCEMODIFIERS_TCBASE
#define FABLE_RETAIL_HERO_MODIFIER_GRAPHICS_PASS29
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "stlport/fable_containers.h"
#include "engine/ETCInterfaceType.h"
#include "engine/CTCHeroAttachableAppearanceModifiers.h"
#include "engine/NTCMessages_CMessageBase.h"

void CTCHeroAttachableAppearanceModifiers::HandleMessage(const NTCMessages::CMessageBase& message)
{
    if (message.GetType() == 3)
        Changed = true;
}
