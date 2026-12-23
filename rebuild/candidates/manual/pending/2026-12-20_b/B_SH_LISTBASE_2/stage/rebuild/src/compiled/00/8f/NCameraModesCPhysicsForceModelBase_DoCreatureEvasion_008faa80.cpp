// NCameraModes::CPhysicsForceModelBase::DoCreatureEvasion() -- potential-field push away from the owner creature: the creature point (focal X/Y at the camera height) is sampled 1/distance around the camera position and the scaled gradient is returned
// Leaf: ?DoCreatureEvasion@CPhysicsForceModelBase@NCameraModes@@QAE?AVC3DVector@@XZ
// Plan phase 4 (2026-11-05), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x008FAA80, 417 bytes, `ret 4` (C3DVector by hidden pointer).
// Fidelity: cast, not retail: GetObservedThing() returns the PDB `const CThingGameObject*`, forward-declared here because this row
//   includes the non-retail CThing.h; the call site reaches CThing::GetPos through a C-style cast to the CThing base (offset 0, same
//   bytes). Advisor decision (owner delegated, nf157); the port onto engine/CThingGameObject.h is queued.
// Callees: 0x0084F1B0 (the owner's thing; manifest label "_Cons_val<...>" propagated), CTCGraphicAppearance::GetCameraFocalPos
//   0x004C12D0 (thing +0x64), malloc 0x00BFEA0E (list header and node, 0x14 bytes), ~_List_base<C3DVector> 0x0048CA60
//   (manifest "SortTreeRecursively"). Constants: offsets table 0x013893AC {0, X, Y, Z}, 0.1f 0x0122EE58, 50.0f 0x0124E7F8,
//   10.0f 0x01237F0C.
// Shape: the creature point pushed into the local list is C3DVector(focal.X, focal.Y, position.Z) (retail reads the node's
//   Z straight from the position local); C3DVector has a user member-wise copy ctor (the x87 sample sums then spill to
//   frame temporaries as retail), and ~_List_base<C3DVector> has a visible body that is not inlined (the shared header's switch), the
//   retail clear-and-free walk, so VC7.1 knows the list header does not escape and keeps it in esi after push_back.
// Layout: retail Owner +0xA4 (PDB +0xEC: each CPhysicsCollisionPointsObject is 0x18 bytes narrower in retail).
extern "C" void* __cdecl malloc(unsigned int size); // 0x00BFEA0E
extern "C" void __cdecl free(void* p);              // 0x00BFEA14
float __cdecl sqrtf_(float);
#include "engine/C3DVector.h"
float Sqrt(float x);
#pragma intrinsic(sqrt)
extern "C" double __cdecl sqrt(double);
inline float Magnitude(const C3DVector& v) { return (float)sqrt(v.Z * v.Z + v.Y * v.Y + v.X * v.X); }

#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_LIST_BASE_DTOR_VISIBLE_NOINLINE   // ~_List_base<C3DVector> 0x0048CA60, called with a visible body
#include "stlport/fable_containers.h"

extern const C3DVector g_EvasionSampleOffsets[4];  // 0x013893AC: 0, X, Y, Z
namespace NGraphicAppearance {
struct CTCGraphicAppearance {
    C3DVector GetCameraFocalPos(float t) const;    // 0x004C12D0
};
}
using NGraphicAppearance::CTCGraphicAppearance;
class CThing { public:
    unsigned char         _pad00[0x64];
    CTCGraphicAppearance* Appearance;              // +0x64
};
// Naming (NF157, 2026-11-20; PRIORITY q5037): in place in the row's local NCameraModes::CBase: the 0x0084F1B0 call is
//   Ego_r.pdb 0x00846960 / FableWin.pdb 0x02883590 ?GetObservedThing@CBase@NCameraModes@@QBEPBVCThingGameObject@@XZ (the self row's leaf; was the
//   stand-in ?GetThing@CBase@NCameraModes@@QBEPAVCThing@@XZ). Owner is CBase* in Ego_r.pdb (CPhysicsForceModelBase +0xEC). CThingGameObject is only
//   forward-declared (its header needs the retail CThing chain; this row keeps its local CThing), so the result is converted to the CThing base
//   (single inheritance, offset 0).
class CThingGameObject;
namespace NCameraModes {
class CBase { public:
    const CThingGameObject* GetObservedThing() const;   // 0x0084F1B0 (Ego_r / FableWin)
};
class CPhysicsState { public:
    C3DVector Position;                            // +0x00
};
class CPhysicsForceModelBase { public:
    virtual void v00();
    CPhysicsState* LinkedState;                    // +0x04
    unsigned char  _pad08[0xa4 - 0x08];
    CBase*         Owner;                          // +0xa4 (PDB +0xEC)
    C3DVector DoCreatureEvasion();
};

C3DVector CPhysicsForceModelBase::DoCreatureEvasion()
{
    const CThing* thing = (const CThing*)Owner->GetObservedThing();
    C3DVector focal = thing->Appearance->GetCameraFocalPos(1.0f);
    C3DVector position = LinkedState->Position;
    std::list<C3DVector> creatures;
    creatures.push_back(C3DVector(focal.X, focal.Y, position.Z));
    float potential[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
    for (std::list<C3DVector>::iterator it = creatures.begin(); it != creatures.end(); ++it) {
        for (long i = 0; i < 4; ++i) {
            C3DVector sample = g_EvasionSampleOffsets[i] * 0.1f + position;
            potential[i] += 50.0f / Magnitude(sample - *it);
        }
    }
    return C3DVector((potential[1] - potential[0]) * 10.0f, (potential[2] - potential[0]) * 10.0f, (potential[3] - potential[0]) * 10.0f);
}
}