// CAIStateGroup_WanderAroundShops::~CAIStateGroup_WanderAroundShops() -- the implicit destructor: PrettyThing (CIntelligentPointer<CThing> +0x1C), Shop (+0x14), then the base ~CAIStateGroupBase (tail jump 0x008FD288); no vtable store.
// Flags: /Os
// Leaf: ??1CAIStateGroup_WanderAroundShops@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x0090010E, 27 bytes. Its only caller is the deleting destructor 0x009000F2 (call at +3); both PDBs flag
//   ~CAIStateGroup_WanderAroundShops `public virtual compiler-generated` (NF470 / NF471 / NF472).
// TU (kit N1_E1FIX): VC7.1 emits the implicit destructor as a pick-any COMDAT in a TU that destroys the class out of line: 0x009000F2's
//   translation unit (restored to its pre-N1_E1C text) does so on the shared header, byte- and relocation-equal to retail, so this row is an
//   Option S thin row of it, included below by its exact-case file name with no code of its own. Until N1_E1FIX it included that file by its
//   old lowercase name, which the case-insensitive lane resolved to N1_E1C's thin row of the 0x009000BC ctor unit (no ??1 defined there).
#include "../src/compiled/00/90/CAIStateGroupWanderAroundShops_ScalarDeletingDestructor_009000f2.cpp"
