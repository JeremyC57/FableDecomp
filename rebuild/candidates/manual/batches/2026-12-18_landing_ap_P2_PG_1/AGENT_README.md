# Kit P2_PG_1: CPlayerGui's Draw2DText and DrawSaveScreen take their PDB spellings, with a PeekGuiDef caller, 3 rows, 3 tracker moves

Producer P2 (PLAN6, lane C units), queue unit class:CPlayerGui (symbol-map unit 007). Built at 7d1887ee88 with `respell_batch.py prep` /
`build --headers` (3 rows proven, 4 renames, 1 leafeq, 2 self respells, 2 table lines, 0 left).

- **0x00438000 Draw2DText.** Was the flat stand-in `?Run@T@@QAEXXZ` (catalog `_global::Forward_Draw_via0x238_00438000`) on a row-local
  `T` padded to +0x238. The 11 bytes are `mov ecx,[ecx+238h] ; jmp 0x006541D1`: the forward through PDraw2DText +0x238 to the landed
  NPlayerGui::CDraw2DText::Draw. Ego_r.pdb 0x0044AAC0 / FableWin.pdb 0x01A83DC0 name it
  `?Draw2DText@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z`, the overload right before the landed Draw2DText(const C2DVector&, ...)
  (Ego_r 0x0044AAD0 / FableWin 0x01A83DF0 = retail 0x00438010), and the landed caller 0x0069E980 binds that spelling. The row now models
  `this` with engine/CPlayerGui.h (the HP15 0x00437D00 DrawBettingHUD form) and calls Draw through engine/NPlayerGui_CDraw2DText.h. Leaf EQ.
  Its callee alias `?Run_006541d1@Sub@@QAEXXZ` goes (HAND line), so 0x006541D1 moves too. The behaviour test now checks the forward.
- **0x00438FF0 DrawSaveScreen.** Was `?DrawSaveScreen@CPlayerGui@@QAEXJ@Z` (the parameter typed long) on a row-local CPlayerGui. Ego_r.pdb
  0x0044C1D0 / FableWin.pdb 0x01A7D0E0 type it `const CEnginePrimitivePrepareInfo&`, and 0x0069E980 binds that spelling. The class now comes
  from engine/CPlayerGui.h (_CTOR World +0x04, _MEMBERS HeroCentreUID +0x2a8). The world / thing-manager / thing / component models stay
  row-local as before (unchanged debt; World is read through the local CWorld_Retail view). Object-equal under the rename map.
- **0x0048F230 CSubtitleRenderer::DrawTextEmbeddedGraphics** (binder of 0x00438570 PeekGuiDef): its bodiless free-function stand-in
  `?PeekGuiDef@@YIPBVCPlayerGuiDef@@XZ` becomes the PDB static member `?PeekGuiDef@CPlayerGui@@SIABVCPlayerGuiDef@@XZ` on its declaration-only
  local CPlayerGui (Ego_r.pdb / FableWin.pdb). Object-equal. The other PeekGuiDef binders (0x00643D8C, 0x0082BA00, 0x0082BE60, ...) hit the
  header policy and stay for a later kit, so 0x00438570 does not move.
- **Header `engine/CPlayerGui.h`.** New add-only, declaration-only opt-in FABLE_RETAIL_CPLAYERGUI_SELFROWS_P2_PG_1 (the two members and a
  forward declaration of CEnginePrimitivePrepareInfo). No layout change; no other opt-in declares them; no in-class inline copy exists.
- **Catalog.** ORACLE_EDITS gives 0x00438000 its catalog name (was `_global::Forward_Draw_via0x238_00438000`); without it the tracker would
  read catalog_standin (FINDINGS.tsv, measured before the line was added).

**Addresses taken.** 00438000, 00438ff0, 00438570 (binder 0048f230 only) (lane C / P2).

**Moves (3).** 00438000, 00438ff0, 006541d1 split_fixable -> agree_pdb.

## Landing
- Queue subject: `land: P2_PG_1, CPlayerGui's Draw2DText and DrawSaveScreen forwards take their PDB spellings, with a PeekGuiDef caller, 3 rows, 3 tracker moves (PLAN6 kit P2_PG_1)`
- Body: `0x00438000 is CPlayerGui::Draw2DText(const CEnginePrimitivePrepareInfo&), the forward to the 2D text drawer, and 0x00438FF0 takes DrawSaveScreen's prepare-info parameter. Both now model this with engine/CPlayerGui.h through a new declaration-only opt-in, and 0x0048F230 calls the static member CPlayerGui::PeekGuiDef. Built at 7d1887ee88: 3 moves to agree_pdb.`
