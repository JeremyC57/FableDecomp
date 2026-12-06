# BEH round one: 50 CAIStateGroup Alloc factories (2026-12-06, Account A)

Agent BEH (pool `pending/2026-12-06_alloc_factories/POOL_BEH.tsv`), all `tailjmp` rows: `return new CAIStateGroup_X;` under
`#pragma optimize("s",on)`, tail-jumping to the landed out-of-line ctor.

- **50 new rows**, 50 RELOCATION_MATCH with tests passing, strict headers + strict leaf, graded in the main tree (`verify.log`).
- **Manifest:** 50 new rows (module = class, agent_verdict `discovered`, source `function_partition`); the catalog total grows by 50.
- **Headers:** 44 `engine/CAIStateGroup_*.h`, add-only: one `FABLE_RETAIL_<CLASS>_ALLOC_DECLS` opt-in each (`OPTIN_MACROS.txt`;
  ctor `??0X@@QAE@XZ`, Alloc, and `Update` for 5 otherwise-abstract classes; every name in Ego_r + FableWin), moved asserts pinned.
  hdrcheck2 `default=same` and every pre-existing macro `=same` on all 44 (`hdrcheck_latest.txt`).
- **Includers:** the 194 landed rows that include a touched header (directly or through CAIStateGroup_LightWorkCandle.h /
  MinionSleep.h) regrade MATCH 43 / RELOCATION_MATCH 151, all PASS (`includer_recheck_grades.tsv`).
- **Object check (coordinator, independent of the agent's grade.sh):** every object defines its leaf (in a PDB name set), references
  only `??2@YAPAXI@Z` and a public PDB-spelled ctor, and has only .drectve / .debug$S / .text / .debug$F. RELOCATION_MATCH does not
  check relocation symbol names for targets without a reloc_bindings entry (agent BEH found a private-ctor draft that still graded).
- bindings_multi_check: the same 6 multi-target lines as HEAD (pre-existing), none new.

## Rulings (coordinator)
1. The per-class `_ALLOC_DECLS` opt-in at the end of the class body, after an explicit `public:`: accepted as the house form.
2. A forward declaration inside the opt-in (BriarRose, GoToBed, KidReactToBlockage): accepted (declaration only).
3. The four VillageTask rows include `engine/CIntelligentPointer.h` themselves: kept (no change for existing includers).

Open (owner): DEF's R1 — both PDBs mark most of these default ctors compiler-generated; rows declare them (landed precedent).
