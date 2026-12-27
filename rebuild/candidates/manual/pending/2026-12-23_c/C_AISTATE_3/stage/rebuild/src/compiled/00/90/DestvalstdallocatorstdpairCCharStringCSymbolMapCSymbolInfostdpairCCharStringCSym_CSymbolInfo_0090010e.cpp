// CAIStateGroup_WanderAroundShops::~CAIStateGroup_WanderAroundShops() -- the implicit destructor: PrettyThing (CIntelligentPointer<CThing> +0x1C), Shop (+0x14), then the base ~CAIStateGroupBase (tail jump 0x008FD288); no vtable store.
// Flags: /O2 /Oy /W3
// Leaf: ??1CAIStateGroup_WanderAroundShops@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090010E, 27 bytes. Its only caller is the deleting destructor 0x009000F2 (call at +3); both PDBs flag
//   ~CAIStateGroup_WanderAroundShops `public virtual compiler-generated` (NF470 / NF471 / NF472).
// TU: VC7.1 emits the implicit destructor as a pick-any COMDAT in a TU that destroys the class out of line. The file of 0x009000F2 leads to that of
//   CAIStateGroup_WanderAroundShops::Alloc 0x00902556 (account C, 2026-12-25), which writes the class table and with it both destructors on
//   engine/CAIStateGroup_WanderAroundShops.h, byte- and relocation-equal to retail; no code of its own here.
#include "../src/compiled/00/90/CAIStateGroupWanderAroundShops_ScalarDeletingDestructor_009000f2.cpp"
