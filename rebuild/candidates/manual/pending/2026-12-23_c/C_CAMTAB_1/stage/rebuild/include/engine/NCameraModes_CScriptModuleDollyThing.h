#ifndef FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULEDOLLYTHING_H
#define FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULEDOLLYTHING_H
// NCameraModes::CScriptModuleDollyThing (kit C_CAMTAB_1, new header): members, access and offsets from the class record of Ego_r.pdb
// (size 0x60); class table 0x01278188.
#include "engine/NCameraModes_CScriptModuleBase.h"
namespace NCameraModes {
class CScriptModuleDollyThing : public CScriptModuleBase {
public:
    CScriptModuleDollyThing(CThing* thing, const C3DVector& dolly_vector, float& time_for_360_turn)
        : RotThing(thing), DollyVector(dolly_vector), TimeFor360Turn(time_for_360_turn) {}   // 0x008AAEF0; in the class: FableWin.pdb has it in game_script_interface_actions.obj
    virtual void Update();                                        // slot 1, 0x00852350
private:
    CThing*   RotThing;                                           // +0x4C
    C3DVector DollyVector;                                        // +0x50
    float     TimeFor360Turn;                                     // +0x5C
    friend struct CScriptModuleDollyThingLayout;
};
struct CScriptModuleDollyThingLayout {
    FABLE_STATIC_ASSERT(sizeof(CScriptModuleDollyThing) == 0x60);
};
}
#endif
