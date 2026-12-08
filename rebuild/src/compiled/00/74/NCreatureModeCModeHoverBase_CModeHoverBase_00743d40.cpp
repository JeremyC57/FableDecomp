// NCreatureMode::CModeHoverBase::~CModeHoverBase() -- the compiler-generated destructor: release the particle effect, empty and free the anim queue,
//   destroy the current name and the hover-state table, then the inline CModeBase destructor (its vptr, then the weapon filter's group and vptr)
// Leaf: ??1CModeHoverBase@NCreatureMode@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00743D40, 111 bytes, thiscall, `ret`.
// Identity (agent BEH67, run uHV; PRIORITY beh67 Hover chain): FableWin.pdb ??1CModeHoverBase@NCreatureMode@@UAE@XZ (0x024C06C0, in the
//   tc_creature_mode_manager.obj run beside ??_GCModeHoverNormal 0x024C0680 and ??1CModeHoverNormal 0x024C0760; one PDB name set, used as proven,
//   owner 2026-11-30). Ego_r.pdb / FableWin.pdb type records: `~CModeHoverBase` is `public virtual compiler-generated` (virtual through
//   CModeBase's virtual destructor, hence UAE; R1: the class declares no destructor). Was ??1CModeHoverBase@NCreatureMode@@QAE@XZ on a row-local
//   novtable model with v00 stand-ins.
// Callers: the deleting destructors ??_GCModeHoverBase 0x008EC050, ??_GCModeHoverNormal 0x00744130 (after its Filter at +0x40) and
//   ??_GCModeWalkInAllDirections 0x007441A0 (after its CAnimFilterNoGroup at +0x40); the landed 0x00744040 / 0x00744160 objects' ??_G copies call it by
//   this spelling.
// Body: no own vptr store (the implicit destructor of a class whose virtuals the destructor never calls); members in reverse order: PParticleEffect
//   (~CBaseIntelligentPointer 0x00A01C10), AnimQueue (the STLport list: _List_base::clear out of line at 0x00742290, then the head node freed when
//   non-null), CurrentName (~CCharString 0x0099EAE0), HoverStates (each 0x18-byte CHoverState's AnimName, then the storage freed when non-null),
//   then CModeBase's inline destructor (FABLE_RETAIL_CMODEBASE_INLINE_DTOR: vptr 0x012673CC, ~Group, CAnimFilterBase vptr 0x0122FFCC).
// RN67-1 resolved (agent BEH68, run uHB): with engine/NCreatureMode_CModeHoverBase.h (no user-declared destructor, R1) the real emitter exists:
//   VC7.1 emits the implicit destructor as a pick-any COMDAT in the TU of the CModeHoverNormal ctor 0x00744040, whose ??_GCModeHoverNormal (0x00744130) calls
//   it (FableWin: ??1CModeHoverBase 0x024C06C0 sits in tc_creature_mode_manager.obj beside ??_GCModeHoverNormal 0x024C0680 and the ctor 0x024C04B0). So this
//   row is a thin row of that unit (the NF467 / nf424 form, as 0x00744130), and the two scaffolding helpers (the NF542 emitter and its define-first use)
//   are gone. Option S: one retail compiland. The copy is symeq-identical to the 111-byte one the scaffolding form emitted.
#include "../src/compiled/00/74/CModeHoverNormal_CModeHoverNormal_00744040.cpp"
