// CAnimSet::AddAnim(short anim, float alpha) -- append an animation index and its transition blend alpha pair (current = last = alpha) to the set and stamp the alpha update frame
// Leaf: AddAnim
// Retail: Fable.exe (TLC, VC7.1) function @ 0x0070D2F0, length 153 bytes (+ int3 padding). __fastcall, `ret 8`.
//         Ego_r.pdb: `?AddAnim@CAnimSet@@QAEXFM@Z`.
// Callees: vector<short>::_M_insert_overflow(pos, x, __true_type, 1, true) @ 0x00710980, vector<CTransitionBlendAlpha>::
//          _M_insert_overflow(pos, x, __true_type, 1, true) @ 0x00710F70, CWorld::GetFrame @ 0x0049D870 (the frame counter
//          the landed SetInternalAlpha 0x0070C280 / UpdateInternalAlphas 0x0070C2C0 use).
// Identity: the manifest label "CThingMovement_SetAnimFrame" is propagated. Retail CAnimSet (Ego_r.pdb minus 4 per 16-byte
//   vector): Anims +0x04 (vector<short>), InternalAlphas +0x10 (vector<CTransitionBlendAlpha>, 8-byte {Current, Last}),
//   FrameInternalAlphasUpdated +0x28 -- the members the landed SetInternalAlpha 0x0070C280 models.
// Shape: two inline STLport push_backs: the short binds straight to the `anim` argument slot (which the empty tag of the
//   overflow call shares), the alpha pair is a CTransitionBlendAlpha(alpha, alpha) temporary in the frame whose two
//   floats are copied as dwords; VC7.1 duplicates the frame-stamp tail into the second overflow branch. The overflow
//   bodies are the visible STLport text of stlport/fable_containers.h, which lets both tags share the dead argument slots as in retail.
#include "stlport/fable_containers.h"
class CWorld { public: static long __fastcall GetFrame(); };          // 0x0049D870
class CTransitionBlendAlpha { public:
    float Current;
    float Last;
    CTransitionBlendAlpha(float current, float last) : Current(current), Last(last) {}
};

class CAnimSet {
public:
    long UpdateMode;                                     // +0x00
    std::vector<short> Anims;                                 // +0x04
    std::vector<CTransitionBlendAlpha> InternalAlphas;        // +0x10
    float CurrentPercentageComplete;                     // +0x1C
    float LastPercentageComplete;                        // +0x20
    float Speed;                                         // +0x24
    unsigned long FrameInternalAlphasUpdated;            // +0x28
    void AddAnim(short anim, float alpha);
};

void CAnimSet::AddAnim(short anim, float alpha)
{
    Anims.push_back(anim);
    InternalAlphas.push_back(CTransitionBlendAlpha(alpha, alpha));
    FrameInternalAlphasUpdated = CWorld::GetFrame();
}
