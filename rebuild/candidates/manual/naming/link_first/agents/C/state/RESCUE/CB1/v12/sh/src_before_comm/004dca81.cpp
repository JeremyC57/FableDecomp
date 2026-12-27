// NThingShot::CTCShotDefinitionNymphFun::GetClassTypeName() const -- the class-type name as a CCharString: returns NThingShot::CTCShotDefinitionNymphFun::StatGetClassTypeName()
// Leaf: ?GetClassTypeName@CTCShotDefinitionNymphFun@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DCA81, 16 bytes: mov ecx,[esp+4]; call NThingShot::CTCShotDefinitionNymphFun::StatGetClassTypeName 0x004D5401; mov eax,[esp+4];
//   ret 4 -- a const virtual __thiscall returning CCharString by value: `this` (ecx) is unused, the hidden result pointer is the one
//   stack argument and goes to the static __fastcall callee in ecx.
// Identity (NF412, 2026-11-25): Ego_r.pdb and FableWin.pdb name sets both spell ?GetClassTypeName@CTCShotDefinitionNymphFun@NThingShot@@UBE?AVCCharString@@XZ; retail
//   vftable 0x01240E3C (RTTI .?AVCTCShotDefinitionNymphFun@NThingShot@@) slot 22 (0x01240E94 -> 0x004DCA81) is CTCBase's pure GetClassTypeName slot (engine/CTCBase.h);
//   the body calls 0x004D5401, the landed NThingShot::CTCShotDefinitionNymphFun::StatGetClassTypeName (?StatGetClassTypeName@CTCShotDefinitionNymphFun@NThingShot@@SI?AVCCharString@@XZ; literal "CTCShotDefinitionNymphFun").
// Respell NF412: was the extern "C" __stdcall stand-in _CTCShotDefinitionNymphFun_GetClassTypeName@4 calling the made-up ?Init_004d5401@T@@QAEXXZ.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionNymphFun.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionNymphFun::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
