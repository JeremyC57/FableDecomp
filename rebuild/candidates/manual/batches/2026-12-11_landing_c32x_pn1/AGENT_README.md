# C32X run pn1: unit OWN:00abcc20, the strong placement-new copy in 0x00ABCC20 (lands before runs/tp2 and runs/tp3)

One landed row changes in place: 0x00ABCC20 C3DMeshFileGroupChunk::AddVertex. Its TU defined placement
`void* operator new(unsigned int, void* p) { return p; }` without `inline`, so its object carries `??2@YAPAXIPAX@Z` as a strong copy
(COMDAT selection 1). The Codex rows 0x00AE1A90 (tp2) and 0x0096A8B0 (tp3) emit it as pick-any (selection 2, as `<new>` declares it).
Linked together, they gave LNK2005 on the Codex rows (evidence/LINK_pn1.txt, head).

The fix is one word: `inline`, the spelling 2,238 other landed TUs already use for their local placement new. Only `inline` was
added; the plain grade and the pk lines are identical to head (below).

## Gates
- Grade: plain RELOCATION_MATCH head and new. The landed test is unchanged and passes.
- Strict stays HEADER_POLICY, as at HEAD (pre-existing: SHARED_HEADER_AVAILABLE for C3DVertexBlend2, CArray and C3DMeshFileGroupChunk;
  the row models them locally). This unit does not change that.
- Purity: genuine.
- pk (landing form): 1 EQ (placement new, EQ to retail 0x00405C10, 5 bytes) and 4 NOADDR, identical to head. Gained-copy holds: 0
  (evidence/GAINED.txt).
- Link (evidence/LINK_pn1.txt): head has 1 duplicate (`??2@YAPAXIPAX@Z`, selection 1 in 0x00ABCC20); new has 0 duplicates (all three
  copies selection 2, 5 bytes).
- Caller census (evidence/CALLERS_pn1.txt):
  - xrefs gives two retail call sites of 0x00405C10, in 0x009F7890 and 0x009F7AD0. Both were compiled: 0x009F7AD0 has no copy;
    0x009F7890 has a pick-any copy (selection 2) of 8 bytes, a different body from the 5-byte retail one. That is pre-existing; it is
    not a duplicate, but it is reported here.
  - The owner 0x00405C10 is landed as the stand-in `CFourierAnalysis_00405c10`, so it emits no `??2` symbol.
- Tracker: 0 moves. evidence/TRACKER_SIM.tsv is the sim run with HEAD's self symbol. The row has no `// Leaf:` line, so the default
  sim took the short payload leaf `AddVertex` and showed a false agree_pdb -> split_fixable.
- T3_PORT_QUEUE: no line for 0x00ABCC20 (case-insensitive grep).

SELF_SYMBOLS / relabel / TABLE / CATALOG / DESCRIPTIVE / EXPECTED_MOVES / DEBT: header only.
