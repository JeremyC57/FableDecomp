// CAbilityDef::Alloc() -- the def factory: new CAbilityDef (operator new 0x00BFEA1A, 0x2C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CAbilityDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0044FF53, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CAbilityDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x012328E4
//   (RTTI .?AVCAbilityDef@@ : CSubDefClassBase); push 0x2C = sizeof(CAbilityDef) (row assert).
// Shape: `return new CAbilityDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CAbilityDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CAbilityDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CAbilityDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: no engine header models CAbilityDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CSubDefClassBase.h retail model (RTTI and the pool: CSubDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) at their
//   Ego_r offsets; sizeof asserted against the retail push. No ctor declared (R1).
// Overrides: both PDBs' CAbilityDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x00452DF1 (Ego_r.pdb + FableWin.pdb), Copy 0x004540D3 (FableWin.pdb name set only: one PDB), GetSizeofClass 0x0044C627 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#include "engine/EHeroAbility.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)
class CPersistContext;
class CAbilityDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    EHeroAbility Ability;    // Ego_r +0x28
};
FABLE_STATIC_ASSERT(sizeof(CAbilityDef) == 0x2C);

CDefClassBase* FABLE_FASTCALL CAbilityDef::Alloc()
{
    return new CAbilityDef;
}