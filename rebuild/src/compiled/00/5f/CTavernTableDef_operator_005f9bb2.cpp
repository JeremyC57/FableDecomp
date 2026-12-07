// CVectorMap<long, EHeroAbility, CKeyPairCompareLess<long, EHeroAbility> >::operator= -- the implicit copy assignment: the pair vector out of
//   line, the empty comparator (nothing to copy), then the Dirty byte at +0xD
// Leaf: ??4?$CVectorMap@JW4EHeroAbility@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@@QAEAAV0@ABV0@@Z
// Respell (agent DEF47, 2026-12-07, ruling R46-2): was ??4CTavernTableDef@@QAEAAV0@ABV0@@Z, a shape-propagated placeholder self shared with
//   0x00485125 / 0x004853BD (Ego_r's 39-byte CTavernTableDef cannot give this body). The only retail caller is CTCInventoryAbilities::Copy
//   0x005F3DC6 (`call` at 0x005F3E28, ecx = this+0x16C), on AbilityButtons, which Ego_r.pdb types as this CVectorMap.
// Name: FableWin.pdb 0x01EB6AD2 (debug\tc_inventory_abilities.obj, S_GPROC32 CVectorMap<long,enum EHeroAbility,..>::operator=) carries
//   this exact spelling; Ego_r.pdb and the Ego_d carved set do not (one PDB).
// Retail: Fable.exe (TLC, VC7.1) @ 0x005F9BB2, 27 bytes, thiscall `ret 4`; size-optimised TU.
// Callee: std::vector<pair<long, EHeroAbility> >::operator= 0x005F9074 (STLport _vector.c body, out of line: FABLE_RETAIL_STLP_VECTOR_ASSIGN).
// Layout: engine/CVectorMap.h (CArray<pair<K,V> > at +0, the empty Compare at +0xC, Dirty at +0xD; sizeof 0x10).
// Shape: the shared header declares no operator= for this instance, so the assignment is the compiler-generated one; under optimize("s")
//   VC7.1 emits it as this out-of-line COMDAT (the CArray / vector part calls the vector's operator=, the empty Compare copies nothing).
#pragma optimize("s", on)
#define FABLE_RETAIL_STLP_VECTOR_ASSIGN
#include "engine/EHeroAbility.h"
#include "engine/CVectorMap.h"

namespace {
// Fidelity: scaffolding, not retail: the assignment is the implicit one; this use makes the TU emit its out-of-line COMDAT. Retail's
// caller (0x005F3DC6) is a separate row.
void AssignAbilityButtons(CVectorMap<long, EHeroAbility>& map, const CVectorMap<long, EHeroAbility>& other)
{ map = other; }
}
