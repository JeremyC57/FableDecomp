// CAreaOfEffectAttackDef::Alloc() -- the def factory: new CAreaOfEffectAttackDef (operator new 0x00BFEA1A, 0x4C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CAreaOfEffectAttackDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E6CF3, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CAreaOfEffectAttackDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0124318C
//   (RTTI .?AVCAreaOfEffectAttackDef@@ : CParentDefClassBase); push 0x4C = sizeof(CAreaOfEffectAttackDef) (row assert).
// Shape: `return new CAreaOfEffectAttackDef;` -- the new-expression's null test, then the inlined implicit ctor: CParentDefClassBase::CParentDefClassBase() 0x00430370
//   (??0CParentDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CAreaOfEffectAttackDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CAreaOfEffectAttackDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CAreaOfEffectAttackDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: no engine header models CAreaOfEffectAttackDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) in Ego_r order; retail offsets = Ego_r - 4 (Ego_r's parent 0x3D, retail's 0x39);
//   `// Ego_r +0x..` comments give the Ego_r offsets; sizeof asserted against the retail push. No ctor declared (R1).
// Overrides: both PDBs' CAreaOfEffectAttackDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004E3F7B (Ego_r.pdb + FableWin.pdb), Copy 0x004E6CC1 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x004E3F77 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)
class CPersistContext;
class CAreaOfEffectAttackDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    long TrapIndex;    // Ego_r +0x40
    long ExplosionIndex;    // Ego_r +0x44
    float ObstructionRadius;    // Ego_r +0x48
    float ObstructionLifeTime;    // Ego_r +0x4C
};
FABLE_STATIC_ASSERT(sizeof(CAreaOfEffectAttackDef) == 0x4C);

CDefClassBase* FABLE_FASTCALL CAreaOfEffectAttackDef::Alloc()
{
    return new CAreaOfEffectAttackDef;
}