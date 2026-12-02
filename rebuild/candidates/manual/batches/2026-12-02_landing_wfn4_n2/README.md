# wfn4 landing (2026-12-02): batch N2 (wfn4 pool 2), 14 rows, 8 naming moves

Pool items IDENT-BAKED, F-N2-3, F-N2-4, F-N2-10, C-DOSIZEOF, F-WN3A-5 (porter WN4B; hand-back `pending/2026-12-01_wfr3_handback/WFN4_N2/`).

- Rows: 0x00662160, 0x00666D10 + 0x007331A0 (GetPCombatTypeDef / GetSub respells), 0x0042DAB0 (Option S thin row), 0x0044C0C0 +
  0x0044F620, the GameCODA CCodaObject unit 0x00C4CF40 + 0x00C4CF80 (S) + 0x00C3C5C0 + 0x00C3F3D0, 0x00C3D9A0 (CCodaListener
  deleting destructor), and the libpk empty-CString unit 0x01224B60 + 0x0122AE00 + 0x00C1EC60.
- Moves: 0x0042DAB0 0x0044F620 rtti_identified -> agree_pdb, 0x00662160 agree_unverified -> agree_pdb, 0x007331A0 split_fixable ->
  agree_pdb, 0x00C3D9A0 standin -> agree_std (the tracker folds ??_E to ??_G), 0x00C3D7B0 split_unknown / 0x00C4CF80 / 0x0143BB3C standin
  -> agree_descriptive (GameCODA SDK one-source names and the style datum name, registered first). agree_pdb 32,911.
- Rulings (coordinator, 2026-12-02): RN-WN4B-2 yes (TU-level `#pragma auto_inline(off)` around the out-of-line ~CCodaObject reproduces
  the SDK object's build; no asm, no leaf byte changed); RN-WN4B-3 yes (?g_EmptyCString@@3VCString@@A, registered style best guess;
  replaces the address placeholder); RN-WN4B-5 keep the ??_E object spelling on the descriptive line; RN-WN4B-6 fallback: the two non-PDB
  slot adds (??_ECCodaObject -> 0x00C4CF80, ??_ECCodaListener -> 0x00C3D9A0) are dropped and booked as debt (untabled slot pairs); the
  tracker moves are unchanged. RN-WN4B-1 (0x00C16580) stays held.
- HOLDS line for 0x00C1EC60 (RN-B3-2) closed; T3 nf415 `data` line restored with 0x00C1EC60 answered (only 0x00CD3F40 left).
- Debt: unchanged HEAD tests of 0x007331A0 0x00666D10 0x00C3D9A0 0x0042DAB0 0x0044F620 0x00C4CF80 0x00C1EC60 do not link the row
  (R-WFB1-TEST); 0x00C3F3D0 keeps the row-local CVtable_012B5C10 (identity three-way, F-WN4B-8; the CSalVoice headers cannot serve as is).
- Gates: land_all pre / land / hand / tracker (exactly 8) / pk / witness OK (2 missing pairs = the dropped non-PDB adds); purity genuine.
