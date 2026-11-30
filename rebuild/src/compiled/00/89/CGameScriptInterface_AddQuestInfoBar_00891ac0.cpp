// Leaf: ?AddQuestInfoBar@CGameScriptInterface@@UBEJMMABVCRGBColour@@0ABVCCharString@@1M@Z
// NF557 (2026-11-30, NAME_FIX NF554-1): CGameScriptInterface::AddQuestInfoBar (slot 324; retail tail-jumps to CDrawQuestInfo::AddBar
//   0x0064F7FC, whose body ends `ret 1Ch` = the seven label parameters; Ego_r 0x008CE8F0 / FableWin AddQuestInfoBar call AddBar). The
//   self was AddQuestInfoTimer, which is 0x00891B20's (slot 326); the callee was the junk AddCounter(CTimer, ...) spelling.
// Naming wave 18: the global stand-in CGSIAddQuestInfoTimer_Gui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
class CRGBColour;
class CCharString;

namespace NPlayerGui
{
class CDrawQuestInfo
{
public:
    long AddBar(                                                     // retail 0x0064F7FC, Ego_r / FableWin
        float value,                                                 //   ?AddBar@CDrawQuestInfo@NPlayerGui@@QAEJMMABVCRGBColour@@0ABVCCharString@@1M@Z
        float maxValue,
        const CRGBColour& colour,
        const CRGBColour& fadeColour,
        const CCharString& symbol1,
        const CCharString& symbol2,
        float scale);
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


long CGameScriptInterface::AddQuestInfoBar(
    float value,
    float maxValue,
    const CRGBColour& colour,
    const CRGBColour& fadeColour,
    const CCharString& symbol1,
    const CCharString& symbol2,
    float scale) const
{
    NPlayerGui::CDrawQuestInfo* quest_info = CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().m_QuestInfo;
    return quest_info->AddBar(value, maxValue, colour, fadeColour, symbol1, symbol2, scale);
}