# wfr3 landing (2026-12-02): closure pool C15, 1 binder row, 1 naming move

Hand-back: `pending/2026-12-01_wfr3_handback/C15/` (29 units: 1 ported, 10 header_lane, 18 held; VERDICTS one reason each).

## Row

- 0x004A2D70 `CWorld::LoadHeroStateInternal`.
  - The row-local `class CDriveManager { long DeleteFile }` is replaced by engine/CDriveManager.h (FABLE_RETAIL_CDRIVEMANAGER).
  - The call is now the PDB `?DeleteFileW@CDriveManager@@QAE?AW4EDriveReturn@@ABVCWideString@@@Z`.
  - This closes HEADER_QUEUE F-WH2A-1.

## Move

- 0x009E4BC0: split_fixable -> agree_pdb. agree_pdb is now 32,969.

## Debt

- C15-D2: HEAD's row-local CWideString / CAFile / CUserProfileManager / CWorld donor views are kept, byte-unchanged. They are not the unit's callee (wfr3 C06 note criterion). CUserProfileManager.h lacks GetAutoSaveRegionLeavingPathName.
- C15-D1: the mock test (R-WFB1-TEST).

## Gates

- land_all OK: lander 1/1, tracker exactly 1 move, pk 0 NEQ, witness OK.
- purity genuine.
- T3: nf303 618 closed.
- multi-target lines 21 -> 21.
