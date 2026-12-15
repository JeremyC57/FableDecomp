# Plan 3 kit S2_K002: the six CTCInventoryItem::Is<X> statics move their def side onto the shared headers

Staged and gated; nothing landed. Work item 3 of the N2 round 7 brief, family (c), the stand-in def-side swaps, starting with the K002 family
(approved by the coordinator, with IsTrophy included). S2_SUBDEF's method: each row keeps its body, and only the def side moves onto the headers
and device of the landed witness 0x005D9B90 (CTCInventoryItem::GetContextSensitiveType).
- 6 landed rows change: 0x005D9830 IsExpression, 0x005D9870 IsAugmentation, 0x005D98B0 IsStockItem, 0x005D98F0 IsHeroTitle,
  0x005D9930 IsTrophy and 0x005D9970 IsBook.
  - All six are below 0x00840000. The kit touches only their GetSubDef copies and the cache they read, under the GetSubDef / GetDef
    family exception agreed with N1. None is in `excl9.txt`.
- 3 shared headers change, add-only `#ifdef` blocks (step 4b checks their includers):
  - engine/CCarriedReadableDef.h gains `FABLE_RETAIL_CCARRIEDREADABLEDEF_TYPENAME`, the inline StatGetTypeName.
    The block moves the polymorphic model's four line-numbered asserts, so they are pinned to their HEAD lines 30..33 with
    `FABLE_STATIC_ASSERT_AT` (rebuild_abi.h). Every includer's preprocessed text, including the `fable_static_assert_<n>` typedef names, is then
    unchanged. Step 4b first stopped on 0x004D5EE4 and 0x007E1E30 for exactly this. Evidence: FableWin.pdb emits
    its 47-byte body in tc_inventory_item.obj; no Ego_r or Fable.exe copy exists; the home 0x005DA3C0 builds the literal in place.
  - engine/CTCInventoryItem.h gains `FABLE_RETAIL_CTCINVENTORYITEM_ISSTOCKITEM`, which declares IsStockItem. Ego_r.pdb 0x0055A840 and
    FableWin.pdb 0x01E02E80 both place it in tc_inventory_item.obj.
  - engine/CDefClassBase_GetSubDef.h gains two NF357-pattern size bodies:
    - the CAugmentationDef twin of S2_SIZE2's CDefinitionManager.h block, under the same macro;
    - a new `..._CHEROTITLEDEF_SIZE_BODY`. Its home 0x005B1E5A sets only optimize("s", on); the "y" off pair gives the same 162 B COMDAT,
      measured.
- 1 reloc_bindings delete, and 20 T3 lines (below).

## The change (FINDINGS -1, -2)
Each row drops these row-local pieces:
- the CDefPointer / CDefPointeeBase / CDefClassBase / CThingDef models;
- the same-TU stand-in `GetSubDef` body (it fills the out slot from a made-up `FindDef_<addr>` callee; 11 B, or 27 B for IsTrophy);
- the `CThingDefPointer<const CThingDef> s_CachedThingDef` stand-in of the cache.

In their place, the row takes the shared headers, with the opt-ins of 0x005D9B90 plus its def class's opt-in:
- engine/CTCInventoryItem.h (CacheDef, MostRecentThingDef);
- the def header;
- engine/CDefClassBase_GetSubDef.h (no-inline body).

The bodies are those of 0x005D9B90 with a bool result.

**Leaf:** bytes are identical. The one relocation that changes is the datum 0x013B8C14, now under its Ego_r / FableWin name
`?MostRecentThingDef@CTCInventoryItem@@0V?$CDefPointer@$$CBVCThingBaseDef@@@@A` (private static), as 0x005D9B90 binds it. It was the
row-local stand-in `?s_CachedThingDef@CTCInventoryItem@@2U?$CThingDefPointer@$$CBVCThingDef@@@@A`. That spelling's six census binders are
these six rows, so its table line is deleted (TABLE_CHANGES.tsv). RENAME.tsv and the LEAFEQ maps carry the pair.

## comdat_cmp before -> after (`logs/COPIES_BEFORE_AFTER.tsv`)
| row | home | before | after |
|---|---|---|---|
| 0x005D9830 IsExpression | 0x005DA240 GetSubDef<CExpressionSubDef> (held, NODUPLICATES) | DIFFERENT (stand-in) | IDENTICAL |
| 0x005D9970 IsBook | 0x005DA3C0 GetSubDef<CCarriedReadableDef> (held) | DIFFERENT (stand-in) | IDENTICAL |
| 0x005D98B0 IsStockItem | 0x0059350C GetSubDef<CStockItemDef> (held) | DIFFERENT (stand-in) | IDENTICAL |
| 0x005D9870 IsAugmentation | 0x0042B248 GetSubDef<CAugmentationDef> (held) | DIFFERENT (stand-in) | IDENTICAL |
| 0x005D98F0 IsHeroTitle | 0x005B1E5A GetSubDef<CHeroTitleDef> (held) | DIFFERENT (stand-in) | IDENTICAL |
| 0x005D9930 IsTrophy | 0x005DA300 GetSubDef<CTrophyDef> (already pick-any) | DIFFERENT (stand-in, a silent pick) | IDENTICAL |

