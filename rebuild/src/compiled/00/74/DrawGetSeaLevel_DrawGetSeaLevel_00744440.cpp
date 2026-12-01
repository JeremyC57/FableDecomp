// CTCPerceiveThing::GetSoundRadius() const -- the perceiver's hearing radius (SoundRadius +0x3C)
// Leaf: ?GetSoundRadius@CTCPerceiveThing@@QBEMXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00744440, 4 bytes: `fld dword ptr [ecx+3Ch] ; ret`.
// NF562 (2026-12-01, F560-11 name fix): was the placeholder ?M@C00744440@@QAEMXZ on a row-local pad model. Identity: Ego_r.pdb
//   ?GetSoundRadius@CTCPerceiveThing@@QBEMXZ (0x00756EC0, the same 4 bytes) and FableWin.pdb (0x017A3CA3 thunk); FableWin's
//   CGameScriptInterface::CanThingBe_Sensed_ByOtherThing (0x02A90CA0) calls GetSoundRadius then GetSmellRadius before std::max, where
//   retail 0x0089C910 calls 0x00744440 then 0x00744450 (and its Heard arm calls 0x00744440 after the Smell arm's 0x00744450).
//   Layout: Ego_r.pdb CTCPerceiveThing SoundRadius +60 (struct_layouts_egor.tsv) = engine/CTCPerceiveThing.h's SMELL branch.
// Form (GOTCHAS nf86 / nf88 / nf402): the landed includer 0x00744FB0 (UpdateHearing) already emits this name as a pick-any COMDAT from
//   the header's in-class body (FABLE_RETAIL_HEARING; pk: EQ at 0x00744440), so a strong out-of-line copy would be an LNK2005 duplicate.
//   The row takes the same in-class body (the define set of the landed 0x00744460 GetGiveUpChaseRadius, plus FABLE_RETAIL_HEARING) and
//   an anonymous-namespace helper takes its address, so this object emits the one pick-any COMDAT every includer emits.
#define FABLE_RETAIL_CTCPERCEIVETHING_SMELL
#define FABLE_RETAIL_HEARING
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CTHING
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCPerceiveThing.h"

namespace {
// Fidelity: scaffolding, not retail: takes the address of the header's inline CTCPerceiveThing::GetSoundRadius so this object emits it
// out of line as a pick-any COMDAT (retail 0x00744440 is that out-of-line copy). Internal to this TU; never called.
float (CTCPerceiveThing::* ReferenceGetSoundRadius())() const
{
    return &CTCPerceiveThing::GetSoundRadius;
}
}
