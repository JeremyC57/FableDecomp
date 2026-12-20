// NPlayerGui::CDrawAbilityButtonsPC::Draw(const CEnginePrimitivePrepareInfo&) -- the PC ability-button drawer draws as its base
// Leaf: ?Draw@CDrawAbilityButtonsPC@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x006571F0: `jmp 0x00651B04` (the qualified CDrawAbilityButtons::Draw, same `this` and argument).
// Name evidence: Ego_r.pdb 0x006993D0 + FableWin.pdb 0x02112730 (the spelling above); retail symbol map tier P1 (vt, cdx: the RTTI vftable of
//   NPlayerGui::CDrawAbilityButtonsPC, the Draw slot). Was the shared made-up free forwarder `Forward` (a group-1 collision with the other
//   gap-scan forwarders) calling `ForwardTarget_00651b04`; the callee is the landed ?Draw@CDrawAbilityButtons@NPlayerGui@@UAEXABVCEnginePrimitivePrepareInfo@@@Z 0x00651B04.
// Class: the guarded opt-in FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONSPC of engine/NPlayerGui_CDrawAbilityButtons.h (the PDB member declarations of
//   CDrawAbilityButtonsPC), with the define set of the landed 0x0064528A. Handed over from LF5 (its probe: RELOCATION_MATCH).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENGINEPERSISTENTPRIMITIVEBASE
#define FABLE_RETAIL_CENGINEPRIMITIVEHANDLE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_HANDLES
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONS_PASS23
#define FABLE_RETAIL_CENGINEPRIMITIVE2DSPRITE_ENUM_CTORS
#include "fable_compiler.h"
#include "engine/CEnginePrimitive2DSprite.h"
#include "engine/CEnginePrimitiveHandle.h"
#include "engine/NPlayerGui_CDrawBase.h"
#define FABLE_RETAIL_NPLAYERGUI_CDRAWABILITYBUTTONSPC
#include "engine/NPlayerGui_CDrawAbilityButtons.h"

void NPlayerGui::CDrawAbilityButtonsPC::Draw(const CEnginePrimitivePrepareInfo& info)
{
    CDrawAbilityButtons::Draw(info);
}
