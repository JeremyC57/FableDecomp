// CTCPhysicalShieldSpell::CancelForCutscene() -- once per cutscene: mark the shield cancelled for the cutscene and stop its looping sound
// Leaf: ?CancelForCutscene@CTCPhysicalShieldSpell@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0079E500, 21 bytes, thiscall, plain `ret`.
// Identity (WN2B, wfn2 2026-12-01): the body reads CTCPhysicalShieldSpell's CutSceneCancelled (+0x46) and LoopingSound (+0x40) at the
//   engine/CTCPhysicalShieldSpell.h offsets (both PDBs, sizeof 84) and calls the protected ?StopSound@CTCPhysicalShieldSpell@@IAEXK@Z
//   0x0079DDB0 with `this` still in ecx; Ego_r.pdb / FableWin.pdb ?CancelForCutscene@CTCPhysicalShieldSpell@@QAEXXZ is the tracker's
//   PDB spelling for 0x0079E500 (the counterpart of the landed ResumeForCutscene 0x0079E520). Was the stand-in
//   ?UninitWindow@CSystemManager@@QAEXXZ (not a PDB spelling: the PDB member is private ?UninitWindow@CSystemManager@@AAEXXZ) calling the
//   free stand-in _FableUninit_79e500@4.
// Shape: the early return on the flag, the sound read before the flag store, then the call.
#define FABLE_RETAIL_BRIAR_ROSE
#define FABLE_RETAIL_CTCBASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "engine/ETCInterfaceType.h"
#include "engine/C3DVector.h"
#include "engine/CTCPhysicalShieldSpell.h"
void CTCPhysicalShieldSpell::CancelForCutscene()
{
    if (CutSceneCancelled)
        return;
    unsigned long sound = LoopingSound;
    CutSceneCancelled = true;
    StopSound(sound);
}
