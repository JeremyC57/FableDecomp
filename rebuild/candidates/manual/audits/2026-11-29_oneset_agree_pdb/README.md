# One-PDB-set agree_pdb selves (coordinator audit, 2026-11-29): for the owner

**The question.** The tracker counts a self as agree_pdb when it has one spelling and that spelling is in the union of the three PDB name
sets (Ego_r, FableWin, Ego_d carved; `naming_status.pdb_names()`). The owner's best-guess rule (CLAUDE.md, 2026-11-25; EXTRA_RULES.md)
lists "one PDB" as a one-source name, to be registered in `rebuild/oracles/descriptive_names.tsv`, which the tracker counts apart from
proven. BRIEF_NF_BATCH line 52 also accepts "one PDB plus the retail call site" as two sources. Today's landings added three
`one-source:fablewin-pdb` lines (0x00461DA1, 0x00B7F3B0, 0x00B7EEC0), which surfaced how large the gap is.

**The count** (the tracker's own loaders and normalisation, rec dump after the NF509 landing, agree_pdb 31,900):

| agree_pdb selves whose spelling is in | rows |
|---|---:|
| two or three PDB sets | 22,386 |
| one set only, no descriptive line | 9,514 |
| no set | 0 |

The one-set rows, by set:

| set | with a binding witnessed by another row | own binding only |
|---|---:|---:|
| FableWin | 1,565 | 4,784 |
| Ego_d carved | 3,117 | 47 |
| Ego_r | 1 | 0 |

"With a binding witnessed by another row" is a reloc_bindings line whose witness is a landed row other than the self. That is a retail
call site, so it is arguably the second source of line 52. On that reading, about 4,830 agree_pdb selves rest on one PDB set alone.

`ONESET_NODESC.tsv` lists every row: address, set, whether another row witnesses a binding, and symbol.

**What was done:**
- No lines were added in bulk, and the tracker is unchanged.
- The per-landing one-set rules (RHP15-1, R509-2) are suspended, because they demote only the rows a landing happens to touch.
- The three lines added today stay. They follow the owner's rule as written, and the older `one-source:fablewin-pdb` / `one-source:pdb`
  lines (33) follow the same basis.

**The owner decides one of:**
- (a) agree_pdb stays "any PDB set" and the one-set lines are dropped;
- (b) every single-source name gets its line, which moves about 4,830 (or 9,514 if a witnessed binding does not count) out of agree_pdb.

## Closed (owner, 2026-11-30)
The owner ruled: **"One pdb, use the name but note that it is one"**. This is neither option above exactly:
- one-PDB names stay in agree_pdb;
- the tracker notes them: each agree_pdb record carries `pdb_sets`, `naming/status/ONE_PDB.tsv` lists them, and SUMMARY.md gives
  the sub-count;
- the 23 descriptive lines that only recorded "in one PDB set" were removed (agree_pdb 31,909 -> 31,932), today's three included;
- lines that record an identity caveat stay: per-TU `?A0x` initializer hashes, anonymous-namespace data, and the two split rows
  0x00442190 / 0x00AF0710.
