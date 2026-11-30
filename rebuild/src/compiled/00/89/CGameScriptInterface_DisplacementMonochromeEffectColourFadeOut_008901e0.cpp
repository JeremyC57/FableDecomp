// CGameScriptInterface::DisplacementMonochromeEffectColourFadeOut(float time, void* handle) const -- the world environment's spell-effect interpolator, a tail jump
// Leaf: ?DisplacementMonochromeEffectColourFadeOut@CGameScriptInterface@@UBEXMPAX@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x008901E0, 17 bytes: `mov eax,[ecx+4] ; mov ecx,[eax+18h] ; mov ecx,[ecx+1964h] ; jmp 0x006B8390`.
// NF558 (2026-11-30, NAME_FIX; T3 nf324 / nf431): the self was the free stand-in
//   ?CGameScriptInterface_DisplacementMonochromeEffectColourFadeOut@@YIPAXPAX0HHH@Z; the retail RTTI vftable placement of
//   CGameScriptInterface (slot 674, vtable 0x01260F0C) names ?DisplacementMonochromeEffectColourFadeOut@CGameScriptInterface@@UBEXMPAX@Z
//   (Ego_r 0x008CCFF0 / FableWin 0x02A74DD0, both `ret 8`: the label's float + pointer). Ported in the landed sibling 0x008901A0's form:
//   FableWin's /Od body calls ?GetEnvironment@CWorld@@QAEAAVCEnvironment@@XZ (World +0x18), the inline
//   ?GetSpellEffectInterpolator@CEnvironment@@QAEAAVCEnvironmentSpellEffectInterpolator@@XZ (+0x1964), then
//   ?DisplacementMonochromeEffectColourFadeOut@CEnvironmentSpellEffectInterpolator@@QAEXMPAX@Z (retail 0x006B8390, the jmp target;
//   declared by FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_SCRIPTFORWARDS); was the stand-in callee ?Effect_ColourFadeOut@@YIPAXPAX0HHH@Z.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CWORLD
#define FABLE_RETAIL_CENVIRONMENT_SPELLEFFECTINTERPOLATOR
#define FABLE_RETAIL_CENVIRONMENTSPELLEFFECTINTERPOLATOR_SCRIPTFORWARDS
#include "engine/CGameScriptInterface.h"
#include "engine/CWorld.h"
#include "engine/CEnvironment.h"
#include "engine/CEnvironmentSpellEffectInterpolator.h"

void CGameScriptInterface::DisplacementMonochromeEffectColourFadeOut(float time, void* handle) const
{
    World->PEnvironment_ptr->GetSpellEffectInterpolator().DisplacementMonochromeEffectColourFadeOut(time, handle);
}
