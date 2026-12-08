# Landing t1b6 b1 (2026-12-08): 0x0062A180 CWorld::EAControlledCreaturePlayerInteraction (T1B6's held row)

Agent T1B6's batch b1 (`pending/2026-12-08_t1b6_held`, ruling in its README). It was held for one address, one name: its object calls 0x00581D8E
by the const spelling `?IsContextSensitiveOpinionExpressionAvailable@CTCInventory@@QBE_NXZ`, and the landed self was QAE. NFB9 run inv581
(`batches/2026-12-08_landing_nfb9_inv581`) respelt that self to QBE, so b1 now lands as the agent handed it back. The agent's record is AGENT_README.md.

- Coordinator grade (batch_template, STRICT_HEADERS + STRICT_LEAF): RELOCATION_MATCH PASS, test PASS, objcheck9 0 bad of 1. No vland warning:
  the six dtor RELOC_NAME warnings the agent saw were cleared by run p62a180's relabel.
- reloc_bindings: the 13 adds of TABLE_CHANGES.tsv (six ctors, six `??1...@@UAE@XZ` dtors, the QBE line), each once, witness 0062a180.
  No new duplicate pair (162 before and after); multi-target lines 21 -> 21.
- Tracker: 0 status moves. 0x0062A180 was already agree_pdb as a bound target; it is now landed with that self.
  (EXPECTED_MOVES.tsv guessed none -> agree_pdb.)
- No header changed. No account-B address is touched.
