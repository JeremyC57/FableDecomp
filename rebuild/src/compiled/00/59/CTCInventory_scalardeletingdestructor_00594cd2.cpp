// CTCInventory::`scalar deleting destructor'(unsigned int flags) -- the compiler-generated deleting destructor: the out-of-line
//   ~CTCInventory 0x00589C55, then operator delete when bit 0 of flags is set; returns this
// Leaf: ??_GCTCInventory@@UAEPAXI@Z
// Retail: Fable.exe (TLC, VC7.1) @ 0x00594CD2, 28 bytes, thiscall, `ret 4`; slot 0 of the primary vftable 0x01250DE4
//   (??_7CTCInventory@@6BCTCInventoryBase@NInventory@@@, RTTI .?AVCTCInventory@@). Its only caller is that slot.
// Name (DEF57, T3 nf334 0x00589C55 "binders call ... ??_G row-stub stand-ins"; PRIORITY def57): the VC7.1 scalar deleting destructor of
//   CTCInventory, `??_G`; Ego_r.pdb (0x00601695) + FableWin.pdb (0x0211D427) name the vftable slot spelling ??_ECTCInventory@@UAEPAXI@Z, which
//   is the weak alias of this ??_G in the emitting object (no array new of CTCInventory, so no vector body). Was the made-up free function
//   ?CTCInventory_ScalarDeletingDestructor@@YIPAXPAXHI@Z over a row-local `class CTCInventory { virtual ~CTCInventory(); };` declaration.
// Callees: CTCInventory::~CTCInventory 0x00589C55 (??1CTCInventory@@UAE@XZ, landed), operator delete 0x00BFE9BC.
// TU: VC7.1 emits ??_GCTCInventory@@UAEPAXI@Z as a pick-any COMDAT beside the vtable, only in a TU whose code stores the vptr. The landed
//   destructor 0x00589C55 (DEF57 run tc: engine/CTCInventory.h complete class) stores vftables 0x01250DE4 / 0x01250DD0 and its object's
//   ??_GCTCInventory is retail's 28 bytes (size TU: ~CTCInventory called out of line), so this function is produced by that translation
//   unit, included below with no code of its own (the 0x005D88FA / 0x00B2AB10 thin-row pattern). The ctor 0x00590D32's row-local model
//   emits a 14-instruction copy (it expands the destructor); this row does not use it.
#include "../src/compiled/00/58/CTCInventory_CTCInventory_00589c55.cpp"
