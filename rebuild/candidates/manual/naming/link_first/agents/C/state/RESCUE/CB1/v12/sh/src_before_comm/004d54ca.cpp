// NThingShot::CTCShotDefinitionThrowPredictive::GetClassTypeName() const -- the class-type name as a CCharString: returns NThingShot::CTCShotDefinitionThrowPredictive::StatGetClassTypeName()
// Leaf: ?GetClassTypeName@CTCShotDefinitionThrowPredictive@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004D54CA, 16 bytes: mov ecx,[esp+4]; call NThingShot::CTCShotDefinitionThrowPredictive::StatGetClassTypeName 0x004D549F; mov eax,[esp+4];
//   ret 4 -- a const virtual __thiscall returning CCharString by value: `this` (ecx) is unused, the hidden result pointer is the one
//   stack argument and goes to the static __fastcall callee in ecx.
// Identity (NF412, 2026-11-25): Ego_r.pdb and FableWin.pdb name sets both spell ?GetClassTypeName@CTCShotDefinitionThrowPredictive@NThingShot@@UBE?AVCCharString@@XZ; retail
//   vftable 0x0123CE9C (RTTI .?AVCTCShotDefinitionThrowPredictive@NThingShot@@) slot 22 (0x0123CEF4 -> 0x004D54CA) is CTCBase's pure GetClassTypeName slot (engine/CTCBase.h);
//   the body calls 0x004D549F, the landed NThingShot::CTCShotDefinitionThrowPredictive::StatGetClassTypeName (?StatGetClassTypeName@CTCShotDefinitionThrowPredictive@NThingShot@@SI?AVCCharString@@XZ; literal "CTCShotDefinitionThrowPredictive").
// Respell NF412: was the extern "C" __stdcall stand-in _CTCShotDefinitionThrowPredictive_GetClassTypeName@4 calling the made-up ?Init_004d549f@T@@QAEXXZ.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionThrowPredictive.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionThrowPredictive::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
