# B13A run 2 landing, 2026-12-09 (Account B): four rows

Agent B13A (brief `pending/2026-12-09_b_authoring/BRIEF.md`), pool A orders 7, 9, 10, 11.
- Not matched (owner stopped the agents after this run; state in UNMATCHED): 0x00837570 (order 8) and 0x00C461E0 (order 12).

| row | grade | grades | what made it match |
| --- | --- | --- | --- |
| 0x00875FB0 NCameraModes::DrawSquare | RELOCATION_MATCH PASS | 5 | the first scheduling-region cut was 5 tuples late; five bracket tuples fix it (below) |
| 0x00837220 CThingTrackNode::UpdateFacingDirection | RELOCATION_MATCH PASS | 3 | FableWin's `forward.CrossWithUp()` plus a new nested bracket opt-in |
| 0x009C3FB0 CFileInstaller::ProcessActiveFileForWrite | RELOCATION_MATCH PASS | 2 | the local-model draft ported onto the shared headers in FableWin's statement order |
| 0x00C6DBA0 CSalRenderPan::Process | RELOCATION_MATCH PASS | 1 | GameCODA SDK SalRenderPan.cpp text, the levers of the landed sibling 0x00C6E8F0 |

**Row notes.**
- **0x00875FB0:** the five bracket tuples are Cross through the grouped operator^ (3), `SCALE_X_PAREN` (2), and `C3DVector pt[4]`
  declared where FableWin constructs it. All four opt-ins already existed: FABLE_RETAIL_C3DVECTOR, _CROSS_OPERATOR_PASS29,
  _ORIGINAL_GROUPED_CROSS_PASS22 and _SCALE_X_PAREN. The same-TU siblings 0x00875690 / 0x00875B10 use other C3DVector spellings.
- **0x00837220:** new nested opt-in FABLE_RETAIL_C3DVECTOR_CROSSWITHUP_NEG_PAREN in engine/C3DVector.h. Its `(-X)` adds a no-code PAREN
  tuple that moves the cut one tuple earlier. Body only; default branch unchanged.
- **0x009C3FB0:** no fitted or inferred form.
  - The shared header's `volatile ExitThread` gives retail's dead `mov al,[eax+7Ah]` load.
  - GFAlign is a row-local `inline` with the FableWin 0x01CCA800 body (FableWin name, one PDB set).
  - New opt-in FABLE_RETAIL_CFILEINSTALLER_CACTIVEWRITE_CTOR in engine/CFileInstaller.h: the FableWin 0x030495B0 constructor body, inline.
  - Test: 11 hand cases plus 3000 random ones against the row object; three mutants FAIL.
- **0x00C6DBA0:** the pointer-walking intMix and `g_pSal->GetSWOutputChannels() >= 4` on the SDK text.
  - New opt-in FABLE_RETAIL_CSALRENDERPAN_MIX in engine/CSalRenderPan.h declares the SDK private static Mix.
  - The object defines Mix out of line and equals retail 0x00C6DB60 (27 of 27 instructions). Land 0x00C6DB60 as a thin row on this
    source, never from another TU, or the definition is duplicated.

**Names.** NAME_FIXES.tsv (queued `acctB_b13a2`): 0x00C6DBA0 Process and 0x00C6DB60 Mix, CSalRenderPan SDK names.
descriptive_names.tsv: 0x00C6DBA0, one-source:gamecoda-sdk.
