// NUISystem::CUIIconsDef::Alloc() -- the def factory: new CUIIconsDef (operator new 0x00BFEA1A, 0xBC bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CUIIconsDef@NUISystem@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00432E00, 76 bytes, static __fastcall, plain `ret`, /O2 (`add esp,4`; no size pragma). Identity: ?Alloc@CUIIconsDef@NUISystem@@SIPAVCDefClassBase@@XZ
//   (Ego_r.pdb + FableWin.pdb); vftable 0x01230F54 (RTTI .?AVCUIIconsDef@NUISystem@@ : CParentDefClassBase); push 0xBC = sizeof(CUIIconsDef) (row assert).
// Shape: `return new CUIIconsDef;` -- the new-expression's null test, then the inlined implicit ctor: CResource::CResource() 0x009FBEC0, the inline
//   CDefClassBase / CParentDefClassBase ctors (PDefManager 0, flag bits cleared, InstantiationName -1, the sub-def CVectorMap zeroed and Dirty cleared),
//   then the CUIIconsDef vftable store; the 32 icon indices stay uninitialised. Same TU and form as the landed NUISystem::CUIMiscThingsDef ctor 0x004304E0
//   and CFrontEndDef::Alloc 0x00433080 (FABLE_RETAIL_DEF_CLASS_BASE_CTORS / FABLE_RETAIL_CVECTORMAP_CTOR / FABLE_PDCB_TYPED_MEMBERS).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark all four of CUIIconsDef's special members compiler-generated, so none is declared.
// Class: no engine header models NUISystem::CUIIconsDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv, all `ulong`) in
//   Ego_r order; retail offsets = Ego_r - 4 (Ego_r's CParentDefClassBase is 0x3D, retail 0x39 packed); sizeof asserted against the retail push.
// Overrides: both PDBs' CUIIconsDef type records declare Transfer / Copy / GetSizeofClass; retail vftable 0x01230F54 slots 18 / 19 / 20 =
//   Transfer 0x00431C30, Copy 0x00432C60, GetSizeofClass 0x00431C20 (landed rows).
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

CDefClassBase* FABLE_FASTCALL NUISystem::CUIIconsDef::Alloc()
{
    return new CUIIconsDef;
}