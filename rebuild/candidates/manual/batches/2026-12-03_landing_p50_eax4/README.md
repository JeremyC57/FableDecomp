# park50 continuation landing (2026-12-03): new row 0x00C51F50 CCodaEAX::SetEAX4Buffer with its three EAX co-rows

Hand-back: `pending/2026-12-03_park50_continuation/EAX/` (porter P50EAX; account B had the row LOCAL_VERIFIED in park50). Coordinator
rulings R-P50EAX-1 / R-P50EAX-2 in `EAX/COORDINATOR_RULING.md`.

## Rows

- Unit (land_all, run EAX4): 0x00C51F00 respelled `CCodaEAX::SetEAX4Source` and emitting the header inline through the EXTRA_RULES
  anonymous-namespace scaffolding (LOCAL_OK line in the hand-back); 0x00C68510 respelled `CEAXBuffer::EAX4Source`; 0x00C597E0 ported onto
  the engine headers and respelled `CSalBaseVoice::EAXSet`. Names: GameCODA SDK 2.10 spellings (CODAApi.lib / CODAApiDbg.lib, llvm-nm),
  registered descriptive one-source:gamecoda-sdk (no PDB set names any CODA symbol). Leaves equal HEAD's.
- NEW 0x00C51F50 `CCodaEAX::SetEAX4Buffer` (2,288 bytes incl. its 28-entry jump table): RELOCATION_MATCH, test PASS. Without the unit it
  would open two splits (0x00C51F00, 0x00C68510).

## Gates

Unit: lander 3 landed; HAND line (QueueCommit rewitness by landed 0x00C52980, moved out of TABLE_CHANGES because its witness is outside
the run) applied; tracker exactly 00c51f00 agree_unverified -> agree_descriptive, 00c68510 standin -> agree_descriptive; pk 0
leaf-referenced NEQ (two NOADDR n/n); witness 19 of 19. NEW row: non-strict RELOCATION_MATCH PASS; tracker exactly 00c51f50 None ->
agree_descriptive; 0x00C51A20 stays split_unknown with 3 spellings. Purity genuine.

## Debt

- R-P50EAX-1 DEBT branch: the strict grade of 0x00C51F00 and 0x00C51F50 reads RELOC_IDENTITY on `?ProcessChanges@CCodaEAX` -> 0x00C51A20,
  whose catalog label is `CEAXManager::QueueCommit` (split_unknown, unchanged). EAX/DEBT.tsv, F-P50EAX-1.
- 0x00C68510's test keeps HEAD's row-local models (F-P50EAX-3); sibling 0x00C59820 keeps the CCodaVoice class (F-P50EAX-2).
