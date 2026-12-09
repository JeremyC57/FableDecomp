# Landing nfb21_timer (2026-12-09): the CTimerHost destructors take their names (sndown unit, last sub-run)

Agent NFB21 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB21.md`), coordinator account A. Agent README: AGENT_README.md. Stacked on
`batches/2026-12-09_landing_nfb21_{ares,sndown}`.

- 0x00C25C20: `?Close@CTimerHost_00c25c20` -> `??1CTimerHost@@QAE@XZ` (`style` descriptive line).
- 0x00C13590: the __fastcall stand-in -> `??_GCTimerHost@@QAEPAXI@Z` (`style` line; symeq EQ).
- 0x00C13470 now deletes a CTimerHost (it was CPartA_00c13470 plus a cast). Three funclets are regraded.
- Strict: 0x00C13590 and 0x00C13470 go from HEADER_POLICY to PASS; 0x00C25C20 goes from LEAF_MISMATCH to PASS. No header change.
- Table: delete `??1CPartA_00c13470@@QAE@XZ 00c25c20 00c13470`, add `??1CTimerHost@@QAE@XZ 00c25c20 00c13470`.
- Gates: pre PASS; lander 6 landed, 0 held; multi-target 21 -> 21; tracker exactly the 2 expected moves (00c25c20 split_unknown ->
  agree_descriptive, 00c13590 standin -> agree_descriptive); pk --leaf OK, 0 NEQ; re-witness 6 of 6; post PASS.
