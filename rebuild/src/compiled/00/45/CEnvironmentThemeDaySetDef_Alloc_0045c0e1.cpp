// CEnvironmentThemeDaySetDef::Alloc() -- the def factory: new CEnvironmentThemeDaySetDef (operator new 0x00BFEA1A, 0x6C bytes), then a tail jump to the out-of-line default constructor 0x00455C43 when the block is not null
// Leaf: ?Alloc@CEnvironmentThemeDaySetDef@@SIPAVCDefClassBase@@XZ
#pragma optimize("s",on)
// Retail: Fable.exe @ 0x0045C0E1, 22 bytes, static __fastcall, plain `ret`. Identity: Ego_r.pdb + FableWin.pdb ?Alloc@CEnvironmentThemeDaySetDef@@SIPAVCDefClassBase@@XZ;
//   push 0x6C = sizeof(CEnvironmentThemeDaySetDef) (header assert). Shape: `return new CEnvironmentThemeDaySetDef;` -- the new-expression's null test, the ctor reached by `jmp` with the object in ecx (/Os: `pop ecx`).
// Callees: operator new 0x00BFEA1A; CEnvironmentThemeDaySetDef::CEnvironmentThemeDaySetDef() 0x00455C43 (??0CEnvironmentThemeDaySetDef@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row). Default ctor in the PDB type records: compiler-generated (FableWin.pdb), compiler-generated (Ego_r.pdb).
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CENVIRONMENTTHEMEDAYSETDEF
#include "engine/CEnvironmentThemeDaySetDef.h"

CDefClassBase* FABLE_FASTCALL CEnvironmentThemeDaySetDef::Alloc()
{
    return new CEnvironmentThemeDaySetDef;
}