// CHeroCombatDef::Alloc() -- the def factory: new CHeroCombatDef (operator new 0x00BFEA1A, 0x148 bytes), then a tail jump to the out-of-line default constructor 0x00458AA7 when the block is not null
// Leaf: ?Alloc@CHeroCombatDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00462433, 25 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CHeroCombatDef@@SIPAVCDefClassBase@@XZ;
//   push 0x148 = sizeof(CHeroCombatDef) (header assert). Shape: `return new CHeroCombatDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CHeroCombatDef::CHeroCombatDef() 0x00458AA7 (??0CHeroCombatDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_FIRE_RANGED_WEAPON
#include "engine/CHeroCombatDef.h"

CDefClassBase* FABLE_FASTCALL CHeroCombatDef::Alloc()
{
    return new CHeroCombatDef;
}