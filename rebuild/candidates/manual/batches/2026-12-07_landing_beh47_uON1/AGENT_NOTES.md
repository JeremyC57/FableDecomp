# Agent BEH47 (2026-12-07): behaviour lane after BEH46 (worktree wt_BEH47)

Tools: BEH46's tools/ copied and repointed (agentBEH47 / wt_BEH47 / claim tag BEH47); new: gen_oc47.py (gen_oc46 with the run name, landing beh46 ruling 1 and
derived head fields: vftable from the sequence header, length from the catalog, the "Was" stand-ins from orig/), runfiles.sh (evidence + empty record files).
trk/rec.json rebuilt on wt_BEH47's HEAD (headrec.sh). git: none run (naming_status under the nogit shim; lcnc.sh drops it for land_check). Every grade, compile and
land_check waited on $S/LANDING_IN_PROGRESS (one landing happened mid-session; the waits held). No background job left; no lvw* dir left; census objects deleted.
Headers: every run's HEADERS/ is authoritative; all add-only. Outside the brief's named list (the BEH45/46 "action headers" set): CCombatSequence_WillForcePushLongRange.h
(uON3, a sequence header, `_ONCREATE`) and three NEW hand-written action headers, CCreatureAction_ForcePushInto.h (uON2 / uGD), _TrollIdle.h and _MidAttack360.h (uON4)
(RULINGS_NEEDED 1); every other edited header is a CCreatureAction_* action header; all (hdrcheck2 default + every macro `=same`, includer proofs all SAME); none is in BRIEF_DEF38.md's set
(inventory / def headers); stlport/fable_containers.h NOT edited.

