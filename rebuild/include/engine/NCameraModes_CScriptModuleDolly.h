#ifndef FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULEDOLLY_H
#define FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULEDOLLY_H
// NCameraModes::CScriptModuleDolly (kit C_CAMTAB_1, new header): members, access and offsets from the class record of Ego_r.pdb
// (size 0x68); class table 0x01278160.
#include "engine/NCameraModes_CScriptModuleBase.h"
namespace NCameraModes {
class CScriptModuleDolly : public CScriptModuleBase {
public:
    CScriptModuleDolly(const C3DVector& pos_around, const C3DVector& dolly_vector, float& time_for_360_turn)
        : PosAround(pos_around), DollyVector(dolly_vector), TimeFor360Turn(time_for_360_turn) {}   // 0x008AAE80; in the class: FableWin.pdb has it in game_script_interface_actions.obj
    virtual void Update();                                        // slot 1, 0x008522B0
private:
    C3DVector PosAround;                                          // +0x4C
    C3DVector DollyVector;                                        // +0x58
    float     TimeFor360Turn;                                     // +0x64
    friend struct CScriptModuleDollyLayout;
};
struct CScriptModuleDollyLayout {
    FABLE_STATIC_ASSERT(sizeof(CScriptModuleDolly) == 0x68);
};
}
#endif
