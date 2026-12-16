// CAIStateGroup_BalverineCornered::~CAIStateGroup_BalverineCornered() -- the implicit destructor: PLastJumpTarget (CIntelligentPointer<CThingCreatureBase> +0x1C), PTarget (+0x14), then the base ~CAIStateGroupBase (tail jump 0x008FD288); no vtable store.
// Flags: /Os
// Leaf: ??1CAIStateGroup_BalverineCornered@@UAE@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x00900533, 27 bytes. Its only caller is the deleting destructor 0x00900517 (call at +3); both PDBs flag
//   ~CAIStateGroup_BalverineCornered `public virtual compiler-generated` (NF470 / NF471 / NF472).
// TU (kit N1_E1FIX): Option S thin row of 0x009004E0 CAIStateGroup_BalverineCornered::CAIStateGroup_BalverineCornered(), the ctor unit on the shared header, which emits
//   this implicit destructor as a pick-any COMDAT byte- and relocation-equal to retail (it stores the vtable whose slot 0, the ??_G
//   0x00900517, calls it). Included below, by its exact-case file name, with no code of its own. Until N1_E1FIX this row included the
//   pre-N1_E1C ??_G source by its old lowercase name, which the case-insensitive lane resolved to the renamed thin row after N1_E1C.
#include "../src/compiled/00/90/CAIStateGroupBalverineCornered_CAIStateGroupBalverineCornered_009004e0.cpp"
