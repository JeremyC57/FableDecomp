# runs/hrdummy (agent DEF8, 2026-12-06): the ?A0x13af75c9::CCreatureAction_HeroRangedWeaponUseDummy unit (NAME_FIXES_QUEUE PRIORITY def9 0x0062E9B0)

land_scripted run dir (unit_fix shape, Option S), 4 rows, worktree wt_DEF8 83198efed4. Unblocks 0x0062D190 (CWorld, BEST AFTER). DEF7 ruling 1 applied:
the exe's RTTI hash ?A0x13af75c9 on Names lines / catalog; Clone (slot 11) respelt in the same run; ??_G (slot 0) too. Slot 12 (0x0062EAE0, a `ret`)
was a gapscan stand-in (`?Hook@T@@QAEXXZ`): R524-1 needs it respelt as well, so it is in the unit.

| row | old self (self_symbols.tsv) | new self (Leaf stops at ?A0x; Names line has the retail hash) | sources |
|---|---|---|---|
| 0062e9b0 owner | ??0CCreatureAction_HeroRangedWeaponUseDummy@@QAE@PAVCThingCreatureBase@@@Z | ??0CCreatureAction_HeroRangedWeaponUseDummy@?A0x13af75c9@@QAE@AAVCThingCreatureBase@@@Z | Ego_r 006722b0 + FableWin 023dccb0 |
| 0062f380 S | ?Clone@CCreatureAction_HeroRangedWeaponUseDummy@@QAEPAVCCombatActionBase@@XZ | ?Clone@...@?A0x13af75c9@@UBEPAVCCreatureActionBase@@XZ | Ego_r 00672700 + FableWin 023dcd00; slot 11 |
| 0062eae0 S | ?Hook@T@@QAEXXZ (gapscan) | ?Initialise@...@?A0x13af75c9@@UAEXXZ | FableWin 023dcd90 (one PDB); slot 12 |
| 0062eb00 S | ?CCreatureAction_HeroRangedWeaponUseDummy_scalar_deleting_destructor@@YIPAX... (free stand-in) | ??_G...@?A0x13af75c9@@UAEPAXI@Z | FableWin 023dced0 (one PDB); slot 0 |

- **Form:** no engine header models the class; the owner row declares it in an anonymous namespace over the shared engine/CCombatActionBase.h (the
  CCombatActionBase / CCreatureActionBase opt-in prelude of landed 0x0096DB60 ?A0x6cb5dcbb::CCreatureAction_ScreamerIntoAggressive, whose 81-slot vftable
  0x01296F14 differs from this one's 0x01259BD4 only in slots 0, 11, 12, 73, 74) plus FABLE_RETAIL_CCOMBATACTIONBASE_SOUNDCTOR / _MELEE_COPYCTOR.
  Members from FableWin (ctor, Clone UBE, Initialise UAE; copy ctor and dtor implicit). No header change, so no hdrcheck2. The three thin rows are
  `// Leaf:` + `#include "../src/compiled/<owner Source>"` (NF422 ctor-owned units; precedent 0x00456948).
- **Grading note:** the thin rows include the owner by its repo path, so the grade placed the new owner at `$A/src/compiled/...` (reached through
  FABLE_HDR_OVERLAY=$A/HEADERS as `../src/compiled/...`); at landing land_scripted copies the owner first, so the include resolves in the tree.
- **Grades (evidence/):** HEAD strict: SHARED_HEADER_AVAILABLE x4 rows / LEAF_MISMATCH (0x0062EAE0); new: e9b0 / f380 / eb00 RELOCATION_MATCH PASS,
  eae0 MATCH PASS, non-strict and strict. WARN STANDIN_LEAF on 0x0062EB00 (non-blocking: the catalog says `scalar_deleting_destructor'; relabel.tsv fixes it).
- **Checks:** pk_all 0 NEQ on all four, HEAD and new (gained NOADDR pick-any copies ??0CSoundPair@@QAE@XZ and the implicit copy ctor ...@QAE@ABV01@@Z: notes);
  relsym 0 problems (with ?A0x normalised, ruling 1); vtgate: 1 vftable x 81 slots, 0 unbound (?A0x normalised) in every row object; vtcheck 81 slots,
  0 mismatch, 3 unnamed = this unit's rows. HEAD's four tests are kept unchanged (standalone; two of them emit test-local `v00` vftables, not row code).
- **TABLE_CHANGES.tsv:** `replace` the global ??_7CCreatureAction_HeroRangedWeaponUseDummy@@6B@ (0x01259BD4, witness 0x0062E9B0) with the exe-hash spelling
  ??_7CCreatureAction_HeroRangedWeaponUseDummy@?A0x13af75c9@@6B@ (precedent: the Screamer ??_7 line, witness 0x0096DB60). No other table line has a row of this
  unit as witness. RESULTS.tsv `new` = the Leaf prefix (land_scripted's anonymous-namespace comparison, line 141).
- **Identity of 0x0062EAE0:** the exe holds exactly one dword equal to 0x0062EAE0 (this vftable's slot 12); not in fold_list.tsv.
- **For 0x0062D190 (next):** the class is modelled only in this owner row; the CWorld row that constructs it needs the same declaration (copy it, or the
  coordinator may prefer a shared header as for ScreamerIntoAggressive).
- **Catalog:** relabel.tsv (module ?A0x13af75c9::CCreatureAction_HeroRangedWeaponUseDummy for all four; vfunc_12 -> Initialise; `scalar deleting destructor').
  File names unchanged (0x0062EAE0 stays gapscan_sub0062eae0_0062eae0.cpp; a rename is the coordinator's call).
- **DESCRIPTIVE_NAMES.tsv (coordinator's choice):** these names are PDB-proven (two of them one PDB, which by rule takes no descriptive line); the lines exist only
  because naming_status cannot see an anonymous-namespace self as a PDB name otherwise. Without them the moves are the ones in EXPECTED_MOVES.tsv's comment.
  Original note: the four PDB-hash spellings (two-source:pdb / one-source:pdb; precedent 0x008E2A90): naming_status resolves an anonymous-namespace
  self only through such a line; the 0x0062E9B0 line replaces the existing one-source:caller-binding line for the old pointer form.
- **Tracker (measured, EXPECTED_MOVES.tsv):** eae0 standin -> agree_descriptive; eb00 / f380 agree_unverified -> agree_descriptive; e9b0 stays agree_descriptive.

- **R522-7 (rename or port, per row):** see $A/R522_7.tsv; every row here: 0062e9b0 PORT; 0062f380 PORT; 0062eae0 PORT; 0062eb00 PORT;  ports use existing opt-ins only, no header edited. Stale check re-run against repo HEAD 000d368a5e: orig/ unchanged.
