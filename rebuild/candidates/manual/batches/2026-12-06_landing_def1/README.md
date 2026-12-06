# DEF round one: 48 def-class Alloc factories (2026-12-06, Account A)

Agent DEF (pool `pending/2026-12-06_alloc_factories/POOL_DEF.tsv`): 49 rows matched, 1 held by the agent, 1 held at landing.

- **48 new rows** landed, 48 RELOCATION_MATCH with tests passing, strict headers + strict leaf, graded in the main tree (`verify.log`).
  Manifest: 48 new rows (source `function_partition`); the catalog total grows by 48.
- **Headers:** 33 add-only overlays (opt-ins `_ALLOC`, `_CTOR_DECL` (CThingBaseDef precedent), `_DEF_OVERRIDES` (ctor + missing
  Transfer / Copy / GetSizeofClass, each override cited from both PDBs' type records and `labels_rtti_port.tsv`)); moved asserts pinned.
  hdrcheck2 `=same` for every pre-existing macro (CBossDef's `default=DIFF` is a hdrcheck2 artifact: identical with
  FABLE_RETAIL_DEF_CLASS_BASE, measured in `HEADERS_TOUCHED_b2.txt`).
- **Includers:** 864 landed rows that include a touched header (or a header that includes one) regrade MATCH 106 /
  RELOCATION_MATCH 758, all PASS (`includer_recheck_grades.tsv`).
- **Object check (coordinator):** every object defines its PDB leaf, references only `??2@YAPAXI@Z` and PDB-spelled ctors, and has
  only .drectve / .debug$S / .text / .debug$F (agent's own check: `OBJCHECK.txt`). bindings_multi_check unchanged from HEAD.

## Held
- **0x004D4E07 CAIScratchpadDef::Alloc** (matched, held at landing): it binds the PDB's private `??0CAIScratchpadDef@@AAE@XZ`, while
  the landed ctor row 0x007ABB30 emits `@@QAE@XZ`. One address, one name: queued PRIORITY in NAME_FIXES_QUEUE.tsv (`def1`); land
  both together. The header opt-in `FABLE_RETAIL_CAISCRATCHPADDEF_CTOR_DECL` is in the tree (no user yet).
- **0x0045E7B9 COpinionPersonalityDef::Alloc** (agent): DIFFER 22v22. Header sizeof 0x58, retail allocates 0x54 and its
  GetSizeofClass 0x00456FB8 returns 0x54: a layout fix, not add-only (agent R4).

## Rulings
- **R2 (coordinator):** `engine/CThing*Def.h` are DEF's (def classes); BEH's `CThing*.h` means the thing classes.
- **HEADER_REQUESTS:** `engine/CCombatAbilityAttackBase.h` (Transfer declaration; 0x0044FD00 / 0x0044FD3F / 0x0044FD7E) goes to DEF.
- **R1 (owner question):** both PDBs mark the default ctor compiler-generated for 108 of 126 `tailjmp` rows, all 93 `inline` rows and the
  pilot; the rows declare a user ctor (the brief's recipe and the landed precedents). Bytes match either way; the implicit form emits
  ~60 uncompared COMDATs (agent experiment x1). R3 (11 harness-emitted ctors) waits on R1.
