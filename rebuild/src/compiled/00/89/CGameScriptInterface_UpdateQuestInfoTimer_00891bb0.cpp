// Leaf: ?UpdateQuestInfoTimer@CGameScriptInterface@@UBEXJM@Z
// NF557 (2026-11-30, NAME_FIX NF554-1): CGameScriptInterface::UpdateQuestInfoTimer (slot 334; retail tail-jumps to the 3-byte `ret 8`
//   stub 0x00643F79, which sits between CDrawQuestInfo::DisplayQuestInfo and CDrawGuildSeal::SetEnabled exactly as Ego_r's
//   CDrawQuestInfo::UpdateTimer 0x00686E5E does; Ego_r UpdateQuestInfoTimer 0x008CEB10 calls UpdateTimer). The self was
//   UpdateQuestInfoTick, which is 0x00891BF0's (slot 337, calling UpdateTick 0x00644EC4).
// Naming wave 18: the global stand-in CGSIUpdateQuestInfoTick_Gui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
namespace NPlayerGui
{
class CDrawQuestInfo
{
public:
    void UpdateTimer(long id, float time);                           // retail 0x00643F79 (`ret 8` stub), Ego_r / FableWin
                                                                     //   ?UpdateTimer@CDrawQuestInfo@NPlayerGui@@QAEXJM@Z
};
}

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui
{ public:
    unsigned char m_Unused[0x1C8];
    NPlayerGui::CDrawQuestInfo* m_QuestInfo;
};

// CGameScriptInterface is the retail game-script interface from the shared headers (FABLE_RETAIL_NSCRIPT opt-in:
//   CGameScriptInterface : CGameScriptInterfaceBase : CBaseClassNonCopyable : CBaseClass, vtable 0x01260F0C, 918 slots).
#define FABLE_RETAIL_NSCRIPT
#include "engine/CGameScriptInterface.h"


void CGameScriptInterface::UpdateQuestInfoTimer(
    long id,
    float time) const
{
    CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().m_QuestInfo
        ->UpdateTimer(id, time);
}