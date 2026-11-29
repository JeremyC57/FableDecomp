# HP17 landing (2026-11-29): CDrawStatUpdates on its new header, 0x00437930, 0x0043A080, 0x0064E0A1

The checks are in `2026-11-29_landing_hp17_getsubdef/README.md`.

- **Header:** `engine/NPlayerGui_CDrawStatUpdates.h`, a new file under opt-in `FABLE_RETAIL_NPLAYERGUI_CDRAWSTATUPDATES` (RHP16-2).
  - The Ego_r members sit on the retail-sized CDrawBase, sizeof 0x40.
  - Each offset is pinned to the ctor 0x0064E0A1 and the CPlayerGui setters 0x00437920 / 0x00437930.
  - No HEAD row, test or header defined the macro.
  - Its vftable 0x0125A5F4 has slot 0 0x00644393 and slot 1 0x00442760 (rtti-vtables-full.tsv), as the header says.
  - Every declared out-of-line member is in both PDB name sets, at the address reloc_bindings gives.
- **Rows:** all three leaves are raw-equal, and nothing grades worse. 0x0043A080's object is byte- and symbol-identical to HEAD's.
- **0x0064E0A1's `??_7`** (llvm-readobj -r, section 50):
  - slot 0 `?ClearPrimitivesIfNecessary@CDrawStatUpdates@NPlayerGui@@UAEXXZ`;
  - slot 1 `?ClearPrimitives@CDrawBase@NPlayerGui@@UAEXXZ`, which was the made-up `EmptyVirtual_00442760`.
  - That made-up name is still used by the sibling drawer row 0x0064DD4D (HP18 item 3, RHP16-1).
- **Tracker:** no move.
- **DEBT:** HP16's `local_model_no_header` line for 0x00437930 closes. The 11 CDrawStatUpdates rows still on local models are booked
  by sub-shape (HP18 item 3).
- **RHP17-3:** r449d does not map `NPlayerGui_<Class>.h`, so the header flips no strict row. Whether to teach it is decided after a
  count of what it would newly flag (HP18).
