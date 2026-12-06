# Agent DEF (2026-12-06): def-class Alloc factories

You are **DEF**. Read `BRIEF_COMMON.md` (same folder) first and follow it; `<YOU>` = `DEF`.

- **Pool:** `POOL_DEF.tsv` (219 rows, all `?Alloc@<Class>@@SIPAVCDefClassBase@@XZ`). Order: `tailjmp` rows with a header and a
  `size_check` of `ok` (69) first, then `tailjmp` with a header (40), then `inline` with a header (70), then rows with no header (40).
- **Your headers (only you edit these, in `$A/HEADERS`):** `engine/CDefClassBase.h`, `engine/CSubDefClassBase.h`,
  `engine/CParentDefClassBase.h` and every `engine/*Def.h` / `engine/*Def*.h` class header of your pool. Prefer per-class opt-ins;
  touch the three base headers only if no per-class route works, and say why in NOTES.md.
- **Not yours:** anything under `engine/CAIStateGroup*`, `NCreatureMode*`, `CTCCreatureModeManager*`, `NScript*`, `CScript*`,
  `CThing*` (agent BEH). If you need one, write `HEADER_REQUESTS.tsv` and hold the row.
- `inline` rows: retail inlines `CSubDefClassBase()` / `CParentDefClassBase()` or a derived ctor; check `engine/CSubDefClassBase.h`'s
  `FABLE_RETAIL_CSUBDEFCLASSBASE_CTOR_INLINE` and the 12 landed def Alloc precedents before inventing anything.
