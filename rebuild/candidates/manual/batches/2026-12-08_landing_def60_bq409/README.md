# Landing def60_bq409 (2026-12-08): the char size-constructor swap, held for account B's R60-1, now landed

Agent DEF60's run bq409 (brief `pending/2026-12-06_alloc_factories/BRIEF_DEF60.md`), held in `pending/2026-12-08_def60_held` until account B answered
R60-1 in `docs/journal/2026-11/COORDINATION_LOG.md` (2026-12-08 B->A: "R60-1 yes"). Main DEF60 record: `batches/2026-12-08_landing_def60_inv`;
companion `_invpc`. B's question and the evidence: B_ANSWERS.md (a), AGENT_README.md.
- 9 rows. 0x00410F30 is `std::vector<char>::vector(size_type)` and 0x00411910 is `CArray<char>::CArray(unsigned int)` (one PDB set, FableWin): the
  landed selves and bindings had them swapped (four identical 77-byte retail bodies; FableWin's caller split 2 / 6 matches retail's).
- Callers ported: 0x00507C30, 0x004B6380 (the made-up `N_00411910::CByteArray` stand-in onto engine/CArray.h), 0x00996390, 0x009A8840, 0x009EC890,
  0x00B41FA0, and **B's 0x00409730** (one define, FABLE_RETAIL_STLP_VECTOR_N_OUTOFLINE -> FABLE_RETAIL_CARRAY_SIZE_CTOR_OUTOFLINE, as B agreed).
- No header changed. reloc_bindings: 3 deletes, 2 adds. The vector<char> add is witnessed by 0x004A0D90 (not a row of the run; regraded with it,
  RELOCATION_MATCH PASS), so it went through HAND_TABLE_CHANGES.tsv.
- Tracker: exactly the 2 expected moves (0x00410F30 / 0x00411910 split_fixable -> agree_pdb). Witness and hand stages PASS (32 of 32 control lines).
- T3: `nf291 0x00411910` (entry 92, the N_00411910 stand-in binder) is resolved and removed (T3_PULLED.tsv). `nf314 0x00996390` (census WRONGCLS,
  unrelated to this define change) was set aside for the landing and restored byte-identically (t3_restore.py).

## Coordinator ruling: the pk stage's leaf-referenced NEQ in 0x00507C30 (DEBT D60-2)
pk_all reports `??0?$vector@DV?$allocator@D@std@@@std@@QAE@I@Z` at 0x00410F30 in 0x00507C30's object: the 88-byte generic-loop copy, leaf-referenced,
NEQ v retail's 77 bytes. HEAD's object already had a leaf-referenced NEQ copy on the same call (`??0?$CArray@D@@QAE@I@Z`, 19 v 77 bytes;
logs pk_head line). The swap renames that debt; it does not add it. This is RN564-2 modulo the rename (the def60_c298 / nfb1_c298 precedent).
Accepted as debt, booked in T3_PORT_QUEUE (`def60_bq409 0x00410F30`). FABLE_RETAIL_STLP_FILL_CHAR makes the copy EQ but moves 0x00507C30's
parse-loop exit reloads, so the fix needs another device.

## Landing notes
- First attempt: the lander refused the out-of-run witness line. relabel_tab had already relabelled 0x00410F30 / 0x00411910 in
  build_candidates.ps1, rebuild/manifest/functions.tsv and rebuild/oracles/auto-re-candidates.tsv, so pre's stale check failed until all three were
  reverted (GOTCHAS line).
- Open: DEBT D60-1 (engine/CArray.h line 129's SIZE_CTOR_VISIBLE_NOINLINE comment still names 0x00410F30 as CArray<char>; no row uses that opt-in now).
