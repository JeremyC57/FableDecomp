// CMeleeCombatKnockdownEffects::Alloc() -- the def factory: new CMeleeCombatKnockdownEffects (operator new 0x00BFEA1A, 0x5C bytes) with the compiler-generated default constructor inlined
// Leaf: ?Alloc@CMeleeCombatKnockdownEffects@@SIPAVCDefClassBase@@XZ
// Retail: Fable.exe @ 0x00462654, 36 bytes, static __fastcall, plain `ret`. Identity: ?Alloc@CMeleeCombatKnockdownEffects@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb); vftable 0x01234DC4
//   (RTTI .?AVCMeleeCombatKnockdownEffects@@ : CParentDefClassBase); push 0x5C = sizeof(CMeleeCombatKnockdownEffects) (row assert).
// Shape: `return new CMeleeCombatKnockdownEffects;` -- the new-expression's null test, then the inlined implicit ctor: CParentDefClassBase::CParentDefClassBase() 0x00430370
//   (??0CParentDefClassBase@@QAE@XZ, Ego_r.pdb + FableWin.pdb; landed row) on the block, then the CMeleeCombatKnockdownEffects vftable store (/Os: `pop ecx`).
// R1 (owner 2026-12-06): Ego_r.pdb and FableWin.pdb type records mark CMeleeCombatKnockdownEffects's default ctor compiler-generated, so no ctor is declared; VC7.1
//   expands the implicit one here as retail did and emits its COMDAT ??0CMeleeCombatKnockdownEffects@@QAE@XZ (FableWin.pdb name set only: one PDB), the retail out-of-line copy.
// Class: no engine header models CMeleeCombatKnockdownEffects, so it is declared here (precedent: landed 0x004E4624 CThunderBattleDef::Alloc) on the shared
//   engine/CParentDefClassBase.h retail model (RTTI and the pool: CParentDefClassBase), with the Ego_r.pdb members (ghidra_out/struct_layouts_egor.tsv) in Ego_r order; retail offsets = Ego_r - 4 (Ego_r's parent 0x3D, retail's 0x39);
//   `// Ego_r +0x..` comments give the Ego_r offsets; sizeof asserted against the retail push. No ctor declared (R1).
// Overrides: both PDBs' CMeleeCombatKnockdownEffects type records declare Transfer / Copy / GetSizeofClass; the retail RTTI vftable placement (labels_rtti_port.tsv):
//   Transfer 0x00458C9D (Ego_r.pdb + FableWin.pdb), Copy 0x004625F8 (Ego_r.pdb + FableWin.pdb), GetSizeofClass 0x00458C99 (FableWin.pdb name set only: one PDB).
#define FABLE_RETAIL_CCHARSTRING
#define FABLE_RETAIL_CDEFSTRINGTABLE
#define FABLE_RETAIL_DEF_CLASS_BASE
#include "fable_string.h"
#include "engine/CParentDefClassBase.h"
#pragma optimize("s",on)
// (the size pragma follows the includes, so the shared headers' inline COMDATs keep the command-line /O2, as retail's copies)
class CPersistContext;
class CMeleeCombatKnockdownEffects : public CParentDefClassBase {
public:
    static CDefClassBase* FABLE_FASTCALL Alloc();
    virtual void Transfer(CPersistContext&);
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
    long BlendInFrames;    // Ego_r +0x40
    long BlendOutFrames;    // Ego_r +0x44
    long AttackerLightingChannel;    // Ego_r +0x48
    long TargetLightingChannel;    // Ego_r +0x4C
    long EnvironmentTheme;    // Ego_r +0x50
    bool CameraFOVChange;    // Ego_r +0x54
    bool CameraPan;    // Ego_r +0x55
    float AttackerAndTargetSpeedMultiplier;    // Ego_r +0x58
    bool PauseEntities;    // Ego_r +0x5C
    bool NonAttackingEntities;    // Ego_r +0x5D
    bool AttackerInvulnerable;    // Ego_r +0x5E
};
FABLE_STATIC_ASSERT(sizeof(CMeleeCombatKnockdownEffects) == 0x5C);

CDefClassBase* FABLE_FASTCALL CMeleeCombatKnockdownEffects::Alloc()
{
    return new CMeleeCombatKnockdownEffects;
}