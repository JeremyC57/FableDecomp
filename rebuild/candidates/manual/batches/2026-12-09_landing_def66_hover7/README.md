# Landing def66_hover7 (2026-12-09): two hover helpers take their real names (beh71 rest)

Agent DEF66 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF66.md`, queue `PRIORITY beh71`), coordinator account A. Agent README: AGENT_README.md.

- Self respells (bytes unchanged, strict LEAF_MISMATCH -> PASS):
  - 0x008EBAE0 -> the STLport `__uninitialized_fill_n` spelling over `NCreatureMode::CModeHoverBase::CHoverState` (was over a struct CHoverState
    placed directly in NCreatureMode; the new spelling is the one caller 0x008EC070 already binds).
  - 0x008EBDD0 -> `?DeleteData@?$CCountedPointer@VCHoverAnim@CModeHoverBase@NCreatureMode@@@@SIXPAX@Z` (was the made-up
    DeleteObject@SCountedNamedRecord_008ebdd0; Ego_r + FableWin; caller 0x008EBE90 already binds it).
- Header `engine/NCreatureMode_CModeHoverBase.h`: add-only opt-in `FABLE_RETAIL_CMODEHOVERBASE_HOVERANIM` (the nested CHoverAnim: Ego_r record +
  FableWin constructor; its ctor parameter names and the const on AnimToUse are style guesses). Coordinator ppid over 25 includers: differ_raw=0.
- No table, T3 or catalog change.
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; tracker exactly the expected moves (008ebae0: split_unknown -> agree_std;
  008ebdd0: split_fixable -> agree_pdb); pk --leaf OK (0 NEQ); re-witness 2 of 2; post PASS.
