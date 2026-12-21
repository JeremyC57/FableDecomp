# Name research, 2026-12-21 (six lists, 807 link-breaking rows with no settled name)
- Each folder has ROWS.tsv (the rows), PROPOSALS.tsv (name, verdict, evidence per row), NAME_FIXES.tsv (landed names shown wrong) and tools/ (reference scripts).
- The files hold the coordinator's rulings, so use them, not the scratch copies. Brief and verdicts: `../prompts/2026-12-21_NR_name_research.md`.
- Rulings:
  - Names known only from the GameCODA or DirectShow SDK are DESCRIPTIVE (basis sdk), also where the bytes are identical.
  - A libpk class name that is already landed on the same table may be used for its other members, as DESCRIPTIVE (owner vendor-code ruling 2026-11-04).
  - 00c3a700, 00c3a720, 00c3a740, 00c3a760, 00c3a780 take ??0CInstance{Final,Format,Frame,Start,Stop}Channel@@QAE@XZ, the classes of the landed destructors 00c39ba0 to 00c39ce0. This replaces NR1's generated names.
  - 004adff0 is ~_Rb_tree and 004ae200 is ~map of the same instance (the lower address of a pair takes the base member).
  - 00c2cfc0 gets a generated name: 00c2d080 holds ??_GCEventContainer with better evidence.
