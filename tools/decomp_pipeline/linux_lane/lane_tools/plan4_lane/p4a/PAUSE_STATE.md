# PLAN5 agent A: state, round 17 (2026-12-17; interim, written between kits)

S=/tmp/claude-0/s/998039617953/scratchpad. Lane: $S/p4a. Earlier rounds: PAUSE_STATE_round16.md .. _round2.
Worktree: $S/wt_p4a17 (base dc2a33275b); gate17.sh, vft2/env17.sh, r11b2/r11b5 proof.py point at it. Clean the tree after every gate.

## Round 17 so far
- P4A_MIX16 PASSED (g5, base dc2a33275b, KIT_P4A_MIX16_GATES_PASS, moves 4 expected 4) and was handed to main.
  Kit: $S/p4a/kits/P4A_MIX16. Moves: 00905fd0 split_pdb_multi->agree_pdb, 00454cfa split_unknown->agree_descriptive (004715ab binder),
  004e959d / 004ea2bb split_fixable->agree_pdb. Outside FILES: reloc_bindings 4 deletes, self_symbols 2 replaces, T3_PORT_QUEUE 1 line.
- Held for the CPersistTraits unit: mix16/held/cps (selves 00405940 0044b890 004cbc70 004cbd50 005d8185, binder 00619130).
  Their DECISIONS / EXPECTED_MOVES lines and the 0044b890 reloc_bindings delete: mix16/cfg/*.tsv.r16 (the round-16 9-move cfg).
  mix16/new still holds the 15 MIX16 files: use a fresh lane dir for the unit.
- Coordinator answer (0x0045228F step 5): spell 007e1e30's stand-in -> template change as ONE TABLE_CHANGES `replace` line
  (symbol `old -> new`, the rmap in land_check.sh ~line 389), not delete + add. HEAD's copy then counts as HEAD debt if debt_changed.py
  finds it comdat_cmp IDENTICAL; the 60 vs 55 NEQ stays pre-existing. If it still stops, send main the gate log lines. After the unit.

## Next
1. CPersistTraits unit (brief item 2): census from mix16/g4 (STRONGDEF.txt, sd/); comdat_cmp home vs landed copies first; header
   bodies only under new guarded opt-ins; out-of-line callers keep calls (__declspec(noinline) inline, precedent 0045ec72); decide bool.
2. 0x0045228F with the replace line. 3. Held respells' binders (007e3820 007e3930 0040fe60 00452335 004b85d0). Then E1/E3/F1/C7/B2.
