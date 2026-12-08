// CTCCrateStack::FillStacks(const CTCVillage& tc_village, long type) -- collect the village markers whose crate stack has the given type, then fill each one's stack with one or two crates at the marker's position, along its physics forward vector
// Leaf: ?FillStacks@CTCCrateStack@@SIXABVCTCVillage@@J@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x007B6B10, 333 bytes, public static __fastcall (tc_village in ecx, type in edx), plain `ret`.
// Shape: FableWin.pdb /Od 0x026E8A00 statement for statement (Ego_d tc_crate_stack.obj locals tc_village, type, crate_stacks,
//   crate_stack, tc_physics, tc_crate_stack); FableWin's debug ASSERT on the crate-stack GetTC is compiled out in the release build.
// Callees: std::copy_if 0x007B7140 (landed row; Lionhead's, __fastcall, hidden result), CBaseIntelligentPointer::GetPItem 0x00A01B50,
//   CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound 0x0040F020 (the inline GetTC<CTCCrateStack> / GetTC<CTCPhysicsBase>),
//   CTCPhysicsBase::GetRHSet() const (vtable +0x120), CWorld::GetWorldSeed 0x0049D810, GFROR13 0x00497890 (inline GFRandom(2, seed)),
//   CThing::GetPos 0x004C73D0, CTCCrateStack::FillStack 0x007B6810, the markers' virtual destructors and free (the vector teardown).
// Header opt-ins: new add-only FABLE_RETAIL_CTCCRATESTACK_FILLSTACKS (the static declaration); the rest existing.
// Grade: RELOCATION_MATCH (b1208 run 20)
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGMARKER
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_CTCPHYSICSBASE_STATTYPE
#define FABLE_RETAIL_CTCCRATESTACK
#define FABLE_RETAIL_CTCCRATESTACK_FILLSTACK
#define FABLE_RETAIL_CTCCRATESTACK_FILLSTACKS
#define FABLE_RETAIL_CTCVILLAGE
#define FABLE_RETAIL_CTCVILLAGE_PEEKMARKERS_PASS27
#define FABLE_RETAIL_STLP_LIST
#define FABLE_RETAIL_STLP_BACK_INSERTER
#define FABLE_RETAIL_CMAINGAMECOMPONENT
#define FABLE_RETAIL_CMAINGAMECOMPONENT_GETWORLD
#define FABLE_RETAIL_CWORLD
#include "rebuild_abi.h"
#include "stlport/fable_containers.h"
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CRightHandedSet.h"
#include "engine/CThing.h"
#include "engine/CThingMarker.h"
#include "engine/CIntelligentPointer.h"
#include "engine/CTCPhysicsBase.h"
#include "engine/CTCVillage.h"
#include "engine/CTCCrateStack.h"
#include "engine/CWorld.h"
#include "engine/CMainGameComponent.h"
#include "engine/GFRandom.h"

// The TU's marker filter (FableWin.pdb ??0IsCrateStackOfType@@QAE@J@Z / ??RIsCrateStackOfType@@QBE_NV?$CIntelligentPointer@VCThingMarker@@@@@Z;
// Ego_r.pdb struct IsCrateStackOfType, 4 bytes: long Type +0). The operator() body is the landed copy_if row 0x007B7140's.
class IsCrateStackOfType {
public:
    IsCrateStackOfType(long type) : Type(type) { }
    bool operator()(CIntelligentPointer<CThingMarker> marker) const;
private:
    long Type;
};

namespace std {
// Lionhead's copy_if (FableWin.pdb ??$copy_if@...@std@@YI...; out of line at 0x007B7140, __fastcall, the result through a hidden pointer).
template<class _InputIter, class _OutputIter, class _Predicate>
_OutputIter FABLE_FASTCALL copy_if(_InputIter first, _InputIter last, _OutputIter result, _Predicate pred);
}

void FABLE_FASTCALL CTCCrateStack::FillStacks(const CTCVillage& tc_village, long type)
{
    std::vector<CIntelligentPointer<CThingMarker> > crate_stacks;
    std::copy_if(tc_village.PeekVillageMarkers().begin(), tc_village.PeekVillageMarkers().end(), std::back_inserter(crate_stacks),
                 IsCrateStackOfType(type));
    for (std::vector<CIntelligentPointer<CThingMarker> >::iterator crate_stack = crate_stacks.begin(); crate_stack != crate_stacks.end(); ++crate_stack) {
        CTCCrateStack* tc_crate_stack;
        (*crate_stack)->GetTC(&tc_crate_stack);
        CTCPhysicsBase* tc_physics;
        (*crate_stack)->GetTC(&tc_physics);
        tc_crate_stack->FillStack(GFRandom(2, CMainGameComponent::Get()->GetWorld().GetWorldSeed()) + 1, (*crate_stack)->GetPos(),
                                  tc_physics->GetRHSet().GetForward());
    }
}