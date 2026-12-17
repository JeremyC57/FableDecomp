// CThingCreatureBase::GetCombatType() const -- returns the creature def's CombatTypeDef index (CThingCreatureDef +0x124)
// Leaf: ?GetCombatType@CThingCreatureBase@@QBEJXZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00662170, 13 bytes, thiscall: `mov eax,[ecx+0E0h] ; mov eax,[eax+124h] ; ret`.
// Names (PLAN5 P5C_TCB_2; was the stand-in ?CPixelShader_CountReferences@@YIKPAVCPixelShader@@@Z): Ego_r.pdb / FableWin.pdb
//   ?GetCombatType@CThingCreatureBase@@QBEJXZ (engine/CThingCreatureBase.h, COMBATTYPE opt-in); the landed binder 0x00890F40 already
//   binds this spelling.
// TU: the GetPCombatTypeDef row 0x00664D40 defines GetCombatType out of line (`return PeekDefinition().CombatTypeDef;`, these 13 bytes)
//   and expands it inline in GetPCombatTypeDef, as retail does: one retail compiland. This row is an Option S thin row of that unit,
//   included below with no code of its own (the 0x008E3700 precedent), so the self has one definer.
#include "../src/compiled/00/66/CThingCreatureBase_GetPCombatTypeDef_00664d40.cpp"
