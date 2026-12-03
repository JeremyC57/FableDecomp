# UNITS/EAX4 (P50EAX, park50, 2026-12-03, round 2): the co-rows 0x00C51F50 needs so it opens no split

Rows (one unit, value 00c51f00; land_scripted run dir): 0x00C51F00 (self respell + emission of the header inline through the EXTRA_RULES
anonymous-namespace scaffolding, R-P50EAX-2), 0x00C68510 (self respell), 0x00C597E0 (port onto the engine headers, self respell). No header
changes. All three ACCEPT. Land this run with land_all (relabel.tsv has no header line: relabel_tab reads every line), then NEW/ (0x00C51F50)
with verify_and_land. The unit lands whole: each co-row alone opens a split. Round-2 gates: GATES.md. Rulings: ../../COORDINATOR_RULING.md
(R-P50EAX-1 applied on its DEBT branch: no PDB set has the CODA names; R-P50EAX-2 applied: harness converted to the class-template form
with a LOCAL_OK.tsv line). DESCRIPTIVE.tsv now has a header line and no separate REMOVE line (the 00c597e0 line replaces by address).

Round 1 table (the harness was then a function template; the gates are re-run in GATES.md):

| gate | 0x00C51F00 | 0x00C68510 | 0x00C597E0 |
|---|---|---|---|
| vland non-strict HEAD -> new | RM PASS -> RM PASS | RM PASS -> RM PASS | RM PASS -> RM PASS |
| vland strict HEAD -> new (relabel shadow) | HEADER_POLICY -> **RELOC_IDENTITY** (`ProcessChanges` -> 0x00C51A20 label `CEAXManager::QueueCommit`) | RM PASS -> RM PASS | RM PASS -> RM PASS |
| leaf HEAD v new | 76 bytes raw EQUAL, 2 relocs same offsets (symbols respelled) | 1184 bytes raw EQUAL, 58 relocs same offsets ($L numbers only) | 55 bytes, one DIR32 field differs (+0x21: addend 0 on g_pEAXManager v 0x18 on CODA = the same retail 0x0143BB70); relocs same offsets |
| .drectve | EQUAL | EQUAL | EQUAL |
| name_gate HEAD -> unit | FAIL (5) -> FAIL (1) (the RELOC_NAME) | FAIL (4) -> FAIL (3) (HEAD's own test-model SHARED_HEADER_AVAILABLE, DEBT) | FAIL (3) -> **PASS** |
| test | new real test (links the row object; mutation ProcessChanges(…, 0) via a header overlay FAILs on the final row) | HEAD test, method renamed only (rename) | new real test (fake vtable slot 4, explicit-instantiation field access, stub SetEAX4Source; mutation -9 -> -8 FAILs) |
| pk_all | NOADDR n/n `??$EmitSetEAX4Source@…` (the harness instantiation); the leaf is the pick-any copy | none | NOADDR n/n `?GetEAX@CCodaContext` |
| purity | genuine | genuine | genuine |

- TABLE_CHANGES: `apply_table --dry` {'delete': 2, 'add': 2, 'rewitness': 1} misses 0; multi-target 21 -> 21, new [].
- Old-spelling census (all landed sources, grep; reloc_bindings): `SetEAXProperty@CCodaVoice` is emitted only by HEAD 0x00C597E0 (self). The table has no binding, and the CCodaVoice / CSoftwareVoice ctor rows 0x00C59BA0 / 0x00C5B1A0 model no slot 15, so no landed vtable names it. `SetVoiceProperty@CEAXManager` is emitted only by HEAD 0x00C51F00 (self) and 0x00C597E0;
  `SetSourceProperty_00c68510` only by HEAD 0x00C68510 (self) and 0x00C51F00 (other hits: comments, row-local test models, the header
  declaration); `QueueCommit@CEAXManager@@QAEXK…` is still emitted by landed 0x00C52980, so its line is rewitnessed, not deleted.
- Tracker (expectation written first, evidence/tracker): H -> U moves 00c51f00 agree_unverified -> agree_descriptive, 00c68510 standin ->
  agree_descriptive; 00c597e0 spelling change at agree_descriptive; 0 new or wider splits; queue counts unchanged.
- DESCRIPTIVE: three one-source:gamecoda-sdk lines; the 00c597e0 line replaces the existing style line (`?SetEAXProperty@CCodaVoice…`).
