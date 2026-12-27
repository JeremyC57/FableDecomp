#ifndef FABLE_ENGINE_NTCSCRIPTEDCONTROL_CSCRIPTCONVERSATION_H
#define FABLE_ENGINE_NTCSCRIPTEDCONTROL_CSCRIPTCONVERSATION_H
#ifdef FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
#include "engine/CBaseObject.h"
#endif
// NTCScriptedControl::CScriptConversation (agentFAM11, 2026-11-12): the scripted-control conversation action object. A different
// class from the global ::CScriptConversation of engine/CScriptConversation.h (CScriptConversationManager's map value, no vptr).
// Polymorphic: RTTI .?AVCScriptConversation@NTCScriptedControl@@ vtable 0x01265520, slot 0 = 0x00718840; both PDBs name
// ??1CScriptConversation@NTCScriptedControl@@UAE@XZ (virtual) and ??_E... (vector deleting destructor), and
// CActionTalkBase::Conversation (Ego_r) is CCountedPointer<NTCScriptedControl::CScriptConversation>.
// Only the destructor is declared; the members are not modelled (no layout).
namespace NTCScriptedControl {
#ifdef FABLE_RETAIL_VT_CTCSCRIPTEDCONTROL_ACTIONBASE
// The class records of Ego_r.pdb and FableWin.pdb: CBaseObject is the base, there are no members, and every function is the compiler's.
// Class table 0x01265520, 2 slots: 0x00718840 and CBaseObject::Validate 0x0099A400. Size 8: 0x00714D30 allocates it.
class CScriptConversation : public CBaseObject {
};
FABLE_STATIC_ASSERT(sizeof(CScriptConversation) == 8);
#else
class CScriptConversation {
public:
    virtual ~CScriptConversation();
};
#endif
}
#endif
