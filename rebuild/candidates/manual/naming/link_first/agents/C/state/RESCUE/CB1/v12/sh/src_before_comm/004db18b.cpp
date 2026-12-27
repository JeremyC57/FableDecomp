// NThingShot::CTCShotDefinitionDrainLife::GetClassTypeName() const -- the class-type name as a CCharString: returns NThingShot::CTCShotDefinitionDrainLife::StatGetClassTypeName()
// Leaf: ?GetClassTypeName@CTCShotDefinitionDrainLife@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DB18B, 16 bytes: mov ecx,[esp+4]; call NThingShot::CTCShotDefinitionDrainLife::StatGetClassTypeName 0x004D554F; mov eax,[esp+4];
//   ret 4 -- a const virtual __thiscall returning CCharString by value: `this` (ecx) is unused, the hidden result pointer is the one
//   stack argument and goes to the static __fastcall callee in ecx.
// Identity (NF412, 2026-11-25): Ego_r.pdb and FableWin.pdb name sets both spell ?GetClassTypeName@CTCShotDefinitionDrainLife@NThingShot@@UBE?AVCCharString@@XZ; retail
//   vftable 0x012403F4 (RTTI .?AVCTCShotDefinitionDrainLife@NThingShot@@) slot 22 (0x0124044C -> 0x004DB18B) is CTCBase's pure GetClassTypeName slot (engine/CTCBase.h);
//   the body calls 0x004D554F, the landed NThingShot::CTCShotDefinitionDrainLife::StatGetClassTypeName (?StatGetClassTypeName@CTCShotDefinitionDrainLife@NThingShot@@SI?AVCCharString@@XZ; literal "CTCShotDefinitionDrainLife").
// Respell NF412: was the extern "C" __stdcall stand-in _CTCShotDefinitionDrainLife_GetClassTypeName@4 calling the made-up ?Init_004d554f@T@@QAEXXZ.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionDrainLife.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionDrainLife::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
