#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONOVERHEADTALKTOTHING_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONOVERHEADTALKTOTHING_H
// NTCScriptedControl::CActionOverheadTalkToThing : CActionTalkBase, class table 0x012659FC of 7 slots (RTTI .?AVCActionOverheadTalkToThing@NTCScriptedControl@@).
// Functions, access and members from the class records of Ego_r.pdb and FableWin.pdb; the members stand 8 bytes lower than in Ego_r.pdb, as CActionTalkBase ends there. 0x98 bytes follow from its alignment; nothing in Fable.exe allocates the class.
// Slot 0: 0x0071A5A0; both PDBs mark the destructor as the compiler's. Slots 2, 3 and 5 are those of CActionTalkBase.
#include "engine/NTCScriptedControl_CActionTalkBase.h"
namespace NTCScriptedControl {
class CActionOverheadTalkToThing : public CActionTalkBase {
public:
    virtual CCharString GetActionName() const;                           //  4 0x0071A500
    CActionOverheadTalkToThing(CThing&, const char*, ETextGroupSelectionMethod);   // 0x00717BC0
    CActionOverheadTalkToThing(CThing&, const CArray<CSubtitledMessage>&);         // no copy in Fable.exe
    virtual void Update();                                               //  1 0x00717450
protected:
    virtual void DisplayText();                                          //  6 0x00714F60
private:
    bool ScrollText;                                                     // +0x90
    bool FinishedScroll;                                                 // +0x91
};
}
FABLE_STATIC_ASSERT(sizeof(NTCScriptedControl::CActionOverheadTalkToThing) == 0x98);
#endif
