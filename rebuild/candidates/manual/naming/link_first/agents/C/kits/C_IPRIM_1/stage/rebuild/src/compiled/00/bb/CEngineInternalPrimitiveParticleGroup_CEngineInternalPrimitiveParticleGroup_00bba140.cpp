// CEngineInternalPrimitiveParticleGroup::~CEngineInternalPrimitiveParticleGroup() -- destroy FreePrimitiveIDs (+0x58), free the PrimitiveIDToIterator array (+0x4c), clear and free the Primitives list (+0x48), then the inlined CIVCountedPointeeBase destructor stores its vtable
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00BBA140, length 62 bytes.
// Callees: list<long>::~list @ 0x0042AB73 (out of line: clear, free the node), free @ 0x00BFEA14,
// list<CEnginePrimitiveHandle>::clear @ 0x00834F90 (manifest label "SortTreeRecursively" is propagated).
// Identity: called by the deleting destructors of the particle group classes (0x00BBA240 = slot 0
// of vtable 0x012A5A54 CEngineInternalPrimitiveParticleDecalGroup, and five siblings), so this is
// the shared group destructor; the manifest label "CTCAssassinRush::FinishMove" is propagated.
// Leaf: ??1CEngineInternalPrimitiveParticleGroup@@UAE@XZ
// Compiler-generated destructor (EXTRA_RULES 2026-12-19), four conditions: (1) Ego_r.pdb and FableWin.pdb both flag it compgen=1; (2) the body stores only
//   0x012354D0, the root base's table, and not the group's own 0x012A59D4; (3) the class declares no destructor and the compiler's own equals retail; (4) the PDB
//   spelling, called by the deleting destructors in slot 0 of the group's six derived classes.
// Option S thin row: the unit 0x00BB8690 constructs a derived class and emits this destructor as a pick-any COMDAT with retail's bytes; it is included below with
//   no code of its own. Ego_r.pdb has the function in the same object, engine_primitive_manager_particle_decal_group.obj.
// Pick-any: ??0?$_List_base@JV?$allocator@J@std@@@std@@QAE@ABV?$allocator@J@1@@Z -- unreferenced (only its own .debug$F), comdat_cmp IDENTICAL to the landed emitter 0x0053DCD0's copy (EXTRA_RULES 2026-12-18 pick-any debt)
#include "../src/compiled/00/bb/CEnginePrimitiveManagerParticleDecalGroup_CreateInternalPrimitive_00bb8690.cpp"
