# park50 continuation landing (2026-12-03): 0x0064FDB4 onto the shared GFToScreen opt-in (audit fix of account B's landed row)

Hand-back: `pending/2026-12-03_park50_continuation/QUESTBAR/` (porter P50AUDIT).

## Row

- 0x0064FDB4 `NPlayerGui::CDrawQuestInfo::CQuestInfoElementBar::DrawAt`: the row-local inline `NPlayerGui::GFToScreen(const C2DBoxF&)`
  gives way to engine/NPlayerGui_Graphics.h with `FABLE_RETAIL_NPLAYERGUI_GFTOSCREEN_BOX_PASS23` (the same body). The size pragma stays
  after every include. No header, name or test change; the new object is byte-identical to HEAD's.

Gates: lander 1 landed, 0 held; tracker 0 moves (expected 0); pk 0 leaf-referenced NEQ; witness control 1 of 1. Purity genuine.
name_gate reads the same as HEAD (the pre-existing 0x004365B0 LowerBound split, R-WFM4-4 debt).
