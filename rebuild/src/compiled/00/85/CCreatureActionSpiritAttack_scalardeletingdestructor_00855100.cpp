// CCreatureAction_SpiritAttack::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the implicit ~CCreatureAction_SpiritAttack inlined (destroying PParticleEmitter, PTarget, then ~CCreatureActionBase), and operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCCreatureAction_SpiritAttack@@UAEPAXI@Z
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail: Fable.exe (TLC, VC7.1) function @ 0x00855100, 48 bytes, thiscall, `ret 4`; reached only through vtable slot 0.
// Identity: CCreatureAction_SpiritAttack -- proven; evidence: vtable 0x01275D74 slot 0 (RTTI .?AVCCreatureAction_SpiritAttack@@ : CCreatureActionBase); the two intelligent pointers are Ego_r.pdb PParticleEmitter (+0xB0) and PTarget (+0xA8) (PDB +188/+180 less the base's 12 container bytes), and 0x00693EF0 stores the CCreatureActionBase vtable.
// Label: the manifest's "`vector_deleting_destructor'" is propagated across byte-identical bodies.
// Callees: CBaseIntelligentPointer::~CBaseIntelligentPointer 0x00A01C10 (twice), CCreatureActionBase::~CCreatureActionBase 0x00693EF0, operator delete 0x00BFE9BC.
// Shape: no vtable store -- VC7.1 resets the vptr only in user-written destructors, and every destructor between this class
//   and CCreatureActionBase is implicit (CCreatureActionBase's own one stores its vtable); member destructors run in reverse declaration order.
//   The deleting destructor is emitted with the vtable, i.e. in a TU that constructs the class.
// Unit (account C, 2026-12-25): the file of 0x00855260, whose object emits the class table and with it this function (no code of its own).
#include "../src/compiled/00/85/CCreatureActionSpiritAttack_CCreatureActionSpiritAttack_00855260.cpp"
