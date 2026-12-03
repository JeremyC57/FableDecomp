# GATES 0x00DA71E0 NScript::CQ_MinionClifftopChaseScript::GuardChatter (P50PRED)

Graded on top of UNITS/isthingalive_dtor (its HEADERS as FABLE_HDR_OVERLAY, its ported owner 0x00E241B0 in the link), at HEAD after the
p50-QUESTBAR landing. Flags /d2inlS64 (FLAGS.tsv).

| gate | result |
|---|---|
| vland non-strict | RELOCATION_MATCH, test PASS (2250 scenarios) |
| vland strict (HEADERS + LEAF + RELOCS) | RELOCATION_MATCH, no warnings |
| test (R-WFM4-1) | row text verbatim on the engine headers; script-interface slots 7/70/87-90/264/364-366 instrumented; independent Oracle; 5 state x 3 health x 150 stop points; all five dialogue kinds covered. Negative controls: cooldown 12->11 FAIL (3022), CHATTER->TAUNT FAIL (338) |
| purity | genuine (src, test); 12 inline_depth pragmas under the row's `// Inline-budget:` line (accepted, R-WM4SPELL-2 / R-WFM4-6) |
| row-text member definitions | none (moved to the unit's header opt-ins) |
| name_gate | PASS (self agree_pdb; every callee agree_pdb or a pre-existing split_fixable with the row spelling = landed self) |
| pk_all --leaf (land_check form) | 6 EQ, 12 NOADDR (leafref n, reach n), 0 NEQ |
| pk_all --addrs (HEAD definers' addresses) | ??1CIsThingAlive 84 EQ at 0x00E241B0; ??_GCIsThingAlive 46 v 45 NEQ at 0x00CDF160 (n, n; compiler-generated; R-LINKORDER-1 debt, DEBT.tsv) |
| definer link | unit set 0 duplicates (owner ported); without the owner port the row would add a second ??1CIsThingAlive LNK2005 pair beside NoDuplicates 0x00E241B0 (by-symbol added 0: 0x00D6A360 already has it) |
| relocation pairs | 15, all present in reloc_bindings.tsv (evidence/relpairs_00da71e0.tsv); no table change |
| tracker | 0 moves (already agree_pdb through 0x00DA6D50's binding), 0 new or wider splits |
| T3 | no line names 0x00DA71E0 |
