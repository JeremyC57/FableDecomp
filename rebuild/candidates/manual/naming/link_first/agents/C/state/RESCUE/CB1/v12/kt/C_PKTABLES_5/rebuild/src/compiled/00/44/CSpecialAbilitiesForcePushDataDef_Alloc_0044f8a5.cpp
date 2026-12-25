// CSpecialAbilitiesForcePushDataDef::Alloc() -- the def factory: new CSpecialAbilitiesForcePushDataDef (operator new 0x00BFEA1A, 0x2C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CSpecialAbilitiesForcePushDataDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0044F8A5, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CSpecialAbilitiesForcePushDataDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x01232144
//   (RTTI .?AVCSpecialAbilitiesForcePushDataDef@@ : CSubDefClassBase); push 0x2C = sizeof(CSpecialAbilitiesForcePushDataDef) (row assert).
// Shape: `return new CSpecialAbilitiesForcePushDataDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CSpecialAbilitiesForcePushDataDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CSpecialAbilitiesForcePushDataDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CSpecialAbilitiesForcePushDataDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: no engine header models CSpecialAbilitiesForcePushDataDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CSubDefClassBase.h retail model (RTTI and the pool: CSubDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) at their
//   Ego_r offsets; sizeof asserted against the retail push. No ctor declared (R1).
// Overrides: both PDBs' CSpecialAbilitiesForcePushDataDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004525A3 (Ego_r.pdb + FableWin.pdb), Copy 0x00453AC7 (FableWin.pdb name set only: one PDB), GetSizeofClass 0x0044C329 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)
class CPersistContext;
class CSpecialAbilitiesForcePushDataDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    float Damage;    // Ego_r +0x28
};
FABLE_STATIC_ASSERT(sizeof(CSpecialAbilitiesForcePushDataDef) == 0x2C);

CDefClassBase* FABLE_FASTCALL CSpecialAbilitiesForcePushDataDef::Alloc()
{
    return new CSpecialAbilitiesForcePushDataDef;
}