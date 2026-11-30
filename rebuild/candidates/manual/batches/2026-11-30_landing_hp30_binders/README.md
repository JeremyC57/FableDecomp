# HP30 landing (2026-11-30): the five stat-bar `??1` / `??_G` binders, and the four stat-bar copies in 0x0043B570 on their headers

The hand-back is in `pending/2026-11-30_hp30_handback/`, and rulings RHP30-1..3 are in BRIEF_NF_BATCH.md.
- 6 rows plus one header opt-in. agree_pdb 32,040 -> 32,045.
- `../2026-11-30_landing_hp30_playergui/` is the same landing.

## The units
- **binders:** the selves become the PDB names (Ego_r and / or FableWin):
  - 0x00443190 `??1CStatBar@NPlayerGui@@QAE@XZ`;
  - 0x004431F0 `??1CMultiStatBar@NPlayerGui@@QAE@XZ`;
  - 0x00443220 `??1CAutoPickupBar@NPlayerGui@@QAE@XZ`;
  - 0x00443C50 `??_GCMultiStatBar@NPlayerGui@@QAEPAXI@Z`;
  - 0x00443CA0 `??_GCAutoPickupBar@NPlayerGui@@QAEPAXI@Z`.

  All five are relabelled. The coordinator paired each `??_G` with its `??1` in UNITS.tsv.
- **playergui:** 0x0043B570 takes the four stat-bar drawers from their headers. Its self is unchanged. The four DeleteData copies go from
  NEQ (8 bytes) to EQ (52 / 52 / 60 / 60). DEBT line 460 and HOLDS RHP27-1 close.
- **Header:** `engine/NPlayerGui_CCrimeStatBar.h` gets `FABLE_RETAIL_NPLAYERGUI_CCRIMESTATBAR_IMPLICIT_DTOR` (RHP30-1, R523-2's shape;
  8 inserted lines). The size assert is pinned to `_AT(18)`, its HEAD line.

## HP30's gates
- RELOCATION_MATCH on both sides; the leaf is byte-identical for all six.
- pk: in 0x0043B570, 4 NEQ -> 0 NEQ. All 8 gained stat-bar `??1` / `??_G` copies are EQ, including 0x004431C0, 0x00443BD0 and
  0x00443C10.
- Strict not worse (17 -> 13 warnings on 0x0043B570).
- equiv 0 differ. Vftables identical. Definer link duplicates 2 -> 1, with the plant +1.

## The coordinator's checks (`land_check.py`)
- **Header:** both landed includers (0x0064619F, 0x00439070) compiled before and after, objeq SYMS_EQUAL / SECTIONS_EQUAL.
- **Census** of the three deleted spellings: they appear only in the run's own rows (0x00443220, 0x00443CA0) and their own tests.
  - The tests do not include their row sources, so they stay as debt (RHP30-2).
- **HAND rewitness:** `?clear@?$_List_base@UCListEntry@@@std@@QAEXXZ` -> 0x004407B0 moves to witness 0x004431C0.
  - HP30 inferred the target. The coordinator confirmed it with the slot reader: 0x004431C0's leaf pair resolves to 0x004407B0.
  - It is applied by hand, and reproduced in post with 0x004431C0 as an extra.
- **pre** on both units: all OK.
- **land:** 5 + 1 landed, 0 held. Multi-target lines 21 -> 21.
- **Relabels** with `relabel_tab.py`: the five binders.
- **Tracker:** against the post-NF524 rec dump, with the moves written first. Exactly 7 moves, giving agree_pdb 32,045:
  - the five binders to agree_pdb;
  - 0x0043FD80 split_unknown -> agree_std;
  - 0x004431C0 standin -> agree_unverified.
- **pk_all `--leaf`:** 0 NEQ in all six objects.
- **Re-witness:** 0 missing pairs. Controls: 1 of 1 (binders), and 82 of 82 for 0x0043B570 (2 through a slot).
- **Left:** 0x004431C0, 0x00443BD0 and 0x00443C10 stay on stand-in spellings, now proven EQ (NF526 item 3).
