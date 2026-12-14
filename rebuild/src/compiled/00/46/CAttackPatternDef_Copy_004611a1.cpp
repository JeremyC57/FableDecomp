// CAttackPatternDef::Copy @ 0x004611A1
// NF48 (round 7): the +0x3c member is Ego_r.pdb CAttackPatternDef::AttackPattern, a STLport 4.6.2 std::vector<long> from the shared
// stlport/fable_containers.h (was the stand-in SubDef::Copy); FABLE_RETAIL_STLP_VECTOR_ASSIGN declares vector<long>::operator=
// (0x00454886) out of line.
//
// Landed inline notes (they annotated the code this port replaced; kept for the record):
//   Stand-in (owner rule 2026-11-05): Copy for CAttackPatternDef::Copy; RTTI vtable slot ?Copy@CAttackPatternDef@@UAEXPBVCDefClassBase@@@Z + PDB name set (egor/fablewin).
//
// Body ported onto the shared headers from the Codex pass 33 unit respell/004611a1 (naming pass, 2026-12-14). The comments above are the landed
// row's; where they speak of local models, stand-ins or helper declarations they describe the pre-port body (the shared headers below supply those now).
// Leaf: ?Copy@CAttackPatternDef@@UAEXPBVCDefClassBase@@@Z
// Flags: /O2 /Oy /W3
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_COMBAT_MANAGER_DEFENDER_TRACE_PASS32
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/CAttackPatternDef.h"

void CAttackPatternDef::Copy(const CDefClassBase* other)
{
    *this = *static_cast<const CAttackPatternDef*>(other);
}
