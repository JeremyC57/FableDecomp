// CAICreatureWillPowerIndicatorDef::Alloc() -- the def factory: new CAICreatureWillPowerIndicatorDef (operator new 0x00BFEA1A, 0x2C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CAICreatureWillPowerIndicatorDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D926A, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CAICreatureWillPowerIndicatorDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123DAA4
//   (RTTI .?AVCAICreatureWillPowerIndicatorDef@@ : CSubDefClassBase); push 0x2C = sizeof(CAICreatureWillPowerIndicatorDef) (header assert).
// Shape: `return new CAICreatureWillPowerIndicatorDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CAICreatureWillPowerIndicatorDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CAICreatureWillPowerIndicatorDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CAICreatureWillPowerIndicatorDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_CAICREATUREWILLPOWERINDICATORDEF_ALLOC
#define FABLE_RETAIL_CAICREATUREWILLPOWERINDICATORDEF_VIRTUAL_MODEL
#include "fable_string.h"
#include "engine/CAICreatureWillPowerIndicatorDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CAICreatureWillPowerIndicatorDef::Alloc()
{
    return new CAICreatureWillPowerIndicatorDef;
}