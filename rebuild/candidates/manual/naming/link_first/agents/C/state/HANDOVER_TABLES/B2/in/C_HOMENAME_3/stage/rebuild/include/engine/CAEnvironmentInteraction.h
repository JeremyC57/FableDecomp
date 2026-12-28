#ifndef FABLE_ENGINE_CAENVIRONMENTINTERACTION_H
#define FABLE_ENGINE_CAENVIRONMENTINTERACTION_H
#include "engine/C3DVector.h"
#include "fable_string.h"
// Layout: both original PDB type records and donor Update02F3F4C0;
// native B0DC20 member accesses use the original retail container sizes.
namespace NParticleEngine {
class CAEnvironmentInteraction {
public:
#ifdef FABLE_RETAIL_CAENVIRONMENTINTERACTION_INLINE_DTOR
 // Opt-in (rows 0x00415D10, 0x00419300, 0x004174F1): the empty destructor is inline in retail: the deleting destructors 0x00415D10 and
 // 0x00419300 (CParticleEnvironmentInteraction) store the vftable 0x0122ED10 themselves.
 virtual ~CAEnvironmentInteraction(){}
#else
 virtual ~CAEnvironmentInteraction();
#endif
 virtual bool IsParticleCollidingAt(const C3DVector&,const C3DVector&,const bool,C3DVector&,C3DVector&,bool&)const=0;
 virtual bool IsWindActive()const;
 virtual C3DVector GetWindVelocity()const=0;
 virtual C3DVector GetGravityVector()const;
 virtual C3DVector GetVectorParam(const CCharString&)const;
 virtual void GetCameraPos(C3DVector&)const=0;
};
#ifdef FABLE_RETAIL_CAENVIRONMENTINTERACTION_GET
// Opt-in (row 0x00AECF90): Ego_r.pdb and FableWin.pdb ?GetEnvironmentInteraction@NParticleEngine@@YIAAVCAEnvironmentInteraction@1@XZ. Declaration only.
CAEnvironmentInteraction& FABLE_FASTCALL GetEnvironmentInteraction();       // 0x00AEAB10
#endif
}
#endif
