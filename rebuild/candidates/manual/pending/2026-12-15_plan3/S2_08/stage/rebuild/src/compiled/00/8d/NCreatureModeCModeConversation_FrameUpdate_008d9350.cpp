// NCreatureMode::CModeConversation::FrameUpdate() -- follow the talk component's attitude: when it changes, make it current, re-target the filter at the attitude's animation group and ask for an idle reset; then the base frame update
// Leaf: ?FrameUpdate@CModeConversation@NCreatureMode@@UAEXXZ
// Name fix (PLAN3 S2_08, Ego_r.pdb + FableWin.pdb): EConversationAttitude is the PDB enum (MS forward enum, int-sized; was `typedef long`),
//   so CTCTalk::GetAttitude 0x006E3180 binds ?GetAttitude@CTCTalk@@QBE?AW4EConversationAttitude@@XZ, and GetAnimGroupName 0x004CD9C0 is the
//   static __fastcall member ?GetAnimGroupName@CConversationAttitude@@SIABVCCharString@@W4EConversationAttitude@@@Z (was a free function).
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
// Retail: Fable.exe (TLC, VC7.1) @ 0x008D9350, 99 bytes (+ int3 padding), `ret`; vtable 0x01285990 slot 3.
// Callees: CVectorMap::LowerBound (const) @ 0x004365B0 (inlined CTCTalk lookup, interface 15 = bit 15 of the +0x20 dword),
//   CTCTalk::GetAttitude @ 0x006E3180, CConversationAttitude::GetAnimGroupName(EConversationAttitude) @ 0x004CD9C0 (`__fastcall`),
//   CAnimFilterOfGroup::SetCurrentGroupName @ 0x0073DFF0, CModeBase::FrameUpdate @ 0x0073AC50 (qualified).
// Name: FableWin.pdb `?FrameUpdate@CModeConversation@NCreatureMode@@UAEXXZ` (slot 3).
// Layout: Ego_r.pdb CModeConversation (0x34, matches retail): CurrentAttitude +0x1c, InitialAttitude +0x20, Filter +0x24,
//   ResetIdleAnim +0x30.
// Shape: the landed ctor 0x008D9220 attitude block (out-parameter GetInterface, named attitude local); the presence test of
//   bit 15 is `mov ecx,[eax+20h] ; test ch,ch ; jns`.
class CCharString;
class CTCBase;

enum EConversationAttitude;                    // MS forward enum (int-sized), the PDB type

#define FABLE_RETAIL_CCONVERSATIONATTITUDE_GETANIMGROUPNAME
#include "engine/CConversationAttitude.h"

#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#include "engine/CThing.h"
#include "engine/CVectorMap.h"
typedef CVectorMap<ETCInterfaceType, CTCBase*, CKeyPairCompareLess<ETCInterfaceType, CTCBase*> > CInterfaceMap;

class CTCTalk { public:                             // interface 15
    EConversationAttitude GetAttitude() const;     // 0x006E3180
};

class CAnimFilterOfGroup { public:                  // vtable 0x01267568
    virtual void v00();
    void* Group;                             // +4 CCharString
    unsigned long GroupCRC;                  // +8
    void SetCurrentGroupName(const CCharString& group); // 0x0073DFF0
};

struct CModeBase {                           // CTCCreatureModeManager::CModeBase, retail 0x1c
    virtual void v00();
    CThing* ParentThing;                     // +4
    unsigned char _body[0x14];               // WeaponBasedFilter, FramesBeforeRemovingSelf, Active
    void FrameUpdate();                      // 0x0073AC50
};

namespace NCreatureMode {
struct CModeConversation : CModeBase {       // vtable 0x01285990
    EConversationAttitude CurrentAttitude;   // +0x1c
    EConversationAttitude InitialAttitude;   // +0x20
    CAnimFilterOfGroup Filter;               // +0x24
    bool ResetIdleAnim;                      // +0x30
    virtual void FrameUpdate();
};
}

void NCreatureMode::CModeConversation::FrameUpdate()
{
    const CTCTalk* talk;
    if (ParentThing->PeekTC(TCI_TALK, &talk)) {
        EConversationAttitude attitude = talk->GetAttitude();
        if (attitude != CurrentAttitude) {
            CurrentAttitude = attitude;
            Filter.SetCurrentGroupName(CConversationAttitude::GetAnimGroupName(attitude));
            ResetIdleAnim = true;
        }
    }
    CModeBase::FrameUpdate();
}