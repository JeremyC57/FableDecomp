#ifndef FABLE_ENGINE_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_H
#define FABLE_ENGINE_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_H
// Original PDB type and retail layout evidence: Codex pass 11 row 0x007355F0 NAMING_EVIDENCE.md.
#include "engine/CCombatAbilityBlockDefBase.h"
#ifdef FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_STATGETTYPENAME
// Opt-in (wfh2 WH2C, F568-1, row 0x00734320 with FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE): FableWin.pdb
// ?StatGetTypeName@CCombatAbilityBlockLightWeaponAttackDef@@SI?AVCCharString@@XZ, inline in retail (the class-name literal 'CCombatAbilityBlockLightWeaponAttackDef' that
// CDefClassBase::GetSubDef<CCombatAbilityBlockLightWeaponAttackDef> builds for its GetPSubDefInfo lookup), so the shared GetSubDef body compiles for this T.
// Keeps the ALLOC declaration when that opt-in is also defined. Needs fable_string.h's retail CCharString (FABLE_RETAIL_CCHARSTRING). No layout change.
#include "fable_string.h"
class CCombatAbilityBlockLightWeaponAttackDef:public CCombatAbilityBlockDefBase {
public:
 static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CCombatAbilityBlockLightWeaponAttackDef", -1); }
#ifdef FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_ALLOC
 static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
#ifdef FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_DEF_OVERRIDES
    // Opt-in (agent DEF, 2026-12-06, row 0x00454A1C CCombatAbilityBlockLightWeaponAttackDef::Alloc): declarations only, no layout change.
    // ??0CCombatAbilityBlockLightWeaponAttackDef@@QAE@XZ (FableWin.pdb name set only: one PDB) is the landed out-of-line default constructor 0x00453E84; Alloc reaches it by a tail `jmp` after operator new.
    // Ego_r.pdb and FableWin.pdb type records list this default ctor as user-declared (not compiler-generated), as declared here.
    // CDefClassBase pure-virtual overrides that both PDBs' CCombatAbilityBlockLightWeaponAttackDef type records declare, at the addresses the retail RTTI vftable placement
    // (ghidra_out/labels_rtti_port.tsv) names:
    //   ?Copy@CCombatAbilityBlockLightWeaponAttackDef@@UAEXPBVCDefClassBase@@@Z 0x00461B98 (FableWin.pdb name set only: one PDB)
    //   ?GetSizeofClass@CCombatAbilityBlockLightWeaponAttackDef@@UAEKXZ 0x00453E9A (Ego_r.pdb + FableWin.pdb)
public:
    CCombatAbilityBlockLightWeaponAttackDef();
    virtual void Copy(const CDefClassBase*);
    virtual unsigned long GetSizeofClass();
#endif
};
#else
#ifdef FABLE_RETAIL_CCOMBATABILITYBLOCKLIGHTWEAPONATTACKDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CCombatAbilityBlockLightWeaponAttackDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
class CCombatAbilityBlockLightWeaponAttackDef:public CCombatAbilityBlockDefBase {public: static class CDefClassBase* FABLE_FASTCALL Alloc();};
#else
class CCombatAbilityBlockLightWeaponAttackDef:public CCombatAbilityBlockDefBase {};
#endif
#endif
#endif
