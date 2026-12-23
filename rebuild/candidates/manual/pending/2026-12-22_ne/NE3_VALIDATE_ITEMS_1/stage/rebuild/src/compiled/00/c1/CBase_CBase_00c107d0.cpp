// CValidateHashedItems::~CValidateHashedItems() -- empty virtual destructor: only the base vtable store is left
// Leaf: ??1CValidateHashedItems@@UAE@XZ
// Flags: /EHsc
// Retail: Fable.exe (TLC, VC7.1) @ 0x00C107D0, 7 bytes, thiscall, plain `ret`.
// Identity: the visitor of table 0x012B2634, which CItemDispatcher::ValidateAllItems 0x00C102B0 builds; its callers are the unwind funclet 0x0121134B and the
//   scalar deleting destructor in slot 1. libpk has no PDB or RTTI; the class name is descriptive.
// Shape: written out in the class (engine/CItemVisitor.h). The store of its own table is dead before the base destructor's, so only 0x012B260C is stored.
// TU: Option S thin row of 0x00C102B0, which emits it pick-any. Included below with no code of its own. The self was the stand-in ??1T@@QAE@XZ.
#include "../src/compiled/00/c1/CClickable_OnRightUnclicked_00c102b0.cpp"
