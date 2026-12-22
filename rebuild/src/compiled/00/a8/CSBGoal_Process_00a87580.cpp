// CSBGoal::Process(const CSteeringAgent*) -- steer towards the goal, cutting the corner toward the next goal when close
// Leaf: ?Process@CSBGoal@@UAE_NPBVCSteeringAgent@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00A87580, 383 bytes, `ret 4`, virtual.
// Identity: slot 1 of vftable 0x0129CC34, RTTI .?AVCSBGoal@@.
// Name: the spelling is in Ego_r.pdb and FableWin.pdb. Was ?Process@CSBGoalImpl@@QAE_NABVCSteeringAgent@@@Z, on a file-local class CSBGoalImpl (GEN5, 2026-12-22, kit GEN_CSB_1).
// Callees: CNavigatorExternalInterface slot 8 (+0x20) GetPosition (by-value C2DVector, hidden result pointer), C2DVector::Normalise 0x00A14540.
// Globals: the steering-disabled flag byte 0x013D2D55 and the minimum goal distance float 0x013D2D64 (descriptive names; no PDB data name).
// Shape: the shared header classes. The goal-present arm comes first; the distance is the minimum of the four bests clamped up to the global; Output is
//   assigned from a CKinematic temporary built from C2DVector(0, 0) (store and reload through the frame). No local helper is needed.
#include <math.h>
#define FABLE_RETAIL_C2DVECTOR
#define FABLE_RETAIL_C2DVECTOR_NORMALISE
#define FABLE_RETAIL_CSB
#define FABLE_RETAIL_CSB_TABLES
#define FABLE_RETAIL_CSTEERINGAGENT_ACCESSORS
#define FABLE_RETAIL_STEER_KINEMATIC_CONSTRUCTOR_PASS29
#include "engine/CSBGoal.h"
#include "engine/CNavigatorExternalInterface.h"
#include "engine/CSteeringAgent.h"

extern bool g_SteeringDisabled;                   // 0x013D2D55
extern float g_MinGoalDistance;                   // 0x013D2D64

bool CSBGoal::Process(const CSteeringAgent* agent)
{
    if (g_SteeringDisabled) {
        Output = CKinematic(C2DVector(0.0f, 0.0f));
        return true;
    }
    if (Goal != 0) {
        C2DVector toGoal = *Goal - agent->GetPosition();
        float d = *BestDistLeft;
        if (d > *BestDistRight) d = *BestDistRight;
        if (d > *BestNextDistLeft) d = *BestNextDistLeft;
        if (d > *BestNextDistRight) d = *BestNextDistRight;
        if (d < g_MinGoalDistance) d = g_MinGoalDistance;
        float lenSq = toGoal.GetSquaredMagnitude();
        if (lenSq < d * d) {
            float remain = d - (float)sqrt(lenSq);
            C2DVector next = *NextGoal - *Goal;
            next.Normalise();
            toGoal = toGoal + next * remain;
        }
        toGoal.Normalise();
        Output = CKinematic(toGoal);
        return true;
    }
    Output = CKinematic(C2DVector(0.0f, 0.0f));
    return true;
}
