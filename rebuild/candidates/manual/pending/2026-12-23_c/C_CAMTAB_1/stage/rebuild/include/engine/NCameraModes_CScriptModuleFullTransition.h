#ifndef FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULEFULLTRANSITION_H
#define FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULEFULLTRANSITION_H
// NCameraModes::CScriptModuleFullTransition (kit C_CAMTAB_1, new header): members, access and offsets from the class record of Ego_r.pdb
// (size 0x80); class table 0x01275A44.
#include "engine/NCameraModes_CScriptModuleBase.h"
namespace NCameraModes {
class CScriptModuleFullTransition : public CScriptModuleBase {
public:
    CScriptModuleFullTransition(const C3DVector& start_look_at, const C3DVector& start_pos, const C3DVector& end_look_at,
                                const C3DVector& end_pos, long frames);   // 0x008525F0
    virtual void Update();                                        // slot 1, 0x00852220
    virtual void OnInitLeaf();                                    // slot 8, 0x008521E0 (public in both PDBs)
private:
    C3DVector IncrementForLookAtPoints;                           // +0x4C
    C3DVector Increment;                                          // +0x58
    C3DVector LookAtPos;                                          // +0x64
    C3DVector StartPos;                                           // +0x70
    long      EndFrame;                                           // +0x7C
    friend struct CScriptModuleFullTransitionLayout;
};
struct CScriptModuleFullTransitionLayout {
    FABLE_STATIC_ASSERT(sizeof(CScriptModuleFullTransition) == 0x80);
};
}
#endif
