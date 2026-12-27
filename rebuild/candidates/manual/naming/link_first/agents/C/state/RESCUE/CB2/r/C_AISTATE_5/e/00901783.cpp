// CAIStateGroup_TavernKeeper::CAIStateGroup_TavernKeeper() -- base ctor, own vtable, jug/bar/pub/payee intelligent pointers
// Leaf: ??0CAIStateGroup_TavernKeeper@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail 0x00901783, 0x53 bytes. Manifest label "CAIStateGroup_WerewolfAttacker_Constructor" (_global) is wrong: the
// vtable stored at +0 is 0x0128CD50, RTTI `.?AVCAIStateGroup_TavernKeeper@@`.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10.
// Member vtables (RTTI): CIntelligentPointer<CThingObject> 0x0125A858 (+0x14, +0x1c, held in ebx),
// CIntelligentPointer<CThingBuilding> 0x01244344 (+0x24), CIntelligentPointer<CThingAICreature> 0x0123E7E0 (+0x2c).
// Layout from engine/CAIStateGroup_TavernKeeper.h (PJug, PBar, PPub, PPayee; the jug slot, position, walk speed and
// payment message are left uninitialised). The class is engine/CAIStateGroup_TavernKeeper.h over engine/CAIStateGroupBase.h (before, a local model).
// Pragma: optimize("s") -- the size TU loads a vtable constant used twice or more into a callee-saved register.
#pragma optimize("s", on)

// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of
//   CAIStateGroup_TavernKeeper::Alloc 0x00902BFD writes it, together with the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupTavernKeeper_Alloc_00902bfd.cpp"
