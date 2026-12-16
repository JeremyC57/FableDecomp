// CEngineInternalPrimitiveAnimatedMesh::SetAnimation(const SAnimationState&) -- copy the animation interpolator (+0x70), the two vectors (+0x88 / +0x94) and the orientation interpolator (+0xa0) from the state record
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BCFC50, length 85 bytes.
// Callees: C3DAnimationInterpolator::operator= @ 0x00BD85F0 (member +0x70 from record +0), C3DOrientationInterpolator::operator= @ 0x006B0E00 (member +0xa0
// from record +0x30). Shape: the two C3DVector assignments are the engine's memberwise operator= (three dword moves through a re-based `lea` on both
// sides), the record pointer stays in edi. No PDB layout for the animated mesh; member names are descriptive.
// Leaf: ?SetAnimation@CEngineInternalPrimitiveAnimatedMesh@@UAEXABVCEnginePrimitiveAnimation@@@Z
// Name fix (PLAN3 S2_E2X, RTTI vtable slot + Ego_r.pdb / FableWin.pdb): the member is virtual in retail (its vftable slot, RTTI class CEngineInternalPrimitiveAnimatedMesh);
//   the local model declares it public virtual, taking the PDB `const CEnginePrimitiveAnimation&` (forward-declared; read through the row's SAnimationState view), with the vptr word taking the first 4 bytes of the old leading pad (same layout).
class C3DAnimationInterpolator { public:
    unsigned char _body[0x18];
    C3DAnimationInterpolator& operator=(const C3DAnimationInterpolator& other);   // 0x00BD85F0
};

class C3DOrientationInterpolator { public:
    unsigned char _body[0x10];
    C3DOrientationInterpolator& operator=(const C3DOrientationInterpolator& other);   // 0x006B0E00
};

#include "engine/C3DVector.h"

struct SAnimationState {
    C3DAnimationInterpolator   m_animation;        // +0x00
    C3DVector                  m_position;         // +0x18
    C3DVector                  m_scale;            // +0x24
    C3DOrientationInterpolator m_orientation;      // +0x30
};

class CEnginePrimitiveAnimation;                   // the PDB parameter type (forward declaration)
class CEngineInternalPrimitiveAnimatedMesh { public:
    unsigned char              _pad[0x6c];
    C3DAnimationInterpolator   m_animation;        // +0x70
    C3DVector                  m_position;         // +0x88
    C3DVector                  m_scale;            // +0x94
    C3DOrientationInterpolator m_orientation;      // +0xa0
    virtual void SetAnimation(const CEnginePrimitiveAnimation& animation);
};

void CEngineInternalPrimitiveAnimatedMesh::SetAnimation(const CEnginePrimitiveAnimation& animation)
{
    const SAnimationState& state = reinterpret_cast<const SAnimationState&>(animation);
    m_animation = state.m_animation;
    m_position = state.m_position;
    m_scale = state.m_scale;
    m_orientation = state.m_orientation;
}