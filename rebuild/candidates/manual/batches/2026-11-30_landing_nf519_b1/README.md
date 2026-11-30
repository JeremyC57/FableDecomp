# NF519 landing, B1: 0x006541D1 CDraw2DText::Draw onto engine/NPlayerGui_CDraw2DText.h (F518-1)

The landing's common checks are in `../2026-11-30_landing_nf519_a1/README.md`.

- **The row:** 0x006541D1 drops its row-local list model and uses the shared header, in the K1 / 0x00646567 form, plus
  `FABLE_RETAIL_STLP_LIST` for the header's retail `size()`. Its self is unchanged.
- **The respell:** its `clear` call to 0x00440770 now binds the std `?clear@?$_List_base@VCEnginePrimitive2DText@@...` instead of
  `?clear@CRetailTextList@NPlayerGui@@QAEXXZ`. The table line for the old spelling is deleted; 0x00443140 / 0x00646567 already
  witness the std pair.
- **Pragma placement (F519-3, now in GOTCHAS):** the two `#pragma optimize` lines sit after the includes, as HEAD's did. Above them,
  three `_List_iterator_base` pick-any copies read NEQ at 0x0041C780 / 0x0041C7A0 / 0x0041C7C0.
- **Gates:**
  - vland RELOCATION_MATCH on both sides; leaf raw-equal; `.drectve` equal; layout unchanged (sizeof 0x2C).
  - Strict stays HEADER_POLICY, with warnings 5 -> 2. The two left are the row-local renderer / prepare-info models (F519-2, a DEBT
    line). name_gate failures go 11 -> 5.
  - Definer link 0 -> 0; the plant adds 1.
- **Tracker:** 0x00440770 goes 4 -> 3 spellings, still split_unknown. The rest are the held `list_T_` binders (R518-2).
