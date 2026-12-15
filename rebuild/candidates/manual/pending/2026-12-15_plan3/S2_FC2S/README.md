# Plan 3 kit S2_FC2S: StatGetTypeName<CCoopSpiritDef>'s home emits its COMDAT pick-any, as the callers' inline copies do

Staged and gated; nothing landed. N2 round 10, family (c). The coordinator assigned this to N2: the selection fix that frees 0x006700F0 (S2_FC1-3).
- 1 landed row changes (source only): 0x0066FA10 `?StatGetTypeName@CCoopSpiritDef@@SI?AVCCharString@@XZ`. Its catalog block is a one-line entry, so the kit carries CATALOG_REINDENT.txt.
- No header, table, catalog-field or tracker change (0 moves). Self unchanged.
- T3_ADD: 1 line, the CHeroMorphDef header port (0x0071F930; coordinator request; FINDINGS -2).
- No excl10 address (26 lines), no N1 / K02 / K02b / n13 row.
- Gated on origin/FullDecomp 2c23723ac2. The run ends with `KIT_S2_FC2S_GATES_PASS`.

## The fix
- Before: the home defined the member out of line, so its COMDAT was NODUPLICATES. Every TU that sees engine/CCoopSpiritDef.h's in-class inline body emits it pick-any:
  - the landed 0x00670B90 already does, which is an LNK2005 in HEAD;
  - 0x006700F0 will, once its def side moves.
- After: the definition is `inline` (out of class, under the header's FABLE_RETAIL_CCOOPSPIRITDEF_DEFINE_STAT_NAME declaration), with r16's address-taking scaffolding helper. The object emits the same 19 bytes and relocations pick-any.
- FableWin.pdb has the 47 B body in the user object debug\tc_coop_spirit.obj: it is inline.

## Copy census (`logs/COPIES_BEFORE_AFTER.tsv`)
Every landed TU that names CCoopSpiritDef (18) was compiled at the tip with the kit text. 2 define the symbol:
| definer | before | after |
|---|---|---|
| the home 0x0066FA10 | NODUPLICATES, 19 B d797b580dc4d | pick-any, 19 B d797b580dc4d |
| 0x00670B90 | pick-any, 19 B d797b580dc4d (LNK2005 v the home) | IDENTICAL, pick-any |

No strong definer and no DIFFERENT copy is left, so the selection change makes no silent pick (the S2_SELFIX-5 condition).

## Gates (`logs/land_check.log`)
regrade 1 / 1 RELOCATION_MATCH with test PASS (strict headers + strict leaf); header policy 0 gained; 3c 1,028 -> 1,028; residual census 0; pk_all 0 NEQ gained;
6b 0 clashes, the tools02g selection change read (1 symbol); LEAFEQ 1 / 1 (19 B, 2 relocations); owner link (7b, with 0x00670B90) HEAD 2 LNK2005 lines -> 0;
tracker 0 moves; T3_PORT_QUEUE 1 line added.

## Landing
Independent of S2_FC1 / S2_FC1S. S2_FC2 (0x006700F0's def side) follows it.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_FC2S \
      "land: CCoopSpiritDef::StatGetTypeName's home emits its COMDAT pick-any like its callers' inline copies, ending an LNK2005 (PLAN3 kit S2_FC2S)" \
      "PLAN3 N2 S2_FC2S: 1 selection fix (NODUPLICATES -> pick-any, bytes unchanged), copy census 2 / 2 identical, 7b 2 -> 0 LNK2005 lines, 1 T3 line (CHeroMorphDef port)."
