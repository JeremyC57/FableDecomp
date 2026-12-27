#ifndef FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULECAMERAONASTICK_H
#define FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULECAMERAONASTICK_H
// NCameraModes::CScriptModuleCameraOnAStick (kit C_CAMTAB_1, new header): members, access and offsets from the class record of Ego_r.pdb
// (size 0x68); class table 0x0126CF04.
#include "engine/NCameraModes_CScriptModuleBase.h"
namespace NCameraModes {
class CScriptModuleCameraOnAStick : public CScriptModuleBase {
public:
    CScriptModuleCameraOnAStick(CThing* thing, const C3DVector& local_rel, const C3DVector& rel_vector);   // 0x007AB450
    virtual void Update();                                        // slot 1, 0x00852400
    virtual bool ResetCameraOnEnd() const;                        // slot 7, 0x007AB4A0
private:
    CThing*   Thing;                                              // +0x4C
    C3DVector LocalRel;                                           // +0x50
    C3DVector RelVector;                                          // +0x5C
    friend struct CScriptModuleCameraOnAStickLayout;
};
struct CScriptModuleCameraOnAStickLayout {
    FABLE_STATIC_ASSERT(sizeof(CScriptModuleCameraOnAStick) == 0x68);
};
}
#endif
