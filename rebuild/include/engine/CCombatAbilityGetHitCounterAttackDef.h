#ifndef FABLE_ENGINE_CCOMBATABILITYGETHITCOUNTERATTACKDEF_H
#define FABLE_ENGINE_CCOMBATABILITYGETHITCOUNTERATTACKDEF_H
// Original PDB type and retail layout evidence: Codex pass 11 row 0x007355F0 NAMING_EVIDENCE.md.
#include "engine/CCombatAbilityAttackBase.h"
#ifdef FABLE_RETAIL_CCOMBATABILITYGETHITCOUNTERATTACKDEF_ALLOC
// Opt-in (wfE11, 2026-11-15, row 0x0044C72B CGameDefinitionManager::InitAndCompile, which registers its address): the static allocator
// ?Alloc@CCombatAbilityGetHitCounterAttackDef@@SIPAVCDefClassBase@@XZ (Ego_r.pdb + FableWin.pdb). Declaration only (elaborated `class`: needs no include); no layout change.
#ifdef FABLE_RETAIL_CCOMBATABILITYGETHITCOUNTERATTACKDEF_DEF_OVERRIDES
// Opt-in (agent DEF, 2026-12-06, round two, row 0x0044FD7E CCombatAbilityGetHitCounterAttackDef::Alloc): declarations only, no layout change; keeps the ALLOC declaration.
// ??0CCombatAbilityGetHitCounterAttackDef@@QAE@XZ (FableWin.pdb name set only: one PDB) is the landed out-of-line default constructor 0x0044C565, reached by a tail `jmp`;
// both PDBs' type records list it user-declared. Overrides both PDBs' CCombatAbilityGetHitCounterAttackDef records declare, at the RTTI vftable placement
// (ghidra_out/labels_rtti_port.tsv; symbols in the FableWin.pdb name set, one PDB unless noted): ?Copy@CCombatAbilityGetHitCounterAttackDef@@UAEXPBVCDefClassBase@@@Z 0x00453F3F, ?GetSizeofClass@CCombatAbilityGetHitCounterAttackDef@@UAEKXZ 0x0044C579.
// Transfer comes from CCombatAbilityAttackBase (FABLE_RETAIL_CCOMBATABILITYATTACKBASE_TRANSFER).
class CCombatAbilityGetHitCounterAttackDef:public CCombatAbilityAttackBase {public: static class CDefClassBase* FABLE_FASTCALL Alloc(); CCombatAbilityGetHitCounterAttackDef(); virtual void Copy(const CDefClassBase*); virtual unsigned long GetSizeofClass();};
#else
class CCombatAbilityGetHitCounterAttackDef:public CCombatAbilityAttackBase {public: static class CDefClassBase* FABLE_FASTCALL Alloc();};
#endif
#else
class CCombatAbilityGetHitCounterAttackDef:public CCombatAbilityAttackBase {};
#endif
#endif
