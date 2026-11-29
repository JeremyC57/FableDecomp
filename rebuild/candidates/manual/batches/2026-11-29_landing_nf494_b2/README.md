# Landing nf494 b2 (2026-11-29): 2 binder units and Codex row 0x00A19430

## Binder units (agent NF494)
- **00a198c0:** the datum 0x01397130 is respelled to the anonymous-namespace form Ego_d carries,
  `?ADDITIONAL_HEIGHT_TO_CHECK_Z_FROM@?A0x<hash>@@3VC3DVector@@A`.
  - The table line carries the hash of the landing compile, `?A0xb3b48a3b`; the agent's lane hash was replaced after the landing.
  - The hash depends on the build path; the tracker merges ?A0x tags.
  - descriptive_names.tsv: the 01397130 line is replaced, one-source:egod, at the same hash, because the tracker compares the
    registry exactly.
- **008508b0:** the self becomes ABE with const pointers (both PDB sets; the header already declares it).
- **land_scripted:** 2 accepted, 2 landed; table replace 1, misses 0.

## Codex row 0x00A19430 CNavigatorFlyer::GetRandomNavigablePos
- It is Codex pass 31's source (pkg/SOURCE_INDEX.tsv), landed by vland with LANDVERIFY_STRICT_LEAF=1: RELOCATION_MATCH PASS.
- The oracle bytes were cut from Fable.exe at landing (the hand-back carries no bytes).
- **rowcheck:** the graded symbol is the leaf, no hard relocation, pk 24 NOADDR / 0 NEQ, no vftable, no strong duplicate.
- **Purity:** genuine.
- **The datum:** the row defines its own TU-local copy of the anonymous datum under its own hash, as each retail-TU row does.
- **Tracker** (b1 -> b2 + row): agree_pdb 31,428 -> 31,430, 0 new splits, total +1.

## Held from NF494 (`pending/2026-11-29_nf494_handback/STATUS.tsv`)
- 0x00850A80 is held (ruling Q3). Its 3 pick-any template instances duplicate strong landed owners (0x0042AF3C, 0x006D3EF0, 0x005DA300);
  these go to the header-port pass.
- 0x009F57A0 and the access-only wave were not reached; they go to NF495.
