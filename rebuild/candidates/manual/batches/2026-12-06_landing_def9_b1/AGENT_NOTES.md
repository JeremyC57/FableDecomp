# Agent DEF9 (2026-12-06): the def lane after DEF8 (worktree $S/w23/wt_DEF9, HEAD 0078ee824e)

## Status (kept current)
| folder | rows | state |
|---|---|---|
| batches/b1 | 0x0062CA20 CWorld::EAToggleViewHeroMode (new) | READY: RM PASS strict, pk 7 EQ / 0 NEQ, relsym 0, vtgate clean; existing opt-ins only |
| batches/b3 | 0x0062B5B0 CWorld::EACreatureUseObject (new) | READY pending HEADER_REQUESTS 1 (engine/CTCActionUseBase.h opt-in VSLOT29; overlay b3/HEADERS, =same, 102 includers identical): RM PASS strict, pk 5 EQ / 0 NEQ, relsym 0, vtgate clean |
| runs/cab6 | 0x00856190 / 0x008562D0 / 0x008562E0 / 0x008562F0 / 0x00856300 CCombatActionBase virtuals (PRIORITY def11) | READY: MATCH PASS strict x5, pk 0 NEQ, relsym 0, vtgate 0; tracker measured (4 agree_pdb, 0x008562F0 split_fixable: the stand-in table line of witness 0x006F5700, HEADER_REQUESTS 2); the nf324 port (closes 4 T3 lines) |
| runs/sheatheG | 0x006A08F0 ??_GCCreatureAction_SheatheItemToInventory (PRIORITY def11) | READY, one ruling (RULINGS 5: the owners 0x0069FFD0 / 0x0069EF80 emit a 43-byte NEQ copy of this ??_G): RM PASS strict, pk 0 NEQ, vtgate 70 slots 0 unbound; relabel.tsv; tracker agree_pdb; route4-identity fix |
| runs/trophy | 0x006DD980 SheatheTrophy port (PRIORITY def11) + Clone 0x006DFCE0 + ??_G 0x006DF9B0 | READY pending RULINGS 1: RM PASS strict x3, pk 0 NEQ, vtgate 70 slots 0 unbound (v00 gone); one add-only opt-in COPYCTOR_DECL on the granted SheatheItemToInventory.h (=same, 20 includers identical); tracker 2 x rtti_identified -> agree_pdb |
| batches/b2 | 0x0062D190 CWorld::EAUseProjectileWeaponThirdPerson (new) | HELD: DIFFER 493 v 492, one register (below) |

After BEH11's landing: gen/stale.sh 0 STALE on every run; every row source preprocesses identically against the repo's rebuild/include
(overlay first) and the worktree's (ppcheck); both overlays are add-only against the repo copies (14 / 7 lines added, 0 removed).
Table lines witnessed by the ported rows: only 0x006DD980's two (??_7CCreatureAction_SheatheTrophy, ShowTrophy::FinishAction), both still
referenced; ??0CCreatureAction_SheatheItemToInventory@@QAE@ABV0@@Z is bound at 0x006A0C50 (Clone's callee). No table change in any run.

Every run: land_check pre (from the repo root) passes screen, stops at the claim check (no DEF9 claim line: the coordinator's); the per-row T3
holds were read with land_check.t3_mentions (no git): see each run's evidence/land_check_pre.txt. I ran no git command.

**Landing order:** b1, cab6, sheatheG are independent. trophy after sheatheG is not required (different rows) but both touch
engine/CCreatureAction_SheatheItemToInventory.h only through trophy's overlay (sheatheG uses no new macro): land trophy's HEADERS/ with trophy.
b3 lands with (or after) its CTCActionUseBase.h opt-in. b2 is held. R522_7.tsv states rename / port for every row.

## Notes / recipes
- gen/ = DEF8's set retargeted to DEF9 (vtgate_names.pkl rebuilt against wt_DEF9). New: gen/gradeN.sh (new-row batch grade: mkb, clang gate,
  oracle, strict vland, vtgate, pk_all per row, relsym), gen/cmpraw.sh (function bytes from the COFF section; `$L` label symbols cut objdump's
  --disassemble=sym), gen/ppincluders.sh (every landed includer of a header preprocessed with / without $A/HEADERS).
- gen/mkb.py fix: payload `flags` must be a LIST (vland does `list(c.get("flags"))`: a string "/GS" became ['/','G','S']).
- vland's lvw objects are the LAST sweep variant when a row DIFFERs: compare with gen/cl1.sh objects, not lvw.
- CTCActionUseBase.h: VSLOTS alone puts IsUsableWhileThingPerformingAction / IsToActuallyUse... at slots 29 / 30 (retail 30 / 31; slot 29 is
  GetWhenToActivate). Any row calling them needs VSLOT29 (requested).
- ??_G emission (sheatheG, trophy): VC7.1 inlines the counted-pointer release into a ??_G only when the class's implicit ??1 is also
  instantiated in the TU (a dtor emitter, or a stack object of the class); the ctor alone gives a 43-byte ??_G calling ~CCountedPointer. A
  delete-new(copy) harness pulls the implicit copy-ctor chain in and gains NEQ COMDATs (0x0062EBC0, 0x00A01C50, 0x004D6915, 0x006A0C50).
- pk_all "NEW addr retail_len obj_len" pairs: the first number is the object's length, read the bytes before calling it a catalog artefact.
- standin_leaf reads the catalog spelling `scalar_deleting_destructor' (underscores) as another function: relabel to `scalar deleting destructor'.
- 0x0062D190: all but the tail `mov al,[0x01375751]` (A0 moffs, 5 bytes): VC7.1 picks dl (8A 15, 6 bytes). Tried: ternary, local mode,
  if/else, `== true`, inverted, static_cast, inline returning the mode / the flag, flattened early returns, GetTargetingFlags & 4, nested if, bool
  local, assignment-then-if: all dl or worse. The nested-if form (temporary destroyed before the weapon test) fixed everything else.
- The anonymous-namespace hrdummy class reaches a CWorld row by including the owner row (0x0062D190 does, Option S): its ctor is called direct.
- 0x00668610 needs nothing more (HELD.tsv); 0x006924B0's 17 binders are BEH-set ports.
