// CParticleEnvironmentInteraction::GetCameraPos(C3DVector&) const -- the world's game LOD centre when a world is attached, else the stored CameraPos
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) @ 0x0049BDC0, 76 bytes (`ret 4`). CParticleEnvironmentInteraction vtable 0x0122ED8C slot 6.
// Callees: CWorld::GetGameLODCentre() const @ CWorld vtable slot 8 (`call [eax+20h]`, returns a C3DVector through
// the hidden pointer into the 12-byte frame).
// Shape: PDB layout (PWorld +4, WindVelocity +8, WindActive +0x14, CameraPos +0x15): the class is byte-packed, so
// the stored position is read unaligned through `add ecx,15h`. The result is an out reference (eax is not the
// result pointer at the exit), copied dword by dword from the call's temporary or from CameraPos.
#include "engine/C3DVector.h"

class CWorld { public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03();
    virtual void v04(); virtual void v05(); virtual void v06(); virtual void v07();
    virtual C3DVector GetGameLODCentre() const;      // slot 8 (+0x20)
};

// NF484 class port (2026-11-28, route B-nobase / R483-1): the base is the shared NParticleEngine::CAEnvironmentInteraction (its engine header under the landed
// define block below, copied from the landed includer 00/41/CCountedPointer_DeleteData_00419086.cpp). CParticleEnvironmentInteraction stays the row's local retail-offset model, now derived
// from it; the fields it modelled for the base's bytes (+0 .. sizeof(base)) are dropped, so its override is virtual (the
// Ego_r / FableWin U spelling of the self).
#include "engine/CAEnvironmentInteraction.h"

#pragma pack(push, 1)
struct CParticleEnvironmentInteraction : public NParticleEngine::CAEnvironmentInteraction  {
    CWorld*   PWorld;                                // +0x04
    C3DVector WindVelocity;                          // +0x08
    bool      WindActive;                            // +0x14
    C3DVector CameraPos;                             // +0x15
    void GetCameraPos(C3DVector& pos) const;
};
#pragma pack(pop)

void CParticleEnvironmentInteraction::GetCameraPos(C3DVector& pos) const
{
    if (PWorld)
        pos = PWorld->GetGameLODCentre();
    else
        pos = CameraPos;
}