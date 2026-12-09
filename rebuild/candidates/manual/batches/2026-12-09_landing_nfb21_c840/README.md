# Landing nfb21_c840 (2026-12-09): 0x00C3C840 takes the SDK self ??_GCCodaObjectBase@@UAEPAXI@Z

Agent NFB21 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB21.md`), coordinator account A. Agent README: AGENT_README.md.

- 0x00C3C840: `??_GCVtable_012b5868@@UAEPAXI@Z` (placeholder) -> `??_GCCodaObjectBase@@UAEPAXI@Z` (descriptive basis one-source:gamecoda-sdk).
  This is NF432's held hold_d1 port (R-NF432-1), rebuilt on current main. Strict goes from LEAF_MISMATCH to RELOCATION_MATCH.
- Table:
  - delete `??3CVtable_012b5868@@SAXPAX@Z 00c3c370 00c3c840`;
  - hand rewitness: `??_7CVtable_012b5868@@6B@ 012b5868` moves its witness from 00c3c840 to 00c3f490, which still emits it. The template's
    post stage refused until the coordinator applied this line; the post stages were then re-run and passed.
- T3:
  - The two nf404 lines naming 0x00C3C840 were set aside for the land (aside.json, restored byte-identically). They were then narrowed: the
    address is dropped and a NARROWED note added. Their other three addresses stay open.
  - The nf432 hold line is marked DONE.
- Gates: pre PASS (with the lines aside); lander 1 landed; multi-target 21 -> 21; tracker exactly the 1 expected move (00c3c840 standin ->
  agree_descriptive); pk --leaf OK, 0 NEQ; re-witness OK; post PASS.
- Flag F-NFB21-6 (agent): the uncovered gap function at 0x00C3C890 is a 9-byte `??0CCodaObjectBase` pick-any copy (EQ, no xref): a new row
  for the gap scan.
