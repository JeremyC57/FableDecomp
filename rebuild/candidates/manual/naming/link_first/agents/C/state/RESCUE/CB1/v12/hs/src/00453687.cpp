// CHeroAbilityStatWeight::~CHeroAbilityStatWeight() -- the compiler's own destructor: it only destroys the map StatWeights at +0x0
// Leaf: ??1CHeroAbilityStatWeight@@QAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00453687, 5 bytes, `jmp 0x004517A4` (the tree destructor of map<EHeroTrainableStatType, float>).
// Name: FableWin.pdb and Ego_d.pdb.
// Identity: Ego_r.pdb gives the class one member, map<EHeroTrainableStatType, float> StatWeights, and the target is that map's destructor. The constructors of the two
//   stat classes stand between the two destructors (0x0045368C, 0x00453698), so the four functions of the two classes are neighbours.
// Both PDBs mark it compiler-generated: a pick-any function. Nothing calls it in Fable.exe: ~CHeroCombatDef 0x00458B9D has it expanded.
// Unit: the object of ??0CHeroCombatDef 0x00458AA7 emits the function; included below with no code of its own (Option S thin row).
#include "../src/compiled/00/45/CHeroCombatDef_CEngineVSConstantLayoutRepeatedMesh_00458aa7.cpp"
