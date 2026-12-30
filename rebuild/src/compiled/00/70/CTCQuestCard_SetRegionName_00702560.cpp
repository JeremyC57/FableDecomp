// CTCQuestCard::SetRegionName(const CCharString& name) -- when the name differs, store it and refresh the player GUI
// Leaf: ?SetRegionName@CTCQuestCard@@QAEXABVCCharString@@@Z
// Plan phase 5 (2026-11-05), CCountedPointer wave: the local CCountedPointer / count-block stand-ins replaced by the shared engine/CCountedPointer.h (Ego_r.pdb: CCountedPointer<T> Data +0x0 / Info +0x4; CCPPointerInfo RefCount +0x0 / DeleteFunc +0x4 / Data +0x8).
// Naming wave 18: the global stand-in g_pPlayerGui (0x013B8790) is the private static CCountedPointer<CPlayerGui>
//   CTBaseSingletonNoDefaultAlloc<CPlayerGui>::PClass, read through the inline static accessor Get() (name-only: the bytes are unchanged).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00702560, length 53 bytes.
// Callees: CCharString::operator!=(const CCharString&) const @ 0x0099E900 (on the argument; the manifest's
// "less<CCharString>::operator()" is propagated, the landed 0x0099E900 is CCharString_NotEqual), CCharString::operator= @
// 0x0099EFB0, the player-GUI refresh @ 0x004378C0 on the global 0x013B8790 (as the landed
// CGameScriptInterface::SetRegionExitAsActive 0x0089EEC0 names them; the label "_Cons_val<...>" is propagated).
// Shape: `name != RegionName` with the ARGUMENT as `this` (`mov ecx,edi ; push esi`); the refresh is the last statement, a void
// thiscall, so VC7.1 tail-jumps it and rewrites the dead argument slot with the 0 (`mov [esp+4],0 ; jmp`).
// Layout: engine/CTCQuestCard.h (Ego_r.pdb): RegionName (CCharString, one data pointer) at +0x20.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CDEFSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_CTCQUESTCARD
#define FABLE_RETAIL_CTCQUESTCARD_ACCESSORS
#define FABLE_RETAIL_CTCQUESTCARD_SETREGIONNAME_ONE
#include "engine/CTCQuestCard.h"

#include "engine/CCountedPointer.h"
template <class T> class CTBaseSingletonNoDefaultAlloc {              // the CRTP singleton base of CPlayerGui
    static CCountedPointer<T> PClass;                                // 0x013B8790 ?PClass@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@0V?$CCountedPointer@VCPlayerGui@@@@A (private static)
public:
    static T& __fastcall Get() { return *PClass; }                   // Ego_r / FableWin ?Get@?$CTBaseSingletonNoDefaultAlloc@VCPlayerGui@@@@SIAAVCPlayerGui@@XZ (inline)
};
class CPlayerGui { public:
    void UpdateMiniMapMarkers(bool flag);                   // 0x004378C0
};

void CTCQuestCard::SetRegionName(const CCharString& name)
{
    if (name != RegionName) {
        RegionName = name;
        CTBaseSingletonNoDefaultAlloc<CPlayerGui>::Get().UpdateMiniMapMarkers(false);
    }
}
