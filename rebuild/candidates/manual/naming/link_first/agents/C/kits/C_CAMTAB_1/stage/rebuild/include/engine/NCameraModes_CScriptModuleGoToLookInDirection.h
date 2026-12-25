#ifndef FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULEGOTOLOOKINDIRECTION_H
#define FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULEGOTOLOOKINDIRECTION_H
// NCameraModes::CScriptModuleGoToLookInDirection (kit C_CAMTAB_1, new header): members, access and offsets from the class record of Ego_r.pdb
// (size 0x64); class table 0x01255F9C.
#include "engine/NCameraModes_CScriptModuleBase.h"
namespace NCameraModes {
class CScriptModuleGoToLookInDirection : public CScriptModuleBase {
public:
    CScriptModuleGoToLookInDirection(const C3DVector& go_to, const C3DVector& look_direction);   // 0x005ED190
    virtual void Update();                                        // slot 1, 0x00851E70
private:
    C3DVector GoTo;                                               // +0x4C
    C3DVector LookDirection;                                      // +0x58
    friend struct CScriptModuleGoToLookInDirectionLayout;
};
struct CScriptModuleGoToLookInDirectionLayout {
    FABLE_STATIC_ASSERT(sizeof(CScriptModuleGoToLookInDirection) == 0x64);
};
}
#endif
