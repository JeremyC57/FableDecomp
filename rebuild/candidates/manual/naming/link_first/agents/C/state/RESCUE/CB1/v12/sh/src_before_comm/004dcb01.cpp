// NThingShot::CTCShotDefinitionFireballSpell::GetClassTypeName() const -- the class-type name as a CCharString: returns NThingShot::CTCShotDefinitionFireballSpell::StatGetClassTypeName()
// Leaf: ?GetClassTypeName@CTCShotDefinitionFireballSpell@NThingShot@@UBE?AVCCharString@@XZ
// Retail: Fable.exe (TLC, VC7.1) @ 0x004DCB01, 16 bytes: mov ecx,[esp+4]; call NThingShot::CTCShotDefinitionFireballSpell::StatGetClassTypeName 0x004D553C; mov eax,[esp+4];
//   ret 4 -- a const virtual __thiscall returning CCharString by value: `this` (ecx) is unused, the hidden result pointer is the one
//   stack argument and goes to the static __fastcall callee in ecx.
// Identity (NF412, 2026-11-25): Ego_r.pdb and FableWin.pdb name sets both spell ?GetClassTypeName@CTCShotDefinitionFireballSpell@NThingShot@@UBE?AVCCharString@@XZ; retail
//   vftable 0x01241064 (RTTI .?AVCTCShotDefinitionFireballSpell@NThingShot@@) slot 22 (0x012410BC -> 0x004DCB01) is CTCBase's pure GetClassTypeName slot (engine/CTCBase.h);
//   the body calls 0x004D553C, the landed NThingShot::CTCShotDefinitionFireballSpell::StatGetClassTypeName (?StatGetClassTypeName@CTCShotDefinitionFireballSpell@NThingShot@@SI?AVCCharString@@XZ; literal "CTCShotDefinitionFireballSpell").
// Respell NF412: was the extern "C" __stdcall stand-in _CTCShotDefinitionFireballSpell_GetClassTypeName@4 calling the made-up ?Init_004d553c@T@@QAEXXZ.
#define FABLE_RETAIL_SHOT_DEFINITION_CLASSES
#include "engine/NThingShot_CTCShotDefinitionFireballSpell.h"

#pragma optimize("s", on)
CCharString NThingShot::CTCShotDefinitionFireballSpell::GetClassTypeName() const
{
    return StatGetClassTypeName();
}
