// CThingCreatureBase::IsInMeleeAsAttacked() const -- ask the world's combat manager whether this creature is being attacked by someone
// Leaf: ?IsInMeleeAsAttacked@CThingCreatureBase@@QBE_NXZ
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00662430, 21 bytes: `push esi ; mov esi,ecx ; call 0x004C7AB0 ; mov eax,[eax+4Ch] ; push esi ; mov ecx,eax ; call 0x006E9270 ; pop esi ; ret`.
// Callees: CThing::PeekWorld 0x004C7AB0 (from the expanded GetCombatManager 0x00661EC0) and CCombatManager::IsAttacked 0x006E9270. Names: Ego_r.pdb and FableWin.pdb.
// TU: Option S thin row: the text stands in the unit of 0x00661EC0; thing_creature_base.obj.
#include "../src/compiled/00/66/CThingCreatureBase_GetCombatManager_00661ec0.cpp"
