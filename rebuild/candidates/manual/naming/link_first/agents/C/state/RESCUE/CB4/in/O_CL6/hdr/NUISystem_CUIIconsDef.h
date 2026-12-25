#ifndef FABLE_ENGINE_NUISYSTEM_CUIICONSDEF_H
#define FABLE_ENGINE_NUISYSTEM_CUIICONSDEF_H
// NUISystem::CUIIconsDef -- the definition class of the user interface's icon indices.
// Sources: RTTI .?AVCUIIconsDef@NUISystem@@ (base CParentDefClassBase), vtable 0x01230F54, 25 slots; Ego_r.pdb and FableWin.pdb type records:
//   Alloc, Transfer, Copy and GetSizeofClass are declared, all four special members are compiler-generated, so none stands here.
// Slots of its own: 0 0x00431DD0 (deleting destructor), 18 Transfer 0x00431C30, 19 Copy 0x00432C60, 20 GetSizeofClass 0x00431C20.
// Layout: Ego_r.pdb members in their order, retail offset = Ego_r offset - 4 (CParentDefClassBase has 0x39 bytes in retail); sizeof 0xBC (0x00431C20).
// Retail-only model: the includer sets FABLE_RETAIL_DEF_CLASS_BASE, FABLE_RETAIL_CPARENTDEFCLASSBASE and FABLE_PDCB_TYPED_MEMBERS.
#include "rebuild_abi.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"
class CPersistContext;
namespace NUISystem {
class CUIIconsDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    unsigned long IconFriendRequestReceived;    // +0x3C (Ego_r +0x40)
    unsigned long IconFriendRequestReceivedOn;    // +0x40 (Ego_r +0x44)
    unsigned long IconFriendRequestSent;    // +0x44 (Ego_r +0x48)
    unsigned long IconFriendRequestSentOn;    // +0x48 (Ego_r +0x4C)
    unsigned long IconGameInviteReceived;    // +0x4C (Ego_r +0x50)
    unsigned long IconGameInviteReceivedOn;    // +0x50 (Ego_r +0x54)
    unsigned long IconGameInviteSent;    // +0x54 (Ego_r +0x58)
    unsigned long IconGameInviteSentOn;    // +0x58 (Ego_r +0x5C)
    unsigned long IconMute;    // +0x5C (Ego_r +0x60)
    unsigned long IconMuteOn;    // +0x60 (Ego_r +0x64)
    unsigned long IconOnline;    // +0x64 (Ego_r +0x68)
    unsigned long IconOnlineOn;    // +0x68 (Ego_r +0x6C)
    unsigned long IconPasscodeBlank;    // +0x6C (Ego_r +0x70)
    unsigned long IconPasscodeFilled;    // +0x70 (Ego_r +0x74)
    unsigned long IconTV;    // +0x74 (Ego_r +0x78)
    unsigned long IconTVOn;    // +0x78 (Ego_r +0x7C)
    unsigned long IconVoice;    // +0x7C (Ego_r +0x80)
    unsigned long IconVoiceOn;    // +0x80 (Ego_r +0x84)
    unsigned long IconWait1;    // +0x84 (Ego_r +0x88)
    unsigned long IconWait2;    // +0x88 (Ego_r +0x8C)
    unsigned long IconWait3;    // +0x8C (Ego_r +0x90)
    unsigned long IconWait4;    // +0x90 (Ego_r +0x94)
    unsigned long IconProgress;    // +0x94 (Ego_r +0x98)
    unsigned long IconProgressOn;    // +0x98 (Ego_r +0x9C)
    unsigned long IconA;    // +0x9C (Ego_r +0xA0)
    unsigned long IconB;    // +0xA0 (Ego_r +0xA4)
    unsigned long IconX;    // +0xA4 (Ego_r +0xA8)
    unsigned long IconY;    // +0xA8 (Ego_r +0xAC)
    unsigned long IconBlank;    // +0xAC (Ego_r +0xB0)
    unsigned long IconUpArrow;    // +0xB0 (Ego_r +0xB4)
    unsigned long IconDownArrow;    // +0xB4 (Ego_r +0xB8)
    unsigned long IconListHighlight;    // +0xB8 (Ego_r +0xBC)
};
}
FABLE_STATIC_ASSERT(sizeof(NUISystem::CUIIconsDef) == 0xBC);
#endif // FABLE_ENGINE_NUISYSTEM_CUIICONSDEF_H
