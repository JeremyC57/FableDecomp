// NUISystem::CUIIconsDef::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: ~CUIIconsDef (the implicit
//   destructor, which only runs ~CParentDefClassBase 0x00430300), then operator delete 0x00BFE9BC when bit 0 of flags is set; returns this
// Leaf: ??_GCUIIconsDef@NUISystem@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00431DD0, 30 bytes, thiscall, `ret 4`, /O2 (`add esp,4`). Identity: slot 0 of NUISystem::CUIIconsDef's vftable
//   0x01230F54 (RTTI .?AVCUIIconsDef@NUISystem@@); Ego_r.pdb + FableWin.pdb name sets ??_GCUIIconsDef@NUISystem@@UAEPAXI@Z.
//   Was ?ScalarDeletingDestructor@CUIIconsDef@@QAEPAXI@Z (global stand-in struct; respelt, agent DEF7 runs/cuiicons, NAME_FIXES_QUEUE PRIORITY def9).
// TU: VC7.1 emits ??_G as a pick-any COMDAT beside the vftable, only in a TU whose code stores the vptr. The class's own out-of-line ctor row
//   0x00431BE0 uses a local data-only base model (its ??_G inlines the base dtors), so this row carries the def-manager TU's class model (DEF6's
//   0x00432E00 CUIIconsDef::Alloc declaration on the shared engine/CParentDefClassBase.h) and an anonymous-namespace emitter, as the landed
//   0x0062E0B0 / 0x0062D920 deleting-destructor rows (NF526-1 / NF528-2).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark all four of CUIIconsDef's special members compiler-generated, so none is declared.
// Class: no engine header models NUISystem::CUIIconsDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc), members from
//   Ego_r.pdb (ghidra_out/struct_layouts_egor.tsv) at retail offsets (Ego_r - 4); overrides per both PDBs' type records, retail vftable 0x01230F54
//   slots 18 / 19 / 20 = Transfer 0x00431C30, Copy 0x00432C60, GetSizeofClass 0x00431C20 (landed rows).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_DEF_CLASS_BASE_CTORS
#define FABLE_RETAIL_CVECTORMAP_CTOR
#include "fable_string.h"
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CParentDefClassBase.h"

class CPersistContext;
namespace NUISystem {
class CUIIconsDef : public CParentDefClassBase {
public:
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

namespace {
void EmitCUIIconsDefDeletingDestructor()
{
    delete new NUISystem::CUIIconsDef;   // the inlined implicit ctor stores the vptr: VC7.1 emits the vftable and its slot-0 ??_G here
}
}
