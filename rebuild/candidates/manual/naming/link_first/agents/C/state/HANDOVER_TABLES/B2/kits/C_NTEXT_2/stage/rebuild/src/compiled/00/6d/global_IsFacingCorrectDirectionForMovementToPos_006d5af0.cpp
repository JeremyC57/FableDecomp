// IsFacingCorrectDirectionForMovementToPos(const CThingAICreature& creature, const CBrainOutput& output, const CTCLook& look, const C3DVector& pos) -- true unless the main animation is of type 7
// Leaf: ?IsFacingCorrectDirectionForMovementToPos@?A0xf643d1dd@@YI_NABVCThingAICreature@@ABVCBrainOutput@@ABVCTCLook@@ABVC3DVector@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006D5AF0, 91 bytes, `__fastcall`, `ret 8`. Callers: 0x006D5F08 and 0x006D6014.
// Name: Ego_r.pdb and FableWin.pdb, a function of the file (unnamed namespace).
// Shape: the result of PeekTC is not tested, so without the component the unset pointer is read. The pointer behind the function only keeps
//   the unused function in the object.
// Callees: the const LowerBound of the interface map 0x004365B0 (PeekTC is expanded), CTCAnimationComplex::PeekAnimation 0x0070B470.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CCLASS
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CTHING_GETTC_EXPANDED
#define FABLE_RETAIL_CTHINGPHYSICAL
#define FABLE_RETAIL_CTHINGGAMEOBJECT
#define FABLE_RETAIL_CTHINGCREATUREBASE
#define FABLE_RETAIL_CTHINGAICREATURE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_C3DVECTOR
#define FABLE_RETAIL_CTCANIMATIONCOMPLEX_PEEKANIMATION_DECL
#define FABLE_RETAIL_CANIMSET_TYPE
#define FABLE_RETAIL_CANIMATETHING_MAINANIM
#define FABLE_RETAIL_CANIMATETHING_UPDATEANIMATION
#include "fable_string.h"
#include "engine/CThing.h"
#include "engine/CThingAICreature.h"
#include "engine/CAnimateThing.h"
#include "engine/CTCAnimationComplex.h"
class CBrainOutput;
class CTCLook;
class C3DVector;
namespace {
bool FABLE_FASTCALL IsFacingCorrectDirectionForMovementToPos(const CThingAICreature& creature, const CBrainOutput& output,
                                                             const CTCLook& look, const C3DVector& pos)
{
    const CTCAnimationComplex* tc_animation;
    creature.PeekTC(TCI_ANIMATION, &tc_animation);
    return tc_animation->PeekAnimation().GetMainAnimType() != 7 ? true : false;
}
}
bool (FABLE_FASTCALL* g_pIsFacingCorrectDirectionForMovementToPos)(const CThingAICreature&, const CBrainOutput&, const CTCLook&, const C3DVector&)
    = &IsFacingCorrectDirectionForMovementToPos;
