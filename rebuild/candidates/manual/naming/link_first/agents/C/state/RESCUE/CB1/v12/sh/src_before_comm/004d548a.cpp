// NThingShot::CTCShotDefinitionThrow::GetClassTypeName() const -- the class-type name as a CCharString: returns NThingShot::CTCShotDefinitionThrow::StatGetClassTypeName()
// Leaf: ?GetClassTypeName@CTCShotDefinitionThrow@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D548A, 16 bytes: mov ecx,[esp+4]; call NThingShot::CTCShotDefinitionThrow::StatGetClassTypeName 0x004D5447; mov eax,[esp+4];
//   ret 4 -- a const virtual __thiscall returning CCharString by value: `this` (ecx) is unused, the hidden result pointer is the one
//   stack argument and goes to the static __fastcall callee in ecx.
// Identity (NF412, 2026-11-25): Ego_r.pdb and FableWin.pdb name sets both spell ?GetClassTypeName@CTCShotDefinitionThrow@NThingShot@@UBE?AVCCharString@@XZ; retail
//   vftable 0x0123CDC4 (RTTI .?AVCTCShotDefinitionThrow@NThingShot@@) slot 22 (0x0123CE1C -> 0x004D548A) is CTCBase's pure GetClassTypeName slot (engine/CTCBase.h);
//   the body calls 0x004D5447, the landed NThingShot::CTCShotDefinitionThrow::StatGetClassTypeName (?StatGetClassTypeName@CTCShotDefinitionThrow@NThingShot@@SI?AVCCharString@@XZ; literal "CTCShotDefinitionThrow").
// Respell NF412: was the extern "C" __stdcall stand-in _CTCShotDefinitionThrow_GetClassTypeName@4 calling the made-up ?Init_004d5447@T@@QAEXXZ.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionThrow::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
