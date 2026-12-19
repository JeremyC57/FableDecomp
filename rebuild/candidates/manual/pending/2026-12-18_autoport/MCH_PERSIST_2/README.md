# MCH_PERSIST_2: CPersistContext_TransferableVector<bool>::TransferIn 0x00CDD050 (missing-code hold, final run)

The last slot of the vector<bool> persist-vector vtable 0x012C2EDC that no row reproduced. MC4 held it after 7 attempts that all built a framed call
(30 to 39 bytes against 22).

| Address | Row | Grade (local) |
|---|---|---|
| 0x00CDD050 | CPersistContext_TransferableVector<bool>::TransferIn (vtable 0x012C2EDC slot 3) | RELOCATION_MATCH, 22 bytes, test PASS |

## Notes
- Name: the leaf spelling is in Ego_r.pdb and FableWin.pdb.
- What made it match: the inline body of CPersistTraits<bool>::TransferIn is visible in the TU (the member specialisation text of the landed home row
  0x00403FF0, with that row's define set). VC7.1 then drops the traits constructor's dead store, homes the traits object in the dead index argument slot
  and tail-calls the reader. With the reader declared only (same defines), the build is the 38-byte framed call (bisect: one change).
- Copies: the row object carries a pick-any copy of ?TransferIn@?$CPersistTraits@_N@@QAEXAAVCPersistContext@@AAVCStringParser@@AA_N@Z; pk grades it EQ
  against its home 0x00403FF0 (521 bytes), and CCharString::GetAsCharArray EQ against 0x00403A10.
- Headers: shared engine headers only, no header changes. No pragma, no lever beyond the visible inline body.
- No retail bug.

## Landing
- Base commit: see logs/GATED_AT.txt.
- Queue subject: `land: MCH_PERSIST_2, CPersistContext_TransferableVector<bool>::TransferIn 0x00CDD050 gets its byte-matching row (missing-code hold, kit MCH_PERSIST_2)`
- Body: `The vector<bool> persist-vector reader slot (vtable 0x012C2EDC slot 3, 22 bytes) lands as plain C++ on the shared persist headers (RELOCATION_MATCH, test PASS). Retail tail-calls CPersistTraits<bool>::TransferIn 0x00403FF0 with the traits object homed in the dead index slot; VC7.1 emits that once the reader's inline body is visible in the TU, as in the home row. The name is in Ego_r and FableWin.`
