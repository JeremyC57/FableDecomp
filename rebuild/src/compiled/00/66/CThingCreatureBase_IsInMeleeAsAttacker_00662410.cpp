// CThingCreatureBase::IsInMeleeAsAttacker() const -- ask the world's combat manager whether this creature is attacking someone
// Leaf: ?IsInMeleeAsAttacker@CThingCreatureBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00662410, 21 bytes: `push esi ; mov esi,ecx ; call 0x004C7AB0 ; mov eax,[eax+4Ch] ; push esi ; mov ecx,eax ; call 0x006E92C0 ; pop esi ; ret`.
// Callees: CThing::PeekWorld 0x004C7AB0 (from the expanded GetCombatManager 0x00661EC0) and CCombatManager::IsAttacker 0x006E92C0. Names: Ego_r.pdb and FableWin.pdb.
// TU: Option S thin row: the text stands in the unit of 0x00661EC0; thing_creature_base.obj.
#include "../src/compiled/00/66/CThingCreatureBase_GetCombatManager_00661ec0.cpp"
