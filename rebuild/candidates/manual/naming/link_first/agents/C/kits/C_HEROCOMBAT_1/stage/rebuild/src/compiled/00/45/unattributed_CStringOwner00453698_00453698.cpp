// CHeroAbilityStatPackage::CHeroAbilityStatPackage() -- the compiler's own default constructor: it only constructs the map StatThresholds at +0x0
// Leaf: ??0CHeroAbilityStatPackage@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453698, 12 bytes, thiscall (`push esi ; mov esi,ecx ; call map ; mov eax,esi ; pop esi ; ret`).
// Identity: Ego_r.pdb gives the class one member, map<EHeroTrainableStatType, long> StatThresholds; the callee 0x0045324F is that map's constructor. FableWin.pdb
//   has ??0CHeroAbilityStatWeight 0x0191ADE2 and ??0CHeroAbilityStatPackage 0x0191ADFB one after the other, as Fable.exe has 0x0045368C and 0x00453698.
//   The class records of Ego_r.pdb and FableWin.pdb both mark this constructor as compiler-generated, so it is a pick-any function.
// Nothing calls it in Fable.exe: the constructors that need it, CHeroCombatDef 0x00458AA7 and (Package) CMeleeCombatAbilityDef 0x00458C19, have it expanded.
// TU: the unit of ??0CHeroCombatDef 0x00458AA7 emits the function; included below with no code of its own (Option S thin row, EXTRA_RULES).
#include "../src/compiled/00/45/CHeroCombatDef_CEngineVSConstantLayoutRepeatedMesh_00458aa7.cpp"
