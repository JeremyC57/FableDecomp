// public: void __thiscall std::_Rb_tree<enum ECombatCreatureType, struct std::pair<enum ECombatCreatureType const, long>, struct std::_Select1st<struct std::pair<enum ECombatCreatureType const, long>>, 
// Leaf: ?clear@?$_Rb_tree@W4ECombatCreatureType@@U?$pair@$$CBW4ECombatCreatureType@@J@std@@U?$_Select1st@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@U?$less@W4ECombatCreatureType@@@3@V?$allocator@U?$pair@$$CBW4ECombatCreatureType@@J@std@@@3@@std@@QAEXXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00450FF9; RELOCATION_MATCH, and the COMDAT is identical (bytes, relocation names) to the caller's copy.
// Identity (LF23, LF23_ALIAS_1; best evidence, one source): the retail caller 0x0045C3CF (public: class std::_Rb_tree<enum ECombatCreatureType, struct std::pair<enum ECombatCreatur) binds this address under
//   exactly this spelling (census) and emits a pick-any copy of it that is byte-identical to this function; no PDB name
//   set lists this instance (descriptive_names basis one-source:caller-binding).
//   Was the stand-in spelling ?CTCCarryable_OnKill@@YIXPAVCTCCarryable@@@Z.
// Model: the caller 0x0045C3CF's own declarations (its directives, forward declarations and type definitions, no function bodies) and one
//   explicit instantiation of the member (FZ2 template-instance generator, tinst3; generated at 1f209eb7c7).
// Link: other callers resolve through the alias table (owner decision 2026-12-21, rows with a third caller spelling):
//   0x004518A0 binds this address as ?Close@CActiveFile@@QAEXXZ
#define FABLE_RETAIL_STLP_TREE_ASSIGN_BODY
#include "stlport/fable_map.h"
#include "engine/ECombatCreatureType.h"

#pragma optimize("s", on)
template void std::_Rb_tree<ECombatCreatureType, std::pair<ECombatCreatureType const, long>, std::_Select1st<std::pair<ECombatCreatureType const, long> >, std::less<ECombatCreatureType>, std::allocator<std::pair<ECombatCreatureType const, long> > >::clear();
