// CHeroAbilityStatPackage::~CHeroAbilityStatPackage() -- the compiler's own destructor: it only destroys the map StatThresholds at +0x0
// Leaf: ??1CHeroAbilityStatPackage@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004536A4, 5 bytes, `jmp 0x00451763` (the tree destructor of map<EHeroTrainableStatType, long>).
// Name: FableWin.pdb and Ego_d.pdb.
// Identity: Ego_r.pdb gives the class one member, map<EHeroTrainableStatType, long> StatThresholds, and the target is that map's destructor; see 0x00453687.
// Both PDBs mark it compiler-generated: a pick-any function. Nothing calls it in Fable.exe: ~CHeroCombatDef 0x00458B9D has it expanded.
// Unit: the object of ??0CHeroCombatDef 0x00458AA7 emits the function; included below with no code of its own (Option S thin row).
#include "../src/compiled/00/45/CHeroCombatDef_CEngineVSConstantLayoutRepeatedMesh_00458aa7.cpp"
