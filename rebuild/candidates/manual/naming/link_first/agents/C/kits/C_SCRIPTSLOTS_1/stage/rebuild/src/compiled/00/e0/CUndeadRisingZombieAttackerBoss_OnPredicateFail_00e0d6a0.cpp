// CUndeadRisingZombieAttackerBoss::OnPredicateFail() -- when the boss's predicate fails (its death), play the ZOMBIE_BOSS1_DEATH effect at its position
// Leaf: ?OnPredicateFail@CUndeadRisingZombieAttackerBoss@CQ_UndeadRisingScript@NScript@@EAEXXZ
// Plan phase 3 (2026-11-04), C3DVector wave: the local C3DVector stand-in replaced by the shared engine/C3DVector.h (PDB C3DVector TPI 0x2783: public X/Y/Z at 0/4/8, size 12).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00E0D6A0, length 179 bytes (192 with padding); slot 5 of the vtable at
// 0x012DFFDC (no RTTI locator: the entity-script module).
// Callees: CCharString::CCharString(const char*, long) @ 0x0099EBF0 (x2), ~CCharString @ 0x0099EAE0 (x2), Me's virtual
// GetPos (slot 6, +0x18), the game interface's CreateEffect(const CCharString&, const C3DVector&, const CCharString&,
// float, bool, bool) (slot 100, +0x190, CScriptThing by hidden pointer), CBaseClass::~CBaseClass @ 0x0099A2E0, operator delete
// @ 0x00BFE9BC. Literals: "ZOMBIE_BOSS1_DEATH" @ 0x012DFFF8, "" @ 0x0122D70E.
// Layout: the CEntityScriptBase family (Game +4, CScriptThing Me +8).
// Shape: the landed CPermanentBarrier::Main (0x00D2D830) CreateEffect call: both literals are implicit conversions built
// first (the empty bone name before the name), the zero pushes and the bone name's address precede Me.GetPos(); the
// effect handle is a named local destroyed (inline) after the two string temporaries.
#define FABLE_RETAIL_NSCRIPT
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CQ_UNDEADRISINGSCRIPT_CUNDEADRISINGZOMBIEATTACKERBOSS
#include "fable_string.h"
#include "engine/C3DVector.h"
#include "engine/CCountedPointer.h"
#include "engine/CScriptThing.h"
#include "engine/CQ_UndeadRisingScript.h"
#include "engine/CGameScriptInterfaceBase.h"
inline CScriptThing::~CScriptThing() { }

void NScript::CQ_UndeadRisingScript::CUndeadRisingZombieAttackerBoss::OnPredicateFail()
{
    CScriptThing effect = Game->CreateEffect("ZOMBIE_BOSS1_DEATH", Me.GetPos(), "", 0.0f, false, false);
}
