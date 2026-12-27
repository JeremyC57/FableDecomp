// NThingShot::CTCShotDefinitionMultiArrow::GetClassTypeName() const -- the class-type name "CTCShotDefinitionMultiArrow" as a CCharString (size-optimised TU)
// Leaf: ?GetClassTypeName@CTCShotDefinitionMultiArrow@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x007BE5E0, 23 bytes: mov ecx,[esp+4]; push -1; push 0x0123CD24 "CTCShotDefinitionMultiArrow";
//   call CCharString::CCharString(const char*, long) 0x0099EBF0; mov eax,[esp+4]; ret 4 -- a const virtual __thiscall returning
//   CCharString by value: `this` (ecx) is unused, the hidden result pointer is the one stack argument (re-read, not kept in esi:
//   the /Os shape; the /O2 siblings of this slot are 25 bytes).
// Identity (NF421, 2026-11-25): Ego_r.pdb and FableWin.pdb name sets both spell
//   ?GetClassTypeName@CTCShotDefinitionMultiArrow@NThingShot@@UBE?AVCCharString@@XZ; retail vftable 0x0126DF34 (RTTI
//   .?AVCTCShotDefinitionMultiArrow@NThingShot@@) slot 22 (0x0126DF8C -> 0x007BE5E0) is CTCBase's pure GetClassTypeName slot
//   (engine/CTCBase.h); the literal 0x0123CD24 = "CTCShotDefinitionMultiArrow" = the class name (read from the exe).
// Form (NF421): the literal is spelt in the virtual itself under `#pragma optimize("s",on)` (kept from HEAD: a size-optimised TU,
//   consistent with retail's re-read of [esp+4] instead of keeping the pointer in esi). FableWin.pdb also spells the class's static
//   ?StatGetClassTypeName@CTCShotDefinitionMultiArrow@NThingShot@@SI?AVCCharString@@XZ (retail's out-of-line copy is 0x004D53DB (bound
//   by 004ee23f)), but a virtual that calls that in-class inline static does not give these bytes: measured with stock cl 13.10.3077
//   (NF421 hand-back, batches/t1/evidence/os_inline_measure.txt): under optimize("s") and under /O1, /O1 /Ob2 and /Og /Os /Ob1 the
//   size-mode inliner keeps `call StatGetClassTypeName` (14 bytes), and only the direct return gives retail's 23 bytes. So the row does
//   not name the static and emits no copy of it.
// Respell (NF421): was the stand-in self ?GetTypeAsString@CTCShotDefinitionMultiArrow_Methods@@QAE?AVCCharString@@XZ (a non-virtual
//   member of a made-up `_Methods` class).
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionMultiArrow.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionMultiArrow::GetClassTypeName() const
{
    return CCharString("CTCShotDefinitionMultiArrow", -1);
}
