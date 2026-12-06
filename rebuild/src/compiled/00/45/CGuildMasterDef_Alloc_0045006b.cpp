// CGuildMasterDef::Alloc() -- the def factory: new CGuildMasterDef (operator new 0x00BFEA1A, 0x30 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CGuildMasterDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x0045006B, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CGuildMasterDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x01232A84
//   (RTTI .?AVCGuildMasterDef@@ : CSubDefClassBase); push 0x30 = sizeof(CGuildMasterDef) (row assert).
// Shape: `return new CGuildMasterDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CGuildMasterDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CGuildMasterDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CGuildMasterDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: no engine header models CGuildMasterDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CSubDefClassBase.h retail model (RTTI and the pool: CSubDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) at their
//   Ego_r offsets; sizeof asserted against the retail push. No ctor declared (R1).
// Overrides: both PDBs' CGuildMasterDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004530BB (Ego_r.pdb + FableWin.pdb), Copy 0x00454248 (FableWin.pdb name set only: one PDB), GetSizeofClass 0x0044C67F (FableWin.pdb name set only: one PDB).
// Length: 36 bytes, not the pool's 32: the null path's `xor eax,eax; pop esi; ret` tail is at 0x0045008B..0x0045008E and the
//   next function, ??_G (vftable slot 0), starts at 0x0045008F; the pool cut the row before that tail.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)
class CPersistContext;
class CGuildMasterDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    float MinSecondsBetweenTeleport;    // Ego_r +0x28
    float MinSecondsBetweenWillUse;    // Ego_r +0x2C
};
FABLE_STATIC_ASSERT(sizeof(CGuildMasterDef) == 0x30);

CDefClassBase* FABLE_FASTCALL CGuildMasterDef::Alloc()
{
    return new CGuildMasterDef;
}