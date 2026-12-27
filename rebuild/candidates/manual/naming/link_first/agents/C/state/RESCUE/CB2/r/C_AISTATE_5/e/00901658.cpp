// CAIStateGroup_CarryCrateAndFollow::CAIStateGroup_CarryCrateAndFollow() -- base ctor, own vtable, three CIntelligentPointer<CThing> members
// Leaf: ??0CAIStateGroup_CarryCrateAndFollow@@QAE@XZ
// Plan phase 5 (2026-11-05), CIntelligentPointer wave: the local CBaseIntelligentPointer / CIntelligentPointer stand-ins replaced by the shared engine/CIntelligentPointer.h, retail (byte-packed) branch FABLE_RETAIL_CINTELLIGENTPOINTER (Ego_r.pdb: vptr +0x0, PData +0x4; ctor 0x00A01B10, dtor 0x00A01C10, GetPItem 0x00A01B50, SetPItem 0x00A01B90).
// Retail 0x00901658, 0x3F bytes. Manifest label "CAIStateGroup_IceTrollSmash_Constructor" (_global) is wrong: the vtable
// stored at +0 is 0x0128CCD8, RTTI `.?AVCAIStateGroup_CarryCrateAndFollow@@`.
// Callees: CAIStateGroupBase::CAIStateGroupBase @ 0x008FD255, CBaseIntelligentPointer::CBaseIntelligentPointer @ 0x00A01B10.
// Member vtable: CIntelligentPointer<CThing> 0x01238C6C for all three members (loaded once into edi).
// Layout from engine/CAIStateGroup_CarryCrateAndFollow.h: PCrate +0x14, PPreviouslyCarriedItem +0x1c,
// PThingToFollow +0x24, GotActionPoint +0x2c, ActionPointIndex +0x30, PickUpActionID +0x34 (the scalars are not
// initialised by the constructor). The class is engine/CAIStateGroup_CarryCrateAndFollow.h over engine/CAIStateGroupBase.h (before, a local model).
// Pragma: optimize("s") -- the size TU loads a vtable constant used twice or more into a callee-saved register.
#pragma optimize("s", on)

// Class (account C, 2026-12-26): the default constructor is compiler-generated in Ego_r.pdb and FableWin.pdb. The object of
//   CAIStateGroup_CarryCrateAndFollow::Alloc 0x00902BCE writes it, together with the class table, so this row includes that file and has no code of its own.
#include "../src/compiled/00/90/CAIStateGroupCarryCrateAndFollow_Alloc_00902bce.cpp"
