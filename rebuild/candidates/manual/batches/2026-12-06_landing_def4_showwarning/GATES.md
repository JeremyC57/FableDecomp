# runs/showwarning -- gates (agent DEF2; regraded by agent DEF3, 2026-12-06, worktree e7ac4d786b)
| gate | result |
|---|---|
| vland --recheck-landed HEAD strict | HEADER_POLICY |
| vland --recheck-landed new ns / strict | RELOCATION_MATCH PASS / RELOCATION_MATCH PASS, 0 WARN |
| relocation-symbol check (evidence/relocs_0059dabb.tsv) | 7 BOUND; the string literal NOT_IN_TABLE (unchanged from HEAD) |
| apply_table (sandbox copy) | misses 0; multi-target 22 -> 22 |
| land_check pre (claim DEF) | PASS (evidence/land_check_pre.md) |
| tracker dry run (runwork/trk) | exactly EXPECTED_MOVES.tsv |
| hdrcheck2 | CTCInventoryTrade.h CHANGED, default=same, every pre-existing macro =same |
| pk_all --leaf (evidence/pk_new_0059dabb.tsv) | LowerBound 0x0040F020 EQ (PASS26 instance before the size pragmas); HasTC 0x004118C0 NEQ leafref n, reach n (byte-identical to 0x0059F304's copy); no leaf-referenced NEQ |
| .drectve HEAD v new | EQUAL |
| strong definers | the leaf only |
| DEF4 regrade (dc8e58e686) ns / strict | RELOCATION_MATCH PASS / RELOCATION_MATCH PASS, 0 WARN |
| DEF4 pk HEAD v new | gained HasTC 0x004118C0 12-byte pick-any NEQ (reach n), byte-identical with relocations to the landed 0x0059F304 / 0x00587847 copies (evidence/hastc_identity.txt, RN-DEF6-1 ground); leaf-referenced NEQ 0 (HEAD 1) |
| DEF4 tracker (sandbox dc8e58e686) | exactly EXPECTED_MOVES (1) |
| DEF4 land_check pre (claim DEF, repo 698a071f5a) | PASS (evidence/land_check_pre.md) |
| DEF4 evidence on dc8e58e686 (gen/evid.sh, HEAD objects = lc/showwarning/headwd) | strict RM PASS; .drectve EQUAL to HEAD; strong definers: the leaf only; relocations 7 BOUND + the string literal 0x01252FF4 (not in the table, as DEF3) (evidence/relocs_, drectve_, definers_0059dabb) |
