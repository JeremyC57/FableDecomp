# wfr3 landing (2026-12-02): closure pool C14, 4 binder rows, 8 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C14/` (30 units: 3 ported, 10 header_lane, 17 held; VERDICTS one reason each).

## Rows

- 0x004B0310: the nested CQuestManager::CActiveQuest ctor (Ego_r + FableWin). It calls the CCountedPointer DeleteData spellings. The CScriptBase one is FableWin-only, i.e. one PDB set; its basis text was corrected by the coordinator.
- 0x008546A0 `?Initialise@CCreatureAction_SpiritReturnToHero@@UAEXXZ`, the virtual override: a partial of u28 under ruling C14-R1 (yes).
  - 0x00694D10 narrows from 3 to 2 spellings; u28 waits for C14-F1.
  - This also carries out NAME_FIXES_QUEUE nf323 (line 13475).
- 0x008ED4D0 / 0x008ED510: std::for_each selves (STLport spelling; the PDB _For_each twin is accepted by the 0x00754D80 / 0x0085B840 precedent).

## Moves

- split_fixable -> agree_pdb: 0x004B0310, 0x004B6AD0, 0x008ED440, 0x008ED3B0.
- agree_unverified -> agree_pdb: 0x004B6AE0.
- rtti_identified -> agree_pdb: 0x008546A0.
- split_unknown -> agree_std: 0x008ED510, 0x008ED4D0.
- agree_pdb is now 32,975.

## Debt and follow-ups

- C14-D4: row-local functors. Header follow-up C14-F12 was added on the verifier's fix item.
- C14-D1: mock tests.

## Gates

- land_all OK: lander 4/4; hand add 1; tracker exactly 8 moves; pk 0 NEQ; witness 5/5 (1 through a slot).
- purity genuine.
- T3: 4 lines closed.
- multi-target lines 21 -> 21.
