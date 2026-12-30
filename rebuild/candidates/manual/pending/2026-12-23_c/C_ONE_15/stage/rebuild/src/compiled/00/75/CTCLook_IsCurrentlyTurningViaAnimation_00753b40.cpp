// CTCLook::IsCurrentlyTurningViaAnimation() -- true when the owner's interface-90 component reports a state of kind 7 whose list is non-empty and whose +0x51 bit 1 is clear
// NF93 (q11256): CTCLook::IsCurrentlyTurningViaAnimation is const (Ego_r.pdb / FableWin.pdb ?IsCurrentlyTurningViaAnimation@CTCLook@@QBE_NXZ,
//   engine/CTCLook.h); the local declaration respelled const.
// Plan phase 3 (2026-11-04), CVectorMap wave: the local CVectorMap / CKeyPairCompareLess / CArray / STLport stand-ins replaced by the shared engine/CVectorMap.h (Ego_r: CVectorMap<K,V,CompareType> derives CArray<pair<K,V> >, Compare +0x0C, Dirty +0x0D); map ends read through the inherited end(). Also: map pointer made const (the row grades the const LowerBound).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00753B40, length 95 bytes.
// Callees: CVectorMap<ETCInterfaceType, CTCBase*>::LowerBound @ 0x004365B0 (the interface-map search), the component's
// accessor @ 0x0070B470 (`return [this+0Ch]`; the manifest's CWorld::DrawGetEnvironment is propagated).
// Shape: the thing's inline GetInterface(type, &out) of the landed 0x007504E0 / 0x0075D940 family with type 90 (word 2,
// bit 26: `test [eax+28h],4000000h`; key 5Ah in the `push ecx` frame slot). The bool result is ignored, so the absent
// path reads the uninitialised out word from the same slot (`mov eax,[esp]`) -- the out pointer must NOT be
// initialised. The state test is an `&&` chain with two exits (`mov al,1` / `xor al,al`).
// Layout: retail CThing has the interface bitset at +0x20 and the vector map at +0x44 (landed relatives); CTCBase owner at +4.
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/00753b40 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?IsCurrentlyTurningViaAnimation@CTCLook@@QBE_NXZ
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTCPHYSICSBASE
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CLOOKDEF
#define FABLE_RETAIL_C3DVECTOR_NOT_EQUAL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_FULL
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMSET_STRAFE_ACCESSORS_PASS24
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#define FABLE_RETAIL_CMODESTRAFE_ANIMUPDATE_PASS32
#define FABLE_RETAIL_CANIMSET_STRAFE_FINISHED_INLINE
namespace NCreatureMode { class CModeStrafe; }
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHING_COMPONENT_QUERY_PASS27
#include "engine/CTCAnimationComplex.h"
#include "engine/CTCLook.h"

bool CTCLook::IsCurrentlyTurningViaAnimation() const
{
    const CTCAnimationComplex* animation;
    ParentThing->PeekTC(TCI_ANIMATION, &animation);
    const CAnimateThing& current = animation->PeekAnimation();
    if (current.PeekMainAnim().GetType() == 7 && !current.IsMainAnimFinished())
        return true;

    return false;
}
