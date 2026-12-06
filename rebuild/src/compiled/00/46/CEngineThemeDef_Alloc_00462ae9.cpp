// CEngineThemeDef::Alloc() -- the def factory: new CEngineThemeDef (operator new 0x00BFEA1A, 0xA4 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CEngineThemeDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00462AE9, 39 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CEngineThemeDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x01235194
//   (RTTI .?AVCEngineThemeDef@@ : CParentDefClassBase); push 0xA4 = sizeof(CEngineThemeDef) (header assert).
// Shape: `return new CEngineThemeDef;` -- the new-expression's null test, then the inlined implicit ctor: CParentDefClassBase::CParentDefClassBase() 0x00430370
//   (??0CParentDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CEngineThemeDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CEngineThemeDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CEngineThemeDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#define FABLE_RETAIL_MINIMAP_THEME_GRID_PASS31
#define FABLE_RETAIL_PASS22_WATER_PATCH_LOAD
#define FABLE_RETAIL_CENGINETHEMEDEF_ALLOC
#define FABLE_RETAIL_CENGINETHEMEDEF_DEF_VIRTUALS
#include "fable_string.h"
#include "engine/CEngineThemeDef.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)

CDefClassBase* FABLE_FASTCALL CEngineThemeDef::Alloc()
{
    return new CEngineThemeDef;
}