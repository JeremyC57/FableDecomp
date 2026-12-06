// CWallMountEffectsDef::Alloc() -- the def factory: new CWallMountEffectsDef (operator new 0x00BFEA1A, 0x34 bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CWallMountEffectsDef@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x004D90C6, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CWallMountEffectsDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x0123D74C
//   (RTTI .?AVCWallMountEffectsDef@@ : CSubDefClassBase); push 0x34 = sizeof(CWallMountEffectsDef) (row assert).
// Shape: `return new CWallMountEffectsDef;` -- the new-expression's null test, then the inlined implicit ctor: CSubDefClassBase::CSubDefClassBase() 0x0044C0C0
//   (??0CSubDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CWallMountEffectsDef vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CWallMountEffectsDef's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CWallMountEffectsDef@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: no engine header models CWallMountEffectsDef, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CSubDefClassBase.h retail model (RTTI and the pool: CSubDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) at their
//   Ego_r offsets; sizeof asserted against the retail push. No ctor declared (R1).
// Overrides: both PDBs' CWallMountEffectsDef type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x004DEDAC (Ego_r.pdb + FableWin.pdb), Copy 0x004E1287 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x004D5C43 (FableWin.pdb name set only: one PDB).
// Enum EWallMountEffects: no shared header defines it; declared here as an MS forward enum, as engine/CDegradableDef.h does.
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CSubDefClassBase.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)
class CPersistContext;
#ifdef _MSC_VER
enum EWallMountEffects;
#else
enum EWallMountEffects { };
#endif
class CWallMountEffectsDef : public CSubDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    EWallMountEffects Effect;    // Ego_r +0x28
    float HealingAmount;    // Ego_r +0x2C
    long SecondsBetweenEffectUsesAllowed;    // Ego_r +0x30
};
FABLE_STATIC_ASSERT(sizeof(CWallMountEffectsDef) == 0x34);

CDefClassBase* FABLE_FASTCALL CWallMountEffectsDef::Alloc()
{
    return new CWallMountEffectsDef;
}