// CWeaponDef::Alloc() -- the def factory: new CWeaponDef (operator new 0x00BFEA1A, 0xE4 bytes), then a tail jump to the out-of-line default constructor 0x004E2612 when the block is not null
// Leaf: ?Alloc@CWeaponDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x004E3D15, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CWeaponDef@@SIPAVCDefClassBase@@XZ;
//   push 0xE4 = sizeof(CWeaponDef) (header assert). Shape: `return new CWeaponDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CWeaponDef::CWeaponDef() 0x004E2612 (??0CWeaponDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CWEAPONDEF_ALLOC
#define FABLE_RETAIL_CWEAPONDEF_CTOR_DECL
#include "fable_string.h"
#include "engine/CWeaponDef.h"

CDefClassBase* FABLE_FASTCALL CWeaponDef::Alloc()
{
    return new CWeaponDef;
}