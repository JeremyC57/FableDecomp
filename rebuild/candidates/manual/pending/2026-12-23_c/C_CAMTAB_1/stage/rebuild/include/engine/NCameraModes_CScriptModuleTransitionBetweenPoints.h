#ifndef FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULETRANSITIONBETWEENPOINTS_H
#define FABLE_ENGINE_NCAMERAMODES_CSCRIPTMODULETRANSITIONBETWEENPOINTS_H
// NCameraModes::CScriptModuleTransitionBetweenPoints (kit C_CAMTAB_1, new header): members, access and offsets from the class record of Ego_r.pdb
// (size 0x90); class table 0x012759F4.
#include "engine/NCameraModes_CScriptModuleBase.h"
namespace NCameraModes {
class CScriptModuleTransitionBetweenPoints : public CScriptModuleBase {
public:
    CScriptModuleTransitionBetweenPoints(const CThing& look_at_thing, const C3DVector& start_pos, const C3DVector& end_pos, long world_frames,
                                         float fov);              // 0x00852D90
    CScriptModuleTransitionBetweenPoints(const C3DVector& start_look_at, const C3DVector& end_look_at, const C3DVector& start_pos,
                                         const C3DVector& end_pos, long world_frames, float fov);   // 0x00852510
    CScriptModuleTransitionBetweenPoints(const C3DVector& look_at_pos, const C3DVector& start_pos, const C3DVector& end_pos, long world_frames,
                                         float fov);              // 0x008524C0
    virtual void Update();                                        // slot 1, 0x00853580
    virtual bool IsFinished() const;                              // slot 2, 0x00852090
    virtual bool GetModuleFOV(float& fov) const;                  // slot 5, 0x00854340
protected:
    virtual void OnInitLeaf();                                    // slot 8, 0x00852040
private:
    void SetUpTransitionCamera(const C3DVector& start_look_at, const C3DVector& end_look_at, const C3DVector& start_pos,
                               const C3DVector& end_pos, long world_frames, float fov);   // 0x00851ED0
    CIntelligentPointer<const CThing> PThing;                     // +0x4C
    C3DVector                         Increment;                  // +0x54
    C3DVector                         LookAtIncrement;            // +0x60
    C3DVector                         LookAtPos;                  // +0x6C
    C3DVector                         StartPos;                   // +0x78
    long                              EndFrame;                   // +0x84
    float                             FOV;                        // +0x88
    bool                              PreventSelfTermination;     // +0x8C
    friend struct CScriptModuleTransitionBetweenPointsLayout;
};
struct CScriptModuleTransitionBetweenPointsLayout {
    FABLE_STATIC_ASSERT(sizeof(CScriptModuleTransitionBetweenPoints) == 0x90);
};
}
#endif
