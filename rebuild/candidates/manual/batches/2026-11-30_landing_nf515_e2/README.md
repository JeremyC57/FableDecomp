# NF515 E2 (2026-11-30): the CCreatureActionBase rest. This dir: 0x00692870 and 0x00692960. `_e2b/`: 0x00692C80 and 0x00692DB0.

The checks are in `2026-11-30_landing_nf515_e1/README.md`.

- **0x00692870 GetAnimationIndex:** goes onto the retail branch as `PAnimEntry->BankIndex`. Its sizeof goes 120 -> 168, because the old
  truncated stand-in model was never retail's size (R515-2).
- **0x00692960 GetTotalTimeSeconds:** goes onto the retail branch, and its callee is respelled to the PDB
  `?GetAnimDuration@CThingCreatureBase@@QBEMJ@Z`.
  - The Convert table line is deleted, so 0x006627F0 reaches agree_pdb.
  - nf324 closes with this row, and nf303 is closed by hand (T3_CLOSED.tsv).
- **0x00692C80 (e2b):** `protected: virtual` on its local model, so the self becomes MAE. objgate ALL_EQ.
- **0x00692DB0 (e2b, R515-1):** the local inline QAE helper is dropped, which removes an unreferenced pick-any copy. DEBT line 421
  closes.
