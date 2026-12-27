#ifndef FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULEGOTOLOOKAT_H
#define FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULEGOTOLOOKAT_H
// NCameraModes::CScriptModuleGoToLookAt (kit C_CAMTAB_1, new header): members, access and offsets from the class record of Ego_r.pdb
// (size 0x6c); class table 0x012657D8.
#include "engine/NCameraModes_CScriptModuleBase.h"
namespace NCameraModes {
class CScriptModuleGoToLookAt : public CScriptModuleBase {
public:
    CScriptModuleGoToLookAt(const C3DVector& go_to, const CThing& thing);        // 0x00852D10
    CScriptModuleGoToLookAt(const C3DVector& go_to, const C3DVector& look_at) : GoTo(go_to), LookAt(look_at) {}   // 0x007187C0; in the class: FableWin.pdb has it in tc_scripted_control.obj
    virtual void Update();                                        // slot 1, 0x008534F0
private:
    CIntelligentPointer<const CThing> PThing;                     // +0x4C
    C3DVector                         GoTo;                       // +0x54
    C3DVector                         LookAt;                     // +0x60
    friend struct CScriptModuleGoToLookAtLayout;
};
struct CScriptModuleGoToLookAtLayout {
    FABLE_STATIC_ASSERT(sizeof(CScriptModuleGoToLookAt) == 0x6c);
};
}
#endif
