# wfr3 landing (2026-12-02): closure pool C07, 3 binder rows, 3 naming moves

Hand-back: `pending/2026-12-01_wfr3_handback/C07/`. Pool C07 had 36 units; 33 are held or header_lane (VERDICTS in the hand-back).

- Rows 0x0056F597, 0x0056F4BA, 0x0051A900 respell their calls to the PDB / STLport selves (CLongList / CRetailVector / CRetailMap
  stand-ins replaced; 0x0051A900 now binds ??0?$vector@JV?$allocator@J@std@@@std@@QAE@ABV01@@Z).
- Moves: 0x0042B687 0x005791B5 0x00518E80 split_fixable -> agree_pdb; agree_pdb 32,914.
- T3: the verifier's two extra relocation-target lines (nf345 0x005D85DE, nf417 `_Methods`) pulled and restored.
- Debt: the HEAD tests of all three rows are self-contained mocks that do not link the row (R-WFB1-TEST).
- Gates: land_all OK; tracker exactly 3 moves; purity genuine; multi-target 21 -> 21.
