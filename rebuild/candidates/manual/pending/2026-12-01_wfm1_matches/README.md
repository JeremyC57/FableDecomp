# wfm1 inventory: parked rows whose best draft matches retail (2026-12-01)

Owner order (2026-12-01): rows that match but are not landed get fixed. This folder is the inventory, not a landing.

- Graded: the 421 parked rows of UNMATCHED_NOW.tsv; 410 had a draft on disk, 11 had none. First pass at HEAD d6eca665ec (one draft per
  row, no flag sweep, non-strict): `GRADES_first_pass.tsv`. 57 rows grade RELOCATION_MATCH. The inventory is partial for DIFFER rows:
  only the first candidate was graded.
- `MATCHES.tsv`: the 57 rows, the draft graded, the 2026-11-28 audit blocker where one is recorded (47 rows), whether the test is the
  draft's own or a placeholder (6 rows: behaviour unchecked), and an asm scan (0 rows).
- `rows/<addr>/`: the matching draft and its test, copied so they survive the scratchpad.
- `SELF_CHECK.tsv`: each draft's `// Leaf:` against the three PDB name sets (51 in a set, 6 not) and landed selfs (0 duplicates).
- A match here is a quick grade. Each row still needs the stock strict regrade, the gained-copy check and the landing gates.
- 0x009F4590 waits on the owner's retail-asm answer and is not to be landed from here.
