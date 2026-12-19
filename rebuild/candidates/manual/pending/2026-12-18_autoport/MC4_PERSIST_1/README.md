# MC4_PERSIST_1: persist-vector slots for vector<bool> and vector<CConversation> (missing-code kit)

Six slots of two CPersistContext persist-vector vtables had no manifest row. Each now has a row and a byte-matching source on the shared headers.

| Address | Row | Grade (local) |
|---|---|---|
| 0x00CDD040 / 0x00CDD070 | CPersistContext_TransferableVector<bool>::Size / TransferOut (vtable 0x012C2EDC) | MATCH / RELOCATION_MATCH |
| 0x00F33660 / 0x00F33680 / 0x00F336A0 / 0x00F336D0 | CPersistContext_TransferableVectorOfSubComponents<CConversation>::Size / AreDefaultValsApplied / SetDefaultValsApplied / Transfer (vtable 0x01301C2C) | MATCH |

## Notes
- Names: every leaf spelling is in Ego_r.pdb and FableWin.pdb.
- Headers: engine/CPersistContext_TransferableVector.h, engine/CPersistContext_TransferableVectorOfSubComponents.h (in-class members, one explicit
  instantiation per row) and engine/CConversation.h. No header changes.
- With engine/CConversation.h the TU needs FABLE_RETAIL_CDEFSTRINGTABLE: without it VC7.1 RTM does not finish compiling (it ran past 5 minutes; a GOTCHAS candidate).
- Held, not in this kit: 0x00CDD050 CPersistContext_TransferableVector<bool>::TransferIn (22 bytes). Retail tail-calls CPersistTraits<bool>::TransferIn
  0x00403FF0 with `this` in the reused index slot; every C++ shape tried calls it instead (see the hand-back).

## Landing
- Base commit: see logs/GATED_AT.txt.
- Queue subject: `land: MC4_PERSIST_1, six persist-vector slots of vector<bool> and vector<CConversation> get byte-matching rows (missing-code kit MC4_PERSIST_1)`
- Body: `Six vtable slots of CPersistContext_TransferableVector<bool> and CPersistContext_TransferableVectorOfSubComponents<CConversation> that no row reproduced now land as plain C++ explicit instantiations on the shared persist headers (MATCH / RELOCATION_MATCH, tests PASS). All six names are in Ego_r and FableWin. TransferIn 0x00CDD050 is held for the final run.`
