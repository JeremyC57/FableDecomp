#ifndef FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULETAVERNGAME_H
#define FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULETAVERNGAME_H
// NCameraModes::CScriptModuleTavernGame (kit C_CAMTAB_1, new header): members, access and offsets from the class record of Ego_r.pdb
// (size 0x64); class table 0x01255FC4.
#include "engine/NCameraModes_CScriptModuleGoToLookInDirection.h"
namespace NCameraModes {
class CScriptModuleTavernGame : public CScriptModuleGoToLookInDirection {
public:
    CScriptModuleTavernGame(const C3DVector& go_to, const C3DVector& look_direction);   // 0x005ED240
    virtual bool GetModuleFOV(float& fov) const;                  // slot 5, 0x005ED260
    friend struct CScriptModuleTavernGameLayout;
};
struct CScriptModuleTavernGameLayout {
    FABLE_STATIC_ASSERT(sizeof(CScriptModuleTavernGame) == 0x64);
};
}
#endif
