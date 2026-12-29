// NUISystem::CUIIconsDef::operator=(const CUIIconsDef&) -- def copy with the whole base chain inlined: CDefClassBase (root base, PDefManager, GlobalIndex, three flag bits), CParentDefClassBase (InstantiationName, SubDefInfoMap), then the 32 icon graphic indices
// Leaf: ??4CUIIconsDef@NUISystem@@QAEAAV01@ABV01@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00432C70, 389 bytes, `ret 4`.
// Identity: reached through the `jmp` thunk at 0x00432C60 in slot 19 of vtable 0x01230F54 = NUISystem::CUIIconsDef
//   (rtti-vtables.tsv); the manifest label "operator=" (module CUIIconsDef) is right.
// Callees: the CDefClassBase root base's operator= @ 0x00431F60, SubDefInfoMap's vector operator= @ 0x00431F90.
// Layout (PDB names, retail offsets): the base chain exactly as the landed CFrontEndDef::operator= (0x00432E60, same TU);
//   CUIIconsDef: IconFriendRequestReceived .. IconListHighlight at retail +0x3c..+0xb8 (Ego_r.pdb +0x40..+0xbc; retail
//   def layouts sit 4 below the PDB after the 12-byte STLport vector).
// Shape: same TU as the CDefClassBase out-of-line copy, so the implicit CDefClassBase/CParentDefClassBase/CVectorMap
//   assignments are inlined (FABLE_RETAIL_PDCB_FORCEINLINE_ASSIGN) and the 32 dwords copied member by member.
// Base classes from the shared headers (2026-12-28): engine/CResource.h, CDefClassBase.h, CParentDefClassBase.h and CVectorMap.h, with the switches of the landed
//   0x004321F0 of the same unit. The class of the row itself keeps its small declaration, because the shared one leaves operator= to the compiler
//   (it is compiler-generated in the PDBs) and the function would then be inline.
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CPARENTDEFCLASSBASE
#define FABLE_RETAIL_CVECTORMAP_ASSIGN
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#define FABLE_RETAIL_PDCB_FORCEINLINE_ASSIGN
#define FABLE_RETAIL_CDEFCLASSBASE_IMPLICIT_ASSIGN
#define FABLE_RETAIL_CRESOURCE_ASSIGN
#define FABLE_PDCB_TYPED_MEMBERS
#include "engine/CDefString.h"
#include "engine/CVectorMap.h"
#include "engine/CParentDefClassBase.h"

namespace NUISystem {
class CUIIconsDef : public CParentDefClassBase { public:
    unsigned long IconFriendRequestReceived;            // +0x3c
    unsigned long IconFriendRequestReceivedOn;          // +0x40
    unsigned long IconFriendRequestSent;                // +0x44
    unsigned long IconFriendRequestSentOn;              // +0x48
    unsigned long IconGameInviteReceived;               // +0x4c
    unsigned long IconGameInviteReceivedOn;             // +0x50
    unsigned long IconGameInviteSent;                   // +0x54
    unsigned long IconGameInviteSentOn;                 // +0x58
    unsigned long IconMute;                             // +0x5c
    unsigned long IconMuteOn;                           // +0x60
    unsigned long IconOnline;                           // +0x64
    unsigned long IconOnlineOn;                         // +0x68
    unsigned long IconPasscodeBlank;                    // +0x6c
    unsigned long IconPasscodeFilled;                   // +0x70
    unsigned long IconTV;                               // +0x74
    unsigned long IconTVOn;                             // +0x78
    unsigned long IconVoice;                            // +0x7c
    unsigned long IconVoiceOn;                          // +0x80
    unsigned long IconWait1;                            // +0x84
    unsigned long IconWait2;                            // +0x88
    unsigned long IconWait3;                            // +0x8c
    unsigned long IconWait4;                            // +0x90
    unsigned long IconProgress;                         // +0x94
    unsigned long IconProgressOn;                       // +0x98
    unsigned long IconA;                                // +0x9c
    unsigned long IconB;                                // +0xa0
    unsigned long IconX;                                // +0xa4
    unsigned long IconY;                                // +0xa8
    unsigned long IconBlank;                            // +0xac
    unsigned long IconUpArrow;                          // +0xb0
    unsigned long IconDownArrow;                        // +0xb4
    unsigned long IconListHighlight;                    // +0xb8
    CUIIconsDef& operator=(const CUIIconsDef& other);
};

CUIIconsDef& CUIIconsDef::operator=(const CUIIconsDef& other)
{
    CParentDefClassBase::operator=(other);
    IconFriendRequestReceived = other.IconFriendRequestReceived;
    IconFriendRequestReceivedOn = other.IconFriendRequestReceivedOn;
    IconFriendRequestSent = other.IconFriendRequestSent;
    IconFriendRequestSentOn = other.IconFriendRequestSentOn;
    IconGameInviteReceived = other.IconGameInviteReceived;
    IconGameInviteReceivedOn = other.IconGameInviteReceivedOn;
    IconGameInviteSent = other.IconGameInviteSent;
    IconGameInviteSentOn = other.IconGameInviteSentOn;
    IconMute = other.IconMute;
    IconMuteOn = other.IconMuteOn;
    IconOnline = other.IconOnline;
    IconOnlineOn = other.IconOnlineOn;
    IconPasscodeBlank = other.IconPasscodeBlank;
    IconPasscodeFilled = other.IconPasscodeFilled;
    IconTV = other.IconTV;
    IconTVOn = other.IconTVOn;
    IconVoice = other.IconVoice;
    IconVoiceOn = other.IconVoiceOn;
    IconWait1 = other.IconWait1;
    IconWait2 = other.IconWait2;
    IconWait3 = other.IconWait3;
    IconWait4 = other.IconWait4;
    IconProgress = other.IconProgress;
    IconProgressOn = other.IconProgressOn;
    IconA = other.IconA;
    IconB = other.IconB;
    IconX = other.IconX;
    IconY = other.IconY;
    IconBlank = other.IconBlank;
    IconUpArrow = other.IconUpArrow;
    IconDownArrow = other.IconDownArrow;
    IconListHighlight = other.IconListHighlight;
    return *this;
}
} // namespace NUISystem
