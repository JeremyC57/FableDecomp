# B12A run-3 landing, 2026-12-08 (Account B): 0x006AA720

0x006AA720 CThingPlayerCreature::SetPlayerCreatureActionForMelee: RELOCATION_MATCH + `006aa720_TEST PASS` (strict headers), 9 grades.
Route (NOTES_006aa720.md): FableWin 0x01DEED50's statement order in the kickable block; GetSubDef<CKickableDef> visible but out of line
(FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE, shared CDefClassBase_GetSubDef.h) gives retail's fused `dec [ecx+4]; jne` release
(DIFFER(1224v1212) -> match); the Inferred FABLE_RETAIL_CCOMBATMANAGER_PROXIMITY_REF_INFERRED line (owner decision 2026-11-22).

Header opt-ins (add-only declarations, `HEADERS_006aa720.md`; existing static asserts pinned to their old lines with FABLE_STATIC_ASSERT_AT):
FABLE_RETAIL_CCOMBATACTION_STABTHING_CTOR (0x0087FDF0), FABLE_RETAIL_CCOMBATACTION_KICKTHINGONGROUND_CTOR (0x0087FD20),
FABLE_RETAIL_CCREATUREACTION_INTERRUPTABLEMIDATTACKAUTOTURN_CTORS (0x0087CDF0, 0x0087CEC0).

Local model: CCreatureAbilityDef is a quarantined class (`LOCAL_OK.tsv`; EXTRA_RULES 2026-11-20), modelled as the landed 0x0045933D does.
name_gate PASS with it. ECreatureAbility enumerators: one PDB set (FableWin.pdb). Test: links the row object, 21 scenarios; the action
ctors are extern "C" __fastcall stand-ins mapped with /alternatename (as landed test 0x008C3CE0); two mutants FAIL, empty object LINK_FAIL.
Pick-any: pickany_vs_retail all EQ; pk_all 9 EQ / 2 EQ_AMBIG / 71 NOADDR / 0 NEQ.
