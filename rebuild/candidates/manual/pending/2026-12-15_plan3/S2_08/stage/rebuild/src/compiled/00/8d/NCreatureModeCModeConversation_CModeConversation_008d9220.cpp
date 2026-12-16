// NCreatureMode::CModeConversation::CModeConversation(CThing*) -- conversation mode with the default attitude (1); adopts the owner's CTCTalk attitude when the thing has one
// Leaf: ??0CModeConversation@NCreatureMode@@QAE@AAVCThing@@@Z
// Name fix (PLAN3 S2_08, Ego_r.pdb + FableWin.pdb): EConversationAttitude is the PDB enum (MS forward enum, int-sized; was `typedef long`),
//   so CTCTalk::GetAttitude 0x006E3180 binds ?GetAttitude@CTCTalk@@QBE?AW4EConversationAttitude@@XZ, and GetAnimGroupName 0x004CD9C0 is the
//   static __fastcall member ?GetAnimGroupName@CConversationAttitude@@SIABVCCharString@@W4EConversationAttitude@@@Z (was a free function).
// Naming (NF455, r454b): the constructor takes `CThing&`, ??0CModeConversation@NCreatureMode@@QAE@AAVCThing@@@Z as both PDB name sets spell it (was ??0CModeConversation@NCreatureMode@@QAE@PAVCThing@@@Z); a reference passes the same pointer, so the object is unchanged.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008D9220, 160 bytes (padding included).
// Shape: CModeBase ctor (0x0073EAC0), vtable 0x01285990 (rtti NCreatureMode::CModeConversation),
// CurrentAttitude (+0x1c) = InitialAttitude (+0x20) = 1, the CAnimFilterOfGroup Filter (+0x24) built
// out of line (0x0073E8F0) from CConversationAttitude::GetAnimGroupName(1) (0x004CD9C0, __fastcall, returns the group's
// CCharString), ResetIdleAnim (+0x30) = true. The body looks up the owner's interface 15 (CTCTalk)
// with the inlined out-parameter GetInterface (present bit 15 of the +0x20 bitset, LowerBound
// 0x004365B0 on the +0x44 vector map with the key in the dead argument slot); when present it reads
// GetAttitude (0x006E3180) into InitialAttitude and, when that differs from CurrentAttitude, makes
// it current and re-targets the filter (0x0073DFF0) at the new group. Field names from the PDB
// (struct_layouts_egor.tsv CModeConversation, 52 bytes).
class CCharString;
class CTCBase;

enum EConversationAttitude;                    // MS forward enum (int-sized), the PDB type

#define FABLE_RETAIL_CCONVERSATIONATTITUDE_GETANIMGROUPNAME
#include "engine/CConversationAttitude.h"

#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCTalk { public:
    EConversationAttitude GetAttitude() const;     // 0x006E3180
};

class CAnimFilterOfGroup { public:                  // vtable 0x01267568
    virtual void v00();
    void* Group;                             // +4 CCharString
    unsigned long GroupCRC;                  // +8
    CAnimFilterOfGroup(const CCharString& group);   // 0x0073E8F0
    void SetCurrentGroupName(const CCharString& group);        // 0x0073DFF0
};

struct CModeBase {
    virtual void v00();
    CThing* ParentThing;                     // +4
    unsigned char _body[0x14];               // WeaponBasedFilter, FramesBeforeRemovingSelf, Active
    CModeBase(CThing* thing);                // 0x0073EAC0
};

namespace NCreatureMode {

struct CModeConversation : CModeBase {
    EConversationAttitude CurrentAttitude;   // +0x1c
    EConversationAttitude InitialAttitude;   // +0x20
    CAnimFilterOfGroup Filter;               // +0x24
    bool ResetIdleAnim;                      // +0x30
    virtual void v00();
    CModeConversation(CThing& thing);
};

CModeConversation::CModeConversation(CThing& thing)
    : CModeBase(&thing)
    , CurrentAttitude((EConversationAttitude)1)
    , InitialAttitude((EConversationAttitude)1)
    , Filter(CConversationAttitude::GetAnimGroupName((EConversationAttitude)1))
    , ResetIdleAnim(true)
{
    const CTCTalk* talk;
    if (ParentThing->PeekTC(TCI_TALK, &talk)) {
        EConversationAttitude attitude = talk->GetAttitude();
        InitialAttitude = attitude;
        if (attitude != CurrentAttitude) {
            CurrentAttitude = attitude;
            Filter.SetCurrentGroupName(CConversationAttitude::GetAnimGroupName(attitude));
        }
    }
}

}