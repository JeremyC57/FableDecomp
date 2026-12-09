# DEF77 hand-back (2026-12-09, account A)

Agent DEF77 (wt_T1B2 at 005cac7000, brief `pending/2026-12-06_alloc_factories/BRIEF_DEF77.md`) finished: three runs, 7 rows, all landed:
`batches/2026-12-09_landing_def77_{cbb,tm3,gsd}`. Files here: AGENT_NOTES.md, AGENT_HELD / DEBT / FLAGS / NAME_FIXES / RULINGS_NEEDED.tsv.
- cbb: 0x00B86A10 re-identified as `CEngineScreenEffectDisplacementRenderer::CaptureBackBuffer` (two PDBs); 0x01436E1C reached agree_pdb.
- tm3: the TransferMap trio (0x00463334, 0x00475026, 0x0047550F) with the T3 nf291 port; 0x004314C8 reached agree_pdb.
- gsd: `CCodeSectionManager::GetSectionDesc` 0x009F0240 and its two callers.

## Rulings (coordinator)
- RN77-1: (a). tm3 landed as one run: the nf291 line for 0x004314C8 pulled, the line for 0x0043151D rewritten as a self-port line (the
  address stays split until the self row is ported), both before the landing run so land_check saw the committed queue.
- RN77-2: applied at landing (desc_remove of the old 0x013CAA64 line, desc_add of both lines). Basis `best-evidence:pdb-static-name` is
  accepted: the static's name is PDB-proven, only its scope ordinal is not.
- RN77-3: leave as is (ctex precedent). The file name and the test's pass pattern text are not names the tracker reads.

## Open (for the next naming agent)
- The nf303 0x009E2560 pull and the 0x009E2560 self respell (to1..to4 and tm3 are all landed now); the 0x0043151D self port.
- 0x009F0E30; the second made-up spelling at 0x009F0D90 (row 0x009F03B0); row 0x009F1560's Erase stand-ins.
- F-DEF77-2: rows 0x0047CFEE, 0x006BF7B0, 0x007E5950, 0x007F2100 still carry the propagated `BoughtSomething` self (likely mis-identified
  like 0x00B86A10; F-DEF77-6: identify through the callee's caller order, tools in the agent's dir).
- qcand.py rerun; the 0x0070A570 re-port; CTCFineDialogue / 0x0093D580; carried 0x005D97F0, 0x005D98B0 (T3 nf303), B's 0x00B53F60.
- No successor started: owner's instruction (2026-12-09) is one agent at a time; the sound lane (NFB35) is the one running.
