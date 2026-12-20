# LF1_DMGFX_1: CThingCreatureBase::GetDamageEffect and CThingGameObject::IsVulnerableToMelee define their PDB names, and CCreatureActionKickCreature::PerformAction calls them through the shared headers

LF1 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF1_DMGFX_1.tsv`, `logs/edits.patch`). Built at 9afac5a859. Gated at 9afac5a859: `KIT_LF1_DMGFX_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x00661EE0 `?GetDamageEffect@CThingCreatureBase@@QBEKXZ` (was `?CountReferences@@YIHPAUOuter@@@Z`), 0x00838A30 `?IsVulnerableToMelee@CThingGameObject@@QBE_NXZ` (was `?AreDefaultValsApplied@CPersistContext_TransferableSubComponent_CCreatureStatsDef_@@QAIEPAX@Z`).

**Headers.** engine/CThingCreatureBase.h: guarded opt-in FABLE_RETAIL_CTHINGCREATUREBASE_GETDAMAGEEFFECT; engine/CThingGameObject.h: guarded opt-in for IsVulnerableToMelee (declarations only).

**Folded binder.** 0x008444A0 CCreatureActionKickCreature::PerformAction is ported onto the shared headers and binds both rows.
Ownership (main ruling 1): link_first ownership; only codex and in-flight addresses are refused. Resumed by LF5 after the 2026-12-19 stop (kit sources from rebuild/candidates/manual/wip/2026-12-19).

**Oracle names (2).** ORACLE_EDITS.tsv sets the auto-re-candidates name of 0x00661EE0 (`_global::GetMember_dword0xe0_deref0xf8_00661ee0` -> `CThingCreatureBase::GetDamageEffect`), 0x00838A30 (`CPersistContext_TransferableSubComponent<CCreatureStatsDef>::AreDefaultValsApplied` -> `CThingGameObject::IsVulnerableToMelee`).

**Link items cleared (2).** 0x00661EE0 (C_strong) and 0x00838A30 (U_split_alias_fixes): each defines its own PDB spelling; the binder 0x008444A0 calls both.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (2).** 00661ee0 split_unknown -> agree_pdb; 00838a30 split_unknown -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: CThingCreatureBase::GetDamageEffect and CThingGameObject::IsVulnerableToMelee define their PDB names, and CCreatureActionKickCreature::PerformAction calls them through the shared headers, 2 rows, 2 tracker moves (LF1 kit LF1_DMGFX_1)`
- Body: `CThingCreatureBase::GetDamageEffect 0x00661EE0 and CThingGameObject::IsVulnerableToMelee 0x00838A30 take their PDB names; KickCreature 0x008444A0 binds them. Built at 9afac5a859: 2 moves expected (split_unknown -> agree_pdb).`
