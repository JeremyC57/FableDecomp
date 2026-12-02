# wfm4 landing (2026-12-02): unit EAX, new row 0x00C604E0 CEAXListener::CEAXListener(EAXVERSION) + 3 co-rows

Round brief: `pending/2026-12-01_wfm4_handback/BRIEF.md`; hand-back `pending/2026-12-01_wfm4_handback/EAX/`.

- Co-rows (land_all run `2026-12-02_landing_wfm4_eax_eax`): 0x00C4E2F0 `?CreateEAXListener@CCodaEAX@@AAEHXZ` and 0x00C52840
  `?Create@CCodaEAX@@QAEHXZ` ported off the stand-ins CBankFile_00c4e2f0 / CProgress_00c4e2f0 / N00c52840::AudioEnvironment onto
  engine/CCodaEAX.h and engine/CEAXListener.h; 0x012160C0 (the EH funclet of 0x00C4E2F0) follows its parent. Names are GameCODA SDK
  2.10 spellings re-read from CODAApi.lib / CODAApiDbg.lib (one source, registered descriptive). Leaves raw-equal to HEAD.
- New row 0x00C604E0 `??0CEAXListener@@QAE@W4EAXVERSION@@@Z` (SDK, descriptive), base flags, oracle length 1093: RELOCATION_MATCH strict
  on top of the co-rows, test PASS (links the row; throwing-ctor and normal paths).
- Moves: 0x00C4E2F0 split_unknown -> agree_descriptive, 0x012160C0 standin -> agree_std, 0x00C604E0 standin -> agree_descriptive.
- Ruling R-WM4EAX-1: 0x00C52840 lands as a strict improvement although it keeps the landed `?SetEffectProperty_00c68f90@CEAXListener@@...`
  callee spelling (queued SDK respell ?EAX4FXSlot@CEAXListener@@..., F-WM4EAX-1) and grades strict RELOC_IDENTITY from the stale
  0x00C51A20 catalog label (HEAD strict was LEAF_MISMATCH). Both are DEBT.
- land_all's pk stage stopped on four findings, judged tool artefacts by the coordinator (pk_findings_judged.txt): the
  `__ehhandler$` static is HEAD's handler under the parent's new name (HEAD: `__ehhandler$?CreateProgress@CBankFile_00c4e2f0@@QAEJXZ`,
  the same NOADDR reach-y static); the funclet row's `# leaf` check expects a non-funclet leaf; `??3CCodaObjectBase@@SAXPAX@Z` reads
  NOREAD at a mis-parsed address without `--addrs`, and EQ at 0x00C33100 with it (porter and two verifier rounds). The witness stage
  was then run by hand: PASS (0 of 3 rows missing a pair).
- Verifier (two rounds): landable, may_land 0x00C4E2F0 0x012160C0 0x00C52840 0x00C604E0.
