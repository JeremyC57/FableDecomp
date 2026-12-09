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

**Checks.**
- Strict vland at landing: all four RELOCATION_MATCH PASS, no WARN.
- Pick-any (pk_all on the lander's objects, catalog lengths):
  - 0x00875FB0: 1 EQ, 2 NEQ.
  - 0x00837220: 1 EQ.
  - 0x009C3FB0: 3 EQ.
  - 0x00C6DBA0: NOADDR only (no bound COMDAT; its Mix was compared by hand, 27 of 27 instructions).
- 0x00875FB0's two NEQ copies are `?Cross@C3DVector` 0x00C25860 and the CEnginePrimitiveLine constructor 0x004C3090. Neither is leaf-bound;
  both were bound at HEAD before this landing, and the baseline draft emitted differing copies too. They are debt (EXTRA_RULES pick-any
  section), booked in T3_PORT_QUEUE as `acctB_b13a2`.
- Includers, regraded from the catalog after landing: 72 rows, all pass (18 MATCH, 54 RELOCATION_MATCH).
  - Every landed includer of CFileInstaller.h and CSalRenderPan.h.
  - A seeded sample (seed 202612093) of 40 of the 14,953 rows that include C3DVector.h. The header has no `__LINE__` or assert text,
    and its new opt-in is nested with the default branch unchanged. Sample: 0053ce32 00835bd0 00aa9a70 0121e160 00837b30 0082d0c0 0096ddb0 00638ee0 00727d00 0074db50 009c1ac0 0090f320 00948d40 006c5800 00914d80 0052eec0 0062e0b0 004df1c9 007234c0 00629210 006f57b0 0051df20 007795a0 006d0830 009eab10 008d16d0 006b0170 005aebfe 00953000 008bdaa0 007e9020 00956460 00890b00 0095ee40 00556540 0040d2a0 006dfa50 00875e60 00a01650 0079a820
