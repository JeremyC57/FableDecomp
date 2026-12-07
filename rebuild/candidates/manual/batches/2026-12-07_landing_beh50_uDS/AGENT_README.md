# runs/uDS (agent BEH50, 2026-12-07): the base-slot derived lines of landing beh48 -- the prototype vftables of 0x006F5C10 get the overrides' own spellings -- READY (independent)

2 rows, ACCEPT 2/2 strict headers + strict leaf (RELOCATION_MATCH + test PASS; logs/vland_s4.log, the final grade).

- 0x006F5C10 CCreatureActionBase::StatRegisterClass (self unchanged): new declaration-only opt-ins defined, so its prototype vftables bind 11 slots to the override's own
  PDB spelling (each the landed self at the slot's retail address) instead of the CCreatureActionBase / CCombatActionBase spelling. evidence/derived_lines_resolved.tsv
  maps each of the 11 skipped lines: ScreamerDrainAttack FinishAction (existing NF93 `_FINISHACTION`) + Clone (new `_CLONE`); NymphGetHitDie FinishAction (new
  `_FINISHACTION`); NymphGetHit Initialise + FrameUpdate (new `_OVERRIDES`); StrikeResponseScorpionKing Initialise (new `_INITIALISE`); GenericFireProjectileWeapon
  FinishAction (new `_PROTOTYPE_FINISHACTION`, inherited by HobbeSpellcasterFire); GenericStrikeResponseBase IsAlwaysPhysicsPushableBySelfAvoidance (new
  `_ISALWAYSPHYSICSPUSHABLE`, inherited by 5 tables); the row-local HobbeSpellcasterAim FinishAction + Initialise. Found here, same defect, not in the beh48 list:
  SummonerFlameSlice FinishAction slot 4 = 0x008CAD10 (new `_FINISHACTION`).
- 0x008C9FC0: respelt ?FinishAction@CCreatureAction_Die@@UAEXXZ (0x008ED830's PDB name: one name, two addresses) -> ?FinishAction@CCreatureAction_NymphGetHitDie@@UAEXXZ
  (Ego_r 0x00901650 + FableWin 0x02A2EFB0; RTTI-port label at this address), ported onto the NymphGetHitDie header (`_PROTOTYPE` + `_FINISHACTION`, the BanditKingGetHit
  FinishAction 0x008C92C0 define block).
- Slot derivation (logs/slotderive_006f5c10.txt, new object): the 11 slots now give 11 own-class, single-target pairs (no other binding of any of them;
  0x008C9FC0's becomes single on landing). The beh48 line 1 (?Clone@CCombatActionBase -> 0062f710, witness 00908160, the target's own self) is no longer
  multi-target once this lands: the coordinator's derived pass can apply it.
- vtgate2: 0x008C9FC0 GATE2 OK under VTG_EXTRA. 0x006F5C10 is not GATE2-clean at HEAD (996 BAD slots across its prototype tables, logs/vtgate2_head_006f5c10_full.txt, the HEAD source graded
  in this run): now 981 under VTG_EXTRA (logs/vtgate2_extra_006f5c10_full.txt), 0 new BAD lines (logs/vtgate2_new_bads.txt empty), the CCreatureAction_Die line gone.
  RULINGS_NEEDED 1. The new slot symbols are vftable relocations (not in the function body), so XCHECK (logs/relocs.txt) does not list them; vtgate2 checks them.
- pk_all: 0x006F5C10 EQ=44 NEQ=1, the NEQ (?_M_decrement@?$_Rb_global@_N@std@@..., STLport) present at HEAD too (evidence/PK_head_006f5c10.tsv): no gained NEQ. 0x008C9FC0 NEQ=0.
- hdrcheck2 (7 headers): default and every pre-existing macro `=same`; the new FABLE_RETAIL_CCOMBATACTION_GENERICSTRIKERESPONSEBASE_ISALWAYSPHYSICSPUSHABLE reads DIFF
  (a new macro on an unguarded class: the R49-1 case; RULINGS_NEEDED 2). Includer proof 28/28 SAME (rerun after the SummonerFlameSlice opt-in). Moved plain asserts pinned with FABLE_STATIC_ASSERT_AT at their
  old lines (NymphGetHit 14, GenericFireProjectileWeapon 12 / 61, SummonerFlameSlice 15 / 48 / 49).
- Callers: 0x008C9FC0 is referenced only by vftable 0x012640CC slot 4 (evidence/callers_scan.tsv). No table line binds the old spelling at 0x008C9FC0.
- Stock pre: claim hold only; no-claim PASS. EXPECTED_MOVES: 0x008C9FC0 rtti_conflict -> agree_pdb.
