#ifndef FABLE_ENGINE_C3DORIENTATIONINTERPOLATOR_H
#define FABLE_ENGINE_C3DORIENTATIONINTERPOLATOR_H
// New shared header (chunk 749, row 0x005502E0 NUISystem::CMesh::Draw): Ego_r.pdb C3DOrientationInterpolator, sizeof 0x34
// (RTTI .?AVC3DOrientationInterpolator@@ : CBaseClass): StartOrientation +0x4, EndOrientation +0x1C (CRightHandedSet each).
// Name set: FableWin.pdb ??0..QAE@XZ, ??0..QAE@ABVCRightHandedSet@@0@Z (out of line at 0x005508D0 in the CMesh TU, `ret 8`),
// ??0..QAE@ABV0@@Z, ??1..UAE@XZ. The destructor is inline and empty: every CMesh::Draw temporary is destroyed by a direct
// call of ~CBaseClass 0x0099A2E0.
#include "engine/CBaseClass.h"
#include "engine/CRightHandedSet.h"
class C3DOrientationInterpolator : public CBaseClass {
public:
#ifdef FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_DEFAULT_CTOR_INLINE
    // Opt-in (row 0x00BD92E0): the empty default constructor (FableWin.pdb only, one PDB), expanded in retail: CBaseClass's constructor, then
    // the table 0x01239824 (0x00BD9361..0x00BD9366); both orientations stay as they are.
    C3DOrientationInterpolator() { }
#else
    C3DOrientationInterpolator();
#endif
#ifdef FABLE_RETAIL_EMITTER_CAMERA_ATTACHMENT_PASS29
    C3DOrientationInterpolator(const CRightHandedSet& start, const CRightHandedSet& end)
        : StartOrientation(start), EndOrientation(end) { }
#else
    C3DOrientationInterpolator(const CRightHandedSet& start, const CRightHandedSet& end);
#endif   // 0x005508D0
#ifndef FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_GENERATED_COPY_PASS23
    C3DOrientationInterpolator(const C3DOrientationInterpolator&);
#endif // Both original copy constructor attr0x103 is compiler-generated.
#ifndef FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_IMPLICIT_DTOR
    virtual ~C3DOrientationInterpolator() { }
#else
    // Opt-in (chunk Q28, row 0x00AEB790 CParticleEmitterManager::Create2DEmitter): the destructor is the implicit one (virtual through
    // CBaseClass; FableWin.pdb's ??1C3DOrientationInterpolator@@UAE@XZ is that compiler-generated destructor): the temporary passed to
    // SetOrientation is destroyed by a direct ~CBaseClass 0x0099A2E0 call with no vptr store (0x00AEB80D), which a user-declared
    // `{ }` keeps (`mov [esp+10h],offset vftable`).
#endif
#ifdef FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_PASS22_GETINTERPOLATED
    CRightHandedSet GetInterpolated(float interp)const{return StartOrientation.Interpolate(EndOrientation,interp);}
#endif
    CRightHandedSet StartOrientation;                                    // +0x04
    CRightHandedSet EndOrientation;                                      // +0x1c
#ifdef FABLE_RETAIL_C3DORIENTATIONINTERPOLATOR_GETINTERPOLATED
    // agentC30 (row 0x007E15C0): FableWin.pdb ?GetInterpolated@C3DOrientationInterpolator@@QBE?AVCRightHandedSet@@M@Z, expanded in
    // retail (0x007E17C1..0x007E17E1: CRightHandedSet::Interpolate 0x00A23190 on StartOrientation with EndOrientation). Needs
    // FABLE_RETAIL_CRIGHTHANDEDSET_INTERPOLATE.
    CRightHandedSet GetInterpolated(float t) const { return StartOrientation.Interpolate(EndOrientation, t); }
#endif
};
FABLE_STATIC_ASSERT_AT(26, sizeof(C3DOrientationInterpolator) == 0x34);
#endif
