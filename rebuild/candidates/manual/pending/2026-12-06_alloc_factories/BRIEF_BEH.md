# Agent BEH (2026-12-06): behaviour / mode / script / thing Alloc factories

You are **BEH**. Read `BRIEF_COMMON.md` (same folder) first and follow it; `<YOU>` = `BEH`.

- **Pool:** `POOL_BEH.tsv` (311 rows): 202 `CAIStateGroupBase` (`?Alloc@CAIStateGroup_X@@SIPAVCAIStateGroupBase@@...`),
  62 `NCreatureMode::CModeX` (return `CTCCreatureModeManager::CModeBase*`, arg `CThing&`), 39 `NScript::CQ_*Script`
  (`CScriptBase*`), 1 `CScriptDataBase`, 7 `CThing*` (`CClass*`). Order: `CAIStateGroup` rows with a header first (`tailjmp`, then
  `inline`), then the modes, then the scripts (AUTH30 R2 in EXTRA_RULES: script Alloc + ctor go in the class header's opt-in, the nf88
  form; read it before the first script row), then rows with no header, and the 7 `CThing*` rows **last** (`engine/CThing.h` has a
  very large includer set: add-only opt-ins only, and list every macro you add in NOTES.md).
- **Your headers (only you edit these, in `$A/HEADERS`):** `engine/CAIStateGroup*.h`, `engine/NCreatureMode*.h`,
  `engine/CTCCreatureModeManager*.h`, `engine/NScript*.h` / `engine/CQ_*.h` / `engine/CScript*.h`, `engine/CThing*.h`.
- **Not yours:** `engine/CDefClassBase.h`, `CSubDefClassBase.h`, `CParentDefClassBase.h`, `engine/*Def.h` (agent DEF). If you need
  one, write `HEADER_REQUESTS.tsv` and hold the row.
- `inline` rows with no vtable store are `call <ctor>(args); ret` shapes (e.g. NCreatureMode); the ctor row is landed, so declare it.
