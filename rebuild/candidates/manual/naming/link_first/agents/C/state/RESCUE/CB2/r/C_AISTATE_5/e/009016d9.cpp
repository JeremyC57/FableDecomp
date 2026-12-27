// CAIStateGroup_TavernServer::CAIStateGroup_TavernServer() -- base ctor, own vtable, four CThingObject pointers and the pub pointer
// Leaf: ??0CAIStateGroup_TavernServer@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail 0x009016D9, 0x5B bytes. Manifest label "CAIStateGroup_MultiStateAttacker_Constructor" (_global) is wrong: the
// vtable stored at +0 is 0x0128CD14, RTTI `.?AVCAIStateGroup_TavernServer@@`.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10.
// Member vtables (RTTI): CIntelligentPointer<CThingObject> 0x0125A858 (+0x14/+0x1c/+0x24/+0x2c, held in edi),
// CIntelligentPointer<CThingBuilding> 0x01244344 (+0x34).
// Layout from engine/CAIStateGroup_TavernServer.h (PJug, PBar, PTable, PTankard, PPub, then indices / positions /
// right-handed sets left uninitialised). The class is engine/CAIStateGroup_TavernServer.h over engine/CAIStateGroupBase.h (before, a local model).
// Pragma: optimize("s") -- the size TU loads a vtable constant used twice or more into a callee-saved register.
#pragma optimize("s", on)

// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of
//   CAIStateGroup_TavernServer::Alloc 0x00902BE4 writes it, together with the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupTavernServer_Alloc_00902be4.cpp"
