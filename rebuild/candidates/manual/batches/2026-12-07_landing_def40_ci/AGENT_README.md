# runs/ci (DEF40 scope 1): NInventory::CTCInventoryBase::ConfiscateAllItems 0x005BFA8E -- READY

| row | old self | new self | grade |
|---|---|---|---|
| 0x005BFA8E (56) | `?ConfiscateAllItems@CTCInventoryBase_Retail@@QAEXXZ` (stand-in) | `?ConfiscateAllItems@CTCInventoryBase@NInventory@@QAEXXZ` (Ego_r + FableWin) | strict headers + strict leaf RM PASS (HEAD strict LEAF_MISMATCH) |

- Port onto engine/NInventory_CTCInventoryBase.h's complete-method model (`_ORIGINAL_COMPLETE_METHODS_PASS22`, the landed 0x005BF91A /
  0x005BFD5E form): vector<NInventory::CItem> local, ~vector an explicit-specialization declaration (0x005C1E30; the pair is in the table,
  witness 0x005C2739), GetAllNonEmptyInventoryItems (0x005BFA44's PDB self, table witness 0x005BFD5E), ConfiscateItems slot 85 (+0x154, the
  retail call). No header change (the overlay's NInventory_CTCInventoryBase.h edit is runs/cp's, under a macro this row does not define).
- Test: unchanged standalone mirror.
- **TABLE_CHANGES.tsv:** 1 delete, `?GetAllNonEmptyInventoryItems@CTCInventoryBase_Retail@@QAEXAAUCItemVector@@_N@Z` (only this row emitted it).
- **HAND_TABLE_CHANGES.tsv:** 1 rewitness: `??1CItemVector@@QAE@XZ` -> 0x005C1E30 was witnessed by 0x005BFA8E, which no longer emits it; five
  landed rows outside the run still do (sources 0x005BFAC6 / 0x005BFC90 / 0x005BF77D / 0x005C99BE / 0x005C00A0), new witness 0x005BFAC6
  (evidence/REWITNESS.txt: its HEAD object references the symbol). Apply after land.
- **relabel.tsv** (headerless): class NInventory::CTCInventoryBase.
- Grade / gates ran with 0x005C1E30 before it moved to runs/vi (evidence/combined_ci_vi_*); ppcheck and land_check per run.
- Gates: relsym 0 problems; pk_all no NEQ (NOADDR STLport inline helpers); ppcheck same; land_check pre (evidence/).
- **EXPECTED_MOVES (trkrun):** 0x005BFA8E split_unknown -> split_fixable (its callers 0x008986D0 / 0x008987E0 bind made-up spellings,
  NAME_FIXES). With runs/cp also landed, 0x005BFA44 split_fixable -> agree_pdb (runs/EXPECTED_MOVES_ALL.tsv).
