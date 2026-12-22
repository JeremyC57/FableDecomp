#ifndef FABLE_ENGINE_CPARTICLEENVIRONMENTINTERACTION_H
#define FABLE_ENGINE_CPARTICLEENVIRONMENTINTERACTION_H
// Rows 0x00419300 (scalar deleting destructor) and 0x004174F1 (CMainGameComponent::InitParticleEngine, which builds one).
// RTTI .?AVCParticleEnvironmentInteraction@@ : NParticleEngine::CAEnvironmentInteraction, vftable 0x0122ED8C, 7 slots. FableWin.pdb type record:
//   size 0x24, PWorld +4, WindVelocity +8, WindActive +0x14, CameraPos +0x15 (unaligned), destructor compiler-generated.
// The packing covers the members only; the three bytes behind CameraPos are written out so that the size is the record's 0x24.
#include "rebuild_abi.h"
#include "engine/C3DVector.h"
#include "engine/CAEnvironmentInteraction.h"
class CWorld;
class CCharString;
#pragma pack(push, 1)
class CParticleEnvironmentInteraction : public NParticleEngine::CAEnvironmentInteraction {
public:
    CParticleEnvironmentInteraction(const CWorld& world) : PWorld(&world) { }   // Ego_r.pdb ??0..@@QAE@ABVCWorld@@@Z, inline in retail
    virtual bool IsParticleCollidingAt(const C3DVector&, const C3DVector&, const bool, C3DVector&, C3DVector&, bool&) const;   // slot 1 0x0049BE90
    virtual C3DVector GetWindVelocity() const;                                  // slot 3 0x0049BE10
    virtual void GetCameraPos(C3DVector&) const;                                // slot 6 0x0049BDC0
    const CWorld* PWorld;                                                       // +0x04
    C3DVector     WindVelocity;                                                 // +0x08
    bool          WindActive;                                                   // +0x14
    C3DVector     CameraPos;                                                    // +0x15
    unsigned char _pad_0x21[3];                                                 // +0x21
};
#pragma pack(pop)
FABLE_STATIC_ASSERT(sizeof(CParticleEnvironmentInteraction) == 0x24);
#endif // FABLE_ENGINE_CPARTICLEENVIRONMENTINTERACTION_H