- **Held homes (first five):** the comparison object is the home compiled in scratch with the S2_SELFIX selection fix. Against the landed
  home, only the selection differs.
- **IsTrophy:** the comparison is against the landed home itself. Its home was pick-any already, so the stand-in copy was a silent link-order
  pick, now fixed.

**Effect on the held homes.** After this kit, three held homes have no pick-any DIFFERENT copy left in the census: 0x005DA3C0
(CCarriedReadableDef, none strong) and 0x005DA240 (CExpressionSubDef) and 0x005B1E5A (CHeroTitleDef), the last two with 2 and 4 strong copies,
which tools02g holds until those callers are ported. 0x0042B248 (CAugmentationDef) has 1 strong copy left, and 0x0059350C (CStockItemDef) still
has the pick-any stand-in 0x007F4F80 and 8 strong copies.

## The census of homes that were already pick-any (FINDINGS -4, -5; `logs/PICKANY_HOME_COPIES.tsv`, T3_ADD.tsv)
- **Scope:** 56 GetDef / GetSubDef homes that were pick-any before S2_SELFIX; round 6's census covered only the NODUPLICATES ones.
- **Method:** 465 census binders compiled at 3be049dc49 and compared with comdat_cmp.
- **Result:** 288 IDENTICAL, 36 with no copy, 61 strong DIFFERENT, and 76 referenced pick-any DIFFERENT over 21 homes.
- **Link order:** 75 home-first and 1 caller-first (0x00430096 v 0x0042E204). All 37 copies on GetDef<CThingBaseDef> 0x0042AF3C are home-first.
- **Ruling** (EXTRA_RULES, 90d349365d): open copy defects, fixed in the cause families.
- **T3 lines:** one per home, 20 lines. 0x005DA300's only pair is fixed in this kit, so it gets none; each line is struck when its last pair
  goes IDENTICAL.
- **The 4 "different callees" pick-any pairs** (0x006B0780, 0x007CBDC0, 0x005B413D, 0x0079DCC0) are stand-in bodies whose relocations name
  made-up FindDef_s7r_<n> / ReleaseDef_s7 callees. They are family (c), not another overload.

## Other kit files
- `RESIDUAL_OK.tsv`: step 3b's text scan hit 0x01229030 (StaticDestruction::Destroy_s_CachedThingDef). That row names
  `CTCInventoryItem::s_CachedThingDef` with another type, so its object binds a different spelling (`..@@2V?$CDefPointer@$$CBVCThingBaseDef@@@@A`),
  which keeps its own table line.
- HDR_AS_HEAD is empty, because the six rows pass strict headers with no local model left.
- EXPECTED_MOVES is empty: the tracker shows 0 moves, since 0x013B8C14 keeps two other stand-in spellings (FINDINGS -2).

## Gates (`logs/land_check.log`)
- regrade 6 / 6 RELOCATION_MATCH with test PASS (strict headers + strict leaf);
- 3b residual census 0 (RESIDUAL_OK above);
- 4b: 444 includers, only kit rows differ;
- pk_all 0 NEQ gained; LEAFEQ 6 / 6 (map 2 lines each: the datum respell plus the `$L` map);
- 6b 0 clashes;
- owner link 7b (6 rows + 6 homes): 12 -> 12 LNK2005 lines, 0 gained;
- tracker 0 moves; T3 +20 lines.
- Gated on origin/FullDecomp e69ec8da94 (tools02h applied; `logs/GATED_AT.txt`). The run ends with `KIT_S2_K002_GATES_PASS`.

## Landing
Independent of the other pending kits (lands after S2_SIZE2, landed).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_K002 \
      "fix: the six CTCInventoryItem::Is<X> statics take GetSubDef and the cached thing def from the shared headers, so their copies equal the homes and the cache binds its PDB name (PLAN3 kit S2_K002)" \
      "PLAN3 N2 S2_K002: 6 copies DIFFERENT -> IDENTICAL (one a silent pick on 0x005DA300), datum 0x013B8C14 respelt to MostRecentThingDef (1 table delete), 3 add-only header opt-ins, 20 T3 open-copy lines, 0 moves."
