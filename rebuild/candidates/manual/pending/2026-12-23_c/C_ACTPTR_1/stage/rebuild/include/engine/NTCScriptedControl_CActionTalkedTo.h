#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONTALKEDTO_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CACTIONTALKEDTO_H
// NTCScriptedControl::CActionTalkedTo : CTCScriptedControl::CActionBase, class table 0x0126580C of 6 slots (RTTI .?AVCActionTalkedTo@NTCScriptedControl@@),
// 0x20 bytes: 0x00714D30 allocates it. Functions, access and members from the class records of Ego_r.pdb and FableWin.pdb.
// Slot 0: 0x007190C0; both PDBs mark the destructor as the compiler's. Slots 2, 3 and 5 are those of the base.
#include "engine/CTCScriptedControl.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CScriptThing.h"
#include "engine/NTCScriptedControl_CScriptConversation.h"
namespace NTCScriptedControl {
class CActionTalkedTo : public CTCScriptedControl::CActionBase {
public:
    virtual CCharString GetActionName() const;                           //  4 0x00718D90
    CActionTalkedTo(CThing&, CScriptConversation&);                      // 0x00712DF0
    virtual void Update();                                               //  1 0x00713240
private:
    CIntelligentPointer<CScriptConversation> Conversation;               // +0x0c
    CScriptThing Talker;                                                    // +0x14
};
}
FABLE_STATIC_ASSERT(sizeof(NTCScriptedControl::CActionTalkedTo) == 0x20);
#endif
