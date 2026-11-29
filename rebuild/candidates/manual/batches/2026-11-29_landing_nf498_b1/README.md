# nf498 b1 (2026-11-29): one Leaf line

- **Row:** 0x00C6BE60 `?SAL_CalcMacroFxGains@@YAXMMMMPAM@Z`. The change is a comment-only `// Leaf:` line.
- **Gates:**
  - vland at HEAD is RELOCATION_MATCH PASS, and so is the new row.
  - objgate ALL_EQ, with `.drectve` equal and a planted control that flags.
  - The graded symbol is the Leaf.
  - land_scripted accepted 1 and held 0.
- **Name basis (R498-6):** the GameCODA SDK defines the exact symbol, which is one source. The `descriptive_names.tsv` line is re-based from
  `style` to `one-source:gamecoda-sdk`. The row stays a registered best guess.
- **Tracker:** 0 new splits and no status moved. The address was already agree_descriptive through its caller's binding.
- **Not landed:**
  - lib1-3 (109 toolchain stubs): R498-3 gives them no Leaf lines; the tracker reads their claim line instead.
  - The 29 holds in `pending/2026-11-29_nf498_handback/batches/leaf/HELD.tsv`.
