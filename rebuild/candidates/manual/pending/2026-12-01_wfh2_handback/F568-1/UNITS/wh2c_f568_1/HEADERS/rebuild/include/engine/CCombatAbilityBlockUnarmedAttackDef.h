#ifndef FABLE_ENGINE_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_H
#define FABLE_ENGINE_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_H
// Original PDB type and retail layout evidence: Codex pass 11 row 0x007355F0 NAMING_EVIDENCE.md.
#include "engine/CCombatAbilityBlockDefBase.h"
#ifdef FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_STATGETTYPENAME
// Opt-in (wfh2 WH2C, F568-1, row 0x00734320 with FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE): FableWin.pdb
// ?StatGetTypeName@CCombatAbilityBlockUnarmedAttackDef@@SI?AVCCharString@@XZ, inline in retail (the class-name literal 'CCombatAbilityBlockUnarmedAttackDef' that
// CDefClassBase::GetSubDef<CCombatAbilityBlockUnarmedAttackDef> builds for its GetPSubDefInfo lookup), so the shared GetSubDef body compiles for this T.
// Keeps the ALLOC declaration when that opt-in is also defined. Needs fable_string.h's retail CCharString (FABLE_RETAIL_CCHARSTRING). No layout change.
#include "fable_string.h"
class CCombatAbilityBlockUnarmedAttackDef:public CCombatAbilityBlockDefBase {
public:
 static CCharString FABLE_FASTCALL StatGetTypeName() { return CCharString("CCombatAbilityBlockUnarmedAttackDef", -1); }
#ifdef FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_ALLOC
 static class CDefClassBase* FABLE_FASTCALL Alloc();
#endif
};
#else
#ifdef FABLE_RETAIL_CCOMBATABILITYBLOCKUNARMEDATTACKDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CCombatAbilityBlockUnarmedAttackDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
class CCombatAbilityBlockUnarmedAttackDef:public CCombatAbilityBlockDefBase {public: static class CDefClassBase* FABLE_FASTCALL Alloc();};
#else
class CCombatAbilityBlockUnarmedAttackDef:public CCombatAbilityBlockDefBase {};
#endif
#endif
#endif
