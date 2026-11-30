# HP18 renown (2026-11-30): 0x00437920 CPlayerGui::AddRenownChange

The shared checks are in `2026-11-30_landing_hp18_transferin/README.md`.

- **The change:** the `T::Set` stand-in becomes `?AddRenownChange@CPlayerGui@@QAEXJ@Z`, under the new opt-in
  `FABLE_RETAIL_CPLAYERGUI_HP18_DECLS`. Strict goes HEADER_POLICY -> MATCH.
- **Catalog relabel**, applied before the lander: `CPlayerGui::AddMoralityChange` -> `CPlayerGui::AddRenownChange`.
  `CPlayerGui::AddRenownChange` sits at no other address; `CTCOverheadDisplay::AddRenownChange` is another class.
- **Tracker:** split_unknown -> split_fixable, a narrowing (RHP18-4).
  - Its binder 0x0057D8BE still calls the stand-in. That row's object keeps a leaf-referenced NEQ LowerBound copy, which is
    HEAD-identical, so the binder unit stays held (HP19 item 2).
- **Table:** no change. This unit carries no line witnessed by 0x0057D8BE.
