// Leaf: ?AddQuestInfoTimer@CGameScriptInterface@@UBEJABVCTimer@@ABVCCharString@@M@Z
// NF558 (2026-11-30, callee NAME_FIX F557-3 / R499-2): retail tail-jumps to 0x0064F93F, whose landed self is
//   ?AddTimer@CDrawQuestInfo@NPlayerGui@@QAEJABVCTimer@@ABVCCharString@@M@Z (agree_pdb), as Ego_r 0x008CE9A0 and FableWin 0x02A81AA0
//   call AddTimer; respelled inside HEAD's row-local CDrawQuestInfo model from the placeholder AddCounter_0064f93f.
// Naming wave 18: the global stand-in CGSIAddQuestInfoTimer_Gui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
class CTimer;
class CCharString;

namespace NPlayerGui
{
class CDrawQuestInfo
{
public:
    long AddTimer(                                                   // 0x0064F93F (Ego_r / FableWin)
        const CTimer& timer,
        const CCharString& labelText,
        float fadeTime);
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


long CGameScriptInterface::AddQuestInfoTimer(
    const CTimer& timer,
    const CCharString& labelText,
    float fadeTime) const
{
    return CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().m_QuestInfo
        ->AddTimer(timer, labelText, fadeTime);
}