## Landing order (mandatory: the shared-line deletes of uON2 / uON4 assume the earlier runs, and the cumulative EXPECTED_MOVES per run are steps in this order)
1. **runs/uON1** (10 rows) -- independent.
2. **runs/uON2** (3 rows) -- after uON1 (its 2 deletes retire stand-ins a uON1 row also emitted).
3. **runs/uON3** (3 rows) -- third (grades on HEAD alone; its step moves nothing).
4. **runs/uON4** (11 rows) -- after uON1 and uON2 (its 2 shared nf303 deletes). HAND_TABLE_CHANGES 1 rewitness (top-level copy = uON4's).
5. **runs/uGD** (3 rows) -- with or after uON2 (same three headers, byte-identical).
6. **runs/uLC2** (2 rows) -- last: T3_PULL nf303; land_check needs T3PORT="008b0ab0:nf293 008b0b10:nf303" (RULINGS_NEEDED 3).
Cumulative trksim in this order (ALL_EXPECTED_MOVES.tsv; each run's EXPECTED_MOVES.tsv is its step): 21 moves = 12 -> agree_pdb (0x008B0B10, 0x008B0650,
0x008B8190, 0x008BFBE0, 0x008BFD00, the four Fodder ctors, 0x0097CF30, 0x0097CFF0), 7 ctor addresses split_unknown -> split_fixable, and uGD's 3 rtti_identified -> agree_pdb.
Per step: uON1 8, uON2 1, uON3 0, uON4 9, uGD 3, uLC2 0.

## Gates (32 rows graded; 32 ACCEPT; one second attempt: 0x00909070; uON1-uON4 re-graded after comment-only edits: Identity lines now cite Ego_r + FableWin, pdbq-checked on all 27 Leafs)
Strict headers + strict leaf 32/32 RELOCATION_MATCH + test PASS; pk_all NEQ=0 except 0x00909070's GetSubDef<CThunderBattleDef> pick-any copy (symeq identical,
sha f3d3c7ee30bb, to the copy the landed witness 0x008DD7E0 already emits; HEAD's source emitted a NEQ made-up copy at the same address, so no copy is gained;
EXTRA_RULES 2026-11-24 conditions 1 / 3 / 4 met, condition 2 by the no-body probe (DIFFER 216v206); T3 nf308 half addressed, not pulled); vtgate2 GATE2 OK on every row (the inline-ctor vtables of uON2 / uGD: 81 slots,
slot 0 bytes EQ); wsweep: only each run's own TABLE_CHANGES / HAND lines MISS; land_check pre (no-claim) PASS on every run (uLC2 with T3PORT).
Evidence: runs/*/evidence/retail_<addr>.dis (address + mnemonic); uON3/evidence/census_head_standins.tsv (symbol names only).

## Scope 1: nf303 closed (object census, not a table read)
census.sh compiled every retail caller of 0x008B0B10 / 0x008B0650 / 0x00905FD0 / 0x008E3240 / 0x008BB450 at HEAD (66 landed rows) and censcan.py listed the
stand-in symbols each object references: `?AddAction@CCombatSequenceBase_008b0650@@...` and `?OnCreate@CCombatSequenceBase_008b0650@@UAEXXZ` = exactly the 24 rows,
`?AddAction@CCombatSequenceBase@@...` = exactly 0x00909070 / 0x009091D0 / 0x00909520. All 27 are ported (uON1 10, uON2 3, uON3 3, uON4 11); both AddAction lines
are deleted (uON3, uON4), so 0x008B0B10 carries only `?PushAction@CCombatSequenceBase@@IAEXAAVCCombatAction@@@Z` and uLC2 pulls the nf303 line.
`?Reset@CCountedPointer@@QAEXPAVCCombatActionBase@@@Z` (0x00905FD0, not nf303) has 7 emitters outside the 27 (0x00906050 0x009067B0 0x009079C0 0x00907D00
0x00909E30 0x00909FD0 0x0090A1F0): rewitnessed to 0x00906050 (HAND).

## nf293 (0x008B0AB0, CCombatSequenceBase family unit): what stays open after these runs
- The 60 CCombatSequence `??_G` rows (made-up `?ScalarDeletingDestructor@<C>@@QAEPAXI@Z` selves calling `?Dtor@T@@QAEXXZ`; HELD.tsv; scope 2, not started).
- The action ctors the OnCreate rows call, still pointer-form selves (split_fixable after uON4): 0x008B8200, 0x00906B40, 0x00908000, 0x00908160, 0x00908340
  (+ its caller 0x00907D00), 0x00908270, 0x0090A700, 0x0090A690, 0x008BC8C0 (JJ -> JM), 0x008BB450, 0x008BB500 (NAME_FIXES leads).
- 0x008BFD60: the made-up `??0CCombatAction_GenericResponseToDrain@@...` binder of 0x00909FD0 (an InterruptableNearAttack local declarer, scope 3).
- 0x008B3350 `_M_insert_overflow` (def-lane header request, carried).
- The other sequence rows that still declare a row-local CCombatSequenceBase (source grep: 0x00907D00, 0x009079C0, 0x00907E00, 0x00908810, 0x00909E30, 0x0090A1F0,
  0x00906050, ... and the 0x008B55xx-0x008B64xx GetName / slot rows): no stand-in table line found at 0x008B0B10 / 0x008B0650 by the census, but they are
  family members still on local models.
Post-port scan: the 27 ported objects reference none of the stand-ins (relocs.txt, zero hits).
Closed: nf303 (27 rows + the two AddAction lines + the 0x008B0650 OnCreate stand-in line).

## Recipe notes
- gen_oc47.py: the 24 `_008b0650` rows are one shape; the action ctor needs only a declaration (`_CTOR`) in its header, inside the VIRTUAL_MODEL class (or the
  `_PROTOTYPE` / `_MAZE` class where that is the header's polymorphic form). Where the anchor slot is `protected:`, open the block with `public:`.
- A sequence whose action ctor retail inlines (BanditKingBackOff / Advance over Strafe*, ForcePushInto) needs an `_INLINE_CTOR`; the OnCreate object then emits the
  vtable and a `??_E` in slot 0, and the class's made-up `??_G` row is the next cheap port (uGD).
- Troll* headers derived from TrollWhackGroundBase need FABLE_RETAIL_CCREATUREACTION_TROLLWHACKGROUNDBASE_CLASS (the static assert fails without it).
- 0x00909070: a CDefPointer local filled by GetSubDef is kept in a register only when the GetSubDef body is visible (CDefClassBase_GetSubDef.h +
  FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_NOINLINE); with the declaration alone the release reloads and the frame differs (DIFFER 216v206). Already a header comment.
- CCombatSequence_WillForcePushLongRange.h has an older opt-in (`FABLE_RETAIL_CCOMBATSEQUENCE_WILLFORCEPUSHLONGRANGE`, IsValid only); OnCreate added as `_ONCREATE`.
- Census before any shared-line delete: one witness per symbol hides emitters (BEH46); census.sh + censcan.py over every retail caller settles it.
- No DESCRIPTIVE_NAMES (every name is PDB: Ego_r / FableWin, one-PDB ones noted), no R522-7 (all ports), no derived `??_E` slot line proposed, no pool batch.
