# Plan 3 kit S2_SIZE2: 34 GetSubDef caller copies equal their homes (the rest of family (a), and family (b))

Staged and gated; nothing landed. Work items 1 and 2 of the N2 round 7 brief, in one kit because the CTCShop rows carry both a CShopDef and a
CStockItemDef copy (agreed with the coordinator). The pairs come from S2_SELFIX2's `logs/DIFF_CAUSES.tsv`: size-mode v /O2 bodies, and
StatGetTypeName called out of line.
- 29 landed rows change. 34 caller copies go from DIFFERENT to IDENTICAL over 10 def classes.
- 6 shared headers change, add-only: new `#ifdef` blocks and no edited line. Step 4b checked 1,815 includers; only kit rows differ.
- Selves, graded bytes and relocations are unchanged (LEAFEQ 29 / 29). No table, catalog or tracker change (0 moves).
- 21 of the rows are below 0x00840000. They fall under the GetSubDef family exception agreed with N1, and none is in `excl9.txt`.
- Gated on origin/FullDecomp 923a4bc697 (`logs/GATED_AT.txt`). The run ends with `KIT_S2_SIZE2_GATES_PASS`. S2_SIZE1 landed after that base;
  it touches none of this kit's files.

## The change (FINDINGS -1 .. -4)
| def class | home | callers | cause | fix |
|---|---|---:|---|---|
| CShopDef | 0x005130A0 | 13 | StatGetTypeName out of line | existing `FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE` |
| CInventoryItemDef | 0x005BADE1 | 4 | the same; the home is also size-mode | new `FABLE_RETAIL_CINVENTORYITEMDEF_TYPENAME_INLINE`; the 2 /O2 TUs also take the new `..._CINVENTORYITEMDEF_SIZE_BODY` |
| CGoldDef | 0x006AE320 | 2 | StatGetTypeName out of line | new `FABLE_RETAIL_CGOLDDEF_TYPENAME_INLINE` |
| CEnemyDef | 0x006C7720 | 2 | the same | new `FABLE_RETAIL_CENEMYDEF_TYPENAME_INLINE` |
| CLookDef | 0x007550F0 | 1 | the same | new `FABLE_RETAIL_CLOOKDEF_TYPENAME_INLINE` |
| CStockItemDef | 0x0059350C | 4 | size-mode v /O2 | new `..._CSTOCKITEMDEF_SIZE_BODY` (CDefinitionManager.h + CDefClassBase_GetSubDef.h twins) |
| CAugmentationDef | 0x0042B248 | 4 | the same | new `..._CAUGMENTATIONDEF_SIZE_BODY` (CDefinitionManager.h) |
| CAppearanceModifierDef | 0x0057FF92 | 1 | the same | new `..._CAPPEARANCEMODIFIERDEF_SIZE_BODY` (CDefinitionManager.h) |
| CTattooDef | 0x005B1EFC | 2 | the same | existing `..._CTATTOODEF_SIZE_BODY` |
| CThingMultiArrowShotDef | 0x007BE7EA | 1 | the same | existing `FABLE_RETAIL_SHOT_ONHIT_PASS29` |

- **Size bodies** follow NF357's pattern in the header the TU already takes its body from:
  - CDefinitionManager.h for `FABLE_RETAIL_CDEFCLASSBASE_GETSUBDEF_BODY` TUs;
  - CDefClassBase_GetSubDef.h for the no-inline TUs;
  - one macro selects either twin.
  - Each block is the template body with T substituted, token for token, between `optimize("y", off)` / `optimize("s", on)` and `optimize("", on)`.
  - None of the rows has an optimize pragma above the block.
  - Every copy here is called by its graded function, so these are referenced copies, not the unreferenced optimisation-mode debt of the 2026-12-15 ruling.
- **Inline StatGetTypeName** uses S2_SILENT7's form: an out-of-class `inline` definition before the include guard's `#endif`.
  - Evidence: FableWin.pdb emits each 47 B body in a user object (thing_player_creature.obj, tc_hero_opinion_deed_log.obj, tc_look.obj), as it does for inline members.
  - No Ego_r.pdb or Fable.exe copy exists, and each home builds the literal in place.
- Each object also gains the inline StatGetTypeName and its string literal as pick-any COMDATs. No landed row owns either (`logs/OBJ_DIFF.txt`).
- `// Flags: none` is dropped from 4 rows (FINDINGS -7).

## comdat_cmp before -> after (`logs/COPIES_BEFORE_AFTER.tsv`)
- **Comparison object:** each home compiled in scratch with the S2_SELFIX selection fix (`template <> inline` plus r16's helper), the form the home takes when released. Against the landed HEAD home, every new copy differs only in `selection` (last column).
- **Result:** 34 / 34 DIFFERENT -> IDENTICAL.
- **Other COMDATs:** in every object the only other COMDATs that change are the inline StatGetTypeName copies and their literals (`logs/OBJ_DIFF.txt`).

## Left for later (FINDINGS -5, -6)
- **Family (c):**
  - CContainerRewardHeroDef in 0x0074E860 uses a row-local class (the header variant is quarantined).
  - CTrapDef 0x0094D780 and CEntitySoundDef 0x0077A180 carry row-local def classes and template bodies.
- **Next kit (work item 4):** after this kit, the held homes 0x005B1EFC (CTattooDef), 0x006C7720 (CEnemyDef), 0x007550F0 (CLookDef) and 0x007BE7EA (CThingMultiArrowShotDef) have no pick-any DIFFERENT copy left. Their selection fix is the next kit, gated after this one lands. The strong copies of CTattooDef (7) and the Shot def (1) stay loud LNK2005.

## Gates (`logs/land_check.log`)
- regrade 29 / 29 RELOCATION_MATCH with test PASS (strict headers + strict leaf);
- 4b: 1,815 includers, only the kit rows differ;
- LEAFEQ 29 / 29; pk_all 0 NEQ gained; vtgate2 5 / 5 OK;
- 6b 0 clashes, 0 selection changes;
- owner link 7b (29 rows + 10 homes): 42 -> 42 LNK2005 lines, 0 symbols gained;
- tracker 0 moves.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_SIZE2 \
      "fix: thirty-four GetSubDef caller copies over ten def classes equal their homes through size-body and inline StatGetTypeName header opt-ins (PLAN3 kit S2_SIZE2)" \
      "PLAN3 N2 S2_SIZE2: 34 caller copies DIFFERENT -> IDENTICAL, 6 add-only header opt-in sets (4b 1815 includers), LEAFEQ 29 / 29, 0 moves."
