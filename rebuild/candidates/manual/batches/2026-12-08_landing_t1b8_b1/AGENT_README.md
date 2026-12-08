# T1B8 b1: 0x00CFF110 NScript::CQ_AwakeningTheOracleScript::WatchForAliveTablets (new, 2180 B)

- Grade: strict headers + strict leaf, RELOCATION_MATCH, test PASS (`00cff110_TEST PASS`); oracle `T1B8_b1` (`$S/batch/T1B8_b1_oracle.tsv`).
- Independent of every other batch and run. No header change, no reloc_bindings change (0 added / deleted / respelt).
- Plain C++, no inline device: every inner `for` (reward, cursed, both find-and-erase loops) uses the generated-script FOR form
  `if (false) {} else for (...)` (landed 0x00D20A40), which puts VC7.1's per-site ~CScriptThing split where retail has it. The plain `for` (2418 B) and the other shapes / flag scans / inline_depth probes are in
  probes/RESULTS.tsv.
- relsym: 0 problems (logs/RELSYM.txt). Pick-any (logs/PKPROOF.txt): 11 EQ, 21 NOADDR, 1 NEQ: ??4CScriptThing@@QAEAAV0@ABV0@@Z (25 v 74 at
  0x008AB980), not referenced by the leaf, bound at HEAD -> EXTRA_RULES 2026-11-21 debt, booked in T3_PROPOSED.tsv.
- DEBT: local names (tablets, count, pass, grave_number, grave, rewards, n, it, i) are descriptive (no local names in the PDB sets); the
  `count` local (retail computes the size before grave's ctor) and the `break` to a closing check after the endless loop (retail 0x00CFF900)
  are inferred from the bytes.
