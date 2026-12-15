// Leaf: ?FrameUpdate@CEnvironmentSpellEffectInterpolator@@QAEXXZ
// CEnvironmentSpellEffectInterpolator::FrameUpdate() -- process the screen-effect priority stacks, then publish the four current records to
// the spell-effect interface (interpolated: the PrevFrame slots keep last frame's values).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006B8640, 233 bytes. Name: Ego_r.pdb 0x006F4600 ?FrameUpdate@CEnvironmentSpellEffectInterpolator@@QAEXXZ
//   (Environment_Spell_Effect_Interpolator.obj); caller CEnvironment::Update 0x006B3FF0.
// Callees (PLAN3 G07, PDB spellings; this row used to bind made-up global-scope ones):
//   NScreenEffect::CScreenEffectPriorityStack::Process 0x00880E50 (Ego_r 0x008C2D60 / FableWin 0x02A59D20; was FrameUpdate@CScreenEffectPriorityStack@@),
//   CEnvironmentSpellEffectInterface::SetRadialBlurParams(const CRadialBlurParams&, bool) 0x00884E90,
//   SetRadialBlurPositionParams(const CRadialBlurPositionParams&, bool) 0x00884F60,
//   SetDisplacementMonochromeEffectColour(const CRGBFloatColour&, bool) 0x00884F90 (was SetDisplacementParams(const CDisplacementParams&, bool)),
//   SetScreenFilterParams(const CScreenFilterParams&, bool) 0x00884FE0 (records nested in CEnvironmentSpellEffectInterface, `@1@`).
// Layout: engine/CEnvironmentSpellEffectInterpolator.h (SpellInterface +0x04, ScreenEffectPriorityStack +0x90) over the FULL stack
//   (engine/NScreenEffect_CScreenEffectPriorityStack.h: current records +0x1C / +0x4C / +0x84 / +0xAC of the stack); the four records are
//   copied out through the FableWin.pdb inline accessors GetCurrentRadialBlurParams / GetCurrentRadialBlurPosParams /
//   GetCurrentDisplacementParams / GetCurrentScreenFilterParam and passed with `interpolate` true.
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_FRAMEUPDATE
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERFACE_SETTERS
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_FULL
#define FABLE_RETAIL_CSCREENEFFECTPRIORITYSTACK_CURRENTPARAMS
#define FABLE_RETAIL_STLP_LIST
#include "stlport/fable_containers.h"
#include "stlport/fable_map.h"
#include "engine/CEnvironmentSpellEffectInterface.h"
#include "engine/NScreenEffect_CScreenEffectPriorityStack.h"
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void CEnvironmentSpellEffectInterpolator::FrameUpdate()
{
    ScreenEffectPriorityStack.Process();
    SpellInterface->SetRadialBlurParams(ScreenEffectPriorityStack.GetCurrentRadialBlurParams(), true);
    SpellInterface->SetRadialBlurPositionParams(ScreenEffectPriorityStack.GetCurrentRadialBlurPosParams(), true);
    SpellInterface->SetDisplacementMonochromeEffectColour(ScreenEffectPriorityStack.GetCurrentDisplacementParams(), true);
    SpellInterface->SetScreenFilterParams(ScreenEffectPriorityStack.GetCurrentScreenFilterParam(), true);
}
