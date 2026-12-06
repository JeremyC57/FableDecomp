// CWaspQueenBattleDef::Alloc() -- the def factory: new CWaspQueenBattleDef (operator new 0x00BFEA1A, 0x40 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CWaspQueenBattleDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004E46A4, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CWaspQueenBattleDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x01242DD4
//   (RTTI .?AVCWaspQueenBattleDef@@ : CParentDefClassBase); push 0x40 = sizeof(CWaspQueenBattleDef) (row assert).
// Shape: `return new CWaspQueenBattleDef;` -- the new-expression's null test, then the inlined implicit ctor: CParentDefClassBase::CParentDefClassBase() 0x00430370
//   (??0CParentDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CWaspQueenBattleDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CWaspQueenBattleDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CWaspQueenBattleDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: no engine header models CWaspQueenBattleDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) in Ego_r order; retail offsets = Ego_r - 4 (Ego_r's parent 0x3D, retail's 0x39);
//   `// Ego_r +0x..` comments give the Ego_r offsets; sizeof asserted against the retail push. No ctor declared (R1).
// Overrides: both PDBs' CWaspQueenBattleDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004E39A2 (Ego_r.pdb + FableWin.pdb), Copy 0x004E468B (FableWin.pdb name set only: one PDB), GetSizeofClass 0x004E399E (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)
class CPersistContext;
class CWaspQueenBattleDef : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    long NumFramesPauseBetweenAttacks;    // Ego_r +0x40
};
FABLE_STATIC_ASSERT(sizeof(CWaspQueenBattleDef) == 0x40);

CDefClassBase* FABLE_FASTCALL CWaspQueenBattleDef::Alloc()
{
    return new CWaspQueenBattleDef;
}