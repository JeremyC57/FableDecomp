// CTCDParticleEmitter::Detach() -- drop the emitter's attachments (the public entry point: a tail call of the protected ClearAttachments)
// Leaf: ?Detach@CTCDParticleEmitter@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x006E0DE0, 5 bytes (`jmp 0x006E0AF0`).
// Name: Ego_r.pdb 0x005354A0 + FableWin.pdb 0x01D682A0 ?Detach@CTCDParticleEmitter@@QAEXXZ (public), placed right after
//   ?AttachToCamera@CTCDParticleEmitter@@QAEXJM@Z in both PDBs (= retail 0x006E0DB0, the function before this one); the callee is
//   ?ClearAttachments@CTCDParticleEmitter@@IAEXXZ (protected in Ego_r 0x005351A0 + FableWin; retail 0x006E0AF0). Retail callers:
//   0x008B8F30 CCreatureAction_ScreamerDie::FinishAction and 0x008C52C0 CCreatureAction_WaspQueenDeath::FinishAction (both `call`).
// Port (agent BEH37 uDT): was the extern "C" forwarder stand-in `_Forward`; now the member on the shared engine/CTCDParticleEmitter.h
//   (FULL branch: Detach public, ClearAttachments protected, as both PDBs declare them).
#define FABLE_RETAIL_CTCDPARTICLEEMITTER_FULL
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CINTELLIGENTPOINTER
#define FABLE_RETAIL_CTCBASE
#include "engine/ETCInterfaceType.h"
#include "engine/CTCDParticleEmitter.h"
void CTCDParticleEmitter::Detach()
{
    ClearAttachments();
}
