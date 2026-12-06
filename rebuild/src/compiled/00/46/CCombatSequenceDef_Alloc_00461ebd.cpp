// CCombatSequenceDef::Alloc() -- the def factory: new CCombatSequenceDef (operator new 0x00BFEA1A, 0x68 bytes), then a tail jump to the out-of-line default constructor 0x004588A5 when the block is not null
// Leaf: ?Alloc@CCombatSequenceDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x00461EBD, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CCombatSequenceDef@@SIPAVCDefClassBase@@XZ;
//   push 0x68 = sizeof(CCombatSequenceDef) (header assert). Shape: `return new CCombatSequenceDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CCombatSequenceDef::CCombatSequenceDef() 0x004588A5 (??0CCombatSequenceDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CCOMBATSEQUENCEDEF
#include "fable_string.h"
#include "engine/CCombatSequenceDef.h"

CDefClassBase* FABLE_FASTCALL CCombatSequenceDef::Alloc()
{
    return new CCombatSequenceDef;
}