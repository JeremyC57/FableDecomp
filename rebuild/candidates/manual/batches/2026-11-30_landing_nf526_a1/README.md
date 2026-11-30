# NF526 landing (2026-11-30): five Def `??_G` selves on their engine headers (A1), and the three stat-bar binders left (A3)

The hand-back is in `pending/2026-11-30_nf526_handback/`, and rulings NF526-1..3 are in BRIEF_NF_BATCH.md.
- **Batches:** `_a1/` (this one: 0x00477943 and 0x00478512), `../2026-11-30_landing_nf526_a1b/` (A1's other three rows) and
  `../2026-11-30_landing_nf526_a3/`.
- **Result:** 8 rows. agree_pdb 32,054 -> 32,062.

## The units
- **A1** (PLAN2 P1, the HP30-screen "yes" pairs):
  - The rows:
    - 0x0046EF6B `??_GCQuickAccessItemButtonGuiDef@@UAEPAXI@Z`;
    - 0x0046F483 `??_GCAbilityButtonGuiDef@@UAEPAXI@Z`;
    - 0x0046F760 `??_GCLensFlareElementDef@@UAEPAXI@Z`;
    - 0x00477943 `??_GCEngineLocalDetailObjectDef@@UAEPAXI@Z`;
    - 0x00478512 `??_GCAppearanceModifierScalingDef@@UAEPAXI@Z`.
  - Each name is in one PDB set, used as proven.
  - The form is the engine header plus HP29's anonymous-namespace `delete new T` harness (0x004A9710). No header was edited.
  - TABLE_CHANGES adds 11 slot lines from each row's own `??_7`. Each target's self is already the slot symbol, so no spelling count
    moves.
  - HAND adds 5 `??_E` slot lines, witnessed by the emitters 0x0046EE2D, 0x0046F1B4, 0x0046F6DC, 0x00477CD2 and 0x004784B3.
- **A3:**
  - The rows:
    - 0x004431C0 `??1CCrimeStatBar@NPlayerGui@@QAE@XZ`;
    - 0x00443BD0 `??_GCStatBar@NPlayerGui@@QAEPAXI@Z`;
    - 0x00443C10 `??_GCCrimeStatBar@NPlayerGui@@QAEPAXI@Z`.
  - FableWin names (one PDB), in HP30's binder form.
  - TABLE_CHANGES deletes `?clear@?$_List_base@UCListEntry@@@std@@QAEXXZ 004407b0` (the line HP30 rewitnessed to 0x004431C0) and
    `?SortTreeRecursively@GuiTreeStorageOverlay@@QAEXXZ 004407b0`.
  - 0x00443C10 shares 0x00443BD0's unit. No new object references another row's new self, so the grouping is conservative.

## The coordinator's checks (`land_check.py`)
- **Census of the two A3 deletes:**
  - `GuiTreeStorageOverlay` appears only in the run's rows.
  - `CListEntry` appears in 0x00C34B80, 0x005559D0 and 0x004431C0. The slot reader on fresh 0x00C34B80 / 0x005559D0 binds no
    CListEntry symbol, so no landed object still binds `(clear<UCListEntry>, 0x004407B0)`.
- **Tests:**
  - NF526 replaced the HEAD tests of 0x0046EF6B / 0x0046F483 / 0x0046F760, which link the stand-in symbol (NF526-2).
  - The HEAD tests of 0x00477943 / 0x00478512 are self-contained copies of the old models, which no longer touch their row: DEBT.
  - The tests are not run on this lane.
- **The first A1 landing held three rows** (recheck LINK_FAIL). NF526 left the replaced tests in `rows/<addr>_test.cpp`, and the lander
  copies only `<run>/tests/<addr>_test.cpp`, so the recheck graded the HEAD tests.
  - The coordinator built `A1b` (the three rows, with their tests in `tests/`). pre and land: 3 landed, 0 held.
  - The rule is now in RULES_DIGEST and GOTCHAS.
- **The screen removed eight link-test DLLs** from the run dirs' `evidence/link/`. They stay in scratch (EXCLUDED.md).
- **land:** A1 2 + A1b 3, A3 3 landed, 0 held. Multi-target lines 21 -> 21.
- **HAND_TABLE_CHANGES:** 5 adds, `--dry` clean, multi-target 21.
- **Relabels** with `relabel_tab.py`, in the PDB's spelling:
  - the five A1 rows become `` `scalar deleting destructor' ``;
  - the A3 rows become `NPlayerGui::CCrimeStatBar::~CCrimeStatBar`, `NPlayerGui::CStatBar::`scalar deleting destructor'` and
    `NPlayerGui::CCrimeStatBar::`scalar deleting destructor'`.
- **Tracker:** against NF525's post rec dump, with the moves written first. Exactly 9 moves, giving agree_pdb 32,062:
  - the five A1 rows from rtti_identified;
  - the three A3 rows from agree_unverified;
  - 0x004407B0 split_unknown -> agree_std.
- **pk_all `--leaf`:** 0 NEQ in all 8 objects.
- **Re-witness (slot reader):** the outside emitters are passed as extras, so the HAND lines are reproduced.
  - A1: 4 rows, 0 missing, control 10 of 10 (7 through a slot).
  - A1b: 6 rows, 0 missing, control 15 of 15 (12 through a slot).
  - A3: 3 rows, 0 missing. All 11 pairs are already in the table under other witnesses.
    - A3's control is empty (0 lines): its rows witnessed only the two deleted lines. Expected, not a failure of the reader.
- **Not run:** clang layout (no layout change: the selves are on existing headers) and name_gate. The tracker's agree_pdb moves are the
  name check.

## Left
- HEADER_QUEUE: 0x00454F7C (CThingPhysicalSwitchDef.h, two declarations), 0x004E0D62 (CBossDef dtor), 0x0087FEA0 (CEventBase, 2 v 5
  slots).
- HOLDS: 0x009AC870 (leaf-referenced NEQ `??1CBankFileManager`), 0x00834CC0 (false pair). R523-1 closes.
- NF528: 0x004784E4 (`?Transfer@CAppearanceModifierScalingDef@@UAEXAAVCPersistContext@@@Z`, NF526-3), the NF526-1 probe, and the
  161 opt-in pairs.
