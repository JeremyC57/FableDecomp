# Tier-1 Alloc factories (2026-12-06, Account A)

Owner, 2026-12-06: "Start with two agents opus 5.5 high" on the referenced-function queue
(`rebuild/manifest/function_partition/REFERENCED_QUEUE.tsv`, tier 1; `docs/HANDOFF.md` 2026-12-04).

## Pool
The 530 tier-1 `?Alloc@<Class>@@S...` factories. Every one has no manifest row, a code-pointer reference and a name bound by landed
callers that is in a PDB name set. Split by the class the factory returns, so the two agents' header trees are disjoint:

| agent | pool | rows | returns |
|---|---|---:|---|
| DEF | `POOL_DEF.tsv` | 219 | `CDefClassBase*` (129 via CSubDefClassBase, 90 via CParentDefClassBase) |
| BEH | `POOL_BEH.tsv` | 311 | `CAIStateGroupBase*` 202, `CModeBase*` 62, `CScriptBase*` 39, `CClass*` 7 (CThing family), `CScriptDataBase*` 1 |

The other 76 tier-1 rows (DeleteData, the Wife*Update family, ...) are round two.

## Pre-screen (from the retail bytes; `POOL_*.tsv` columns)
- `shape`: `tailjmp` = `push size; call operator new 0x00BFEA1A; test; pop; je; mov ecx,eax; jmp <ctor>; xor eax,eax; ret`
  (/Os). `inline` = the constructor is inlined (base ctor call(s) + vtable store) or called with arguments before `ret`.
- `callees` / `callee_status`: every callee of all 530 is a landed row (L).
- `alloc_size` vs `header_sizeof`: no mismatch where a header asserts a size.
- `vtable_rtti`: every inlined DEF row stores the vtable whose RTTI names its own class (identity, second source).
- `header`: the engine header that models the class, if any (DEF 40 rows and BEH 114 rows have none).

## Pilot (coordinator, 2026-12-06): 0x0044F644 CInventoryItemDef::Alloc, RELOCATION_MATCH PASS, strict headers + strict leaf
`pilot/`: row, test and the add-only header opt-in (`FABLE_RETAIL_CINVENTORYITEMDEF_DEF_OVERRIDES`: ctor, Transfer, GetSizeofClass
declarations). Lessons:
- `engine/CSubDefClassBase.h` / `CParentDefClassBase.h` need `#define FABLE_RETAIL_DEF_CLASS_BASE`.
- **A compile error makes Wine's cl.exe spin at 100% CPU instead of exiting** (this is the 12-04 "hang"). Pre-check every source with
  clang `-fsyntax-only` before cl (command in the briefs).
- Rows with no manifest row grade OUTSIDE_MANIFEST. Each agent grades in a private worktree (`$S/w23/wt_<AGENT>`) whose
  `rebuild/manifest/functions.tsv` carries `_partition_ref` rows for its pool; `FABLE_ROOT` points there. The coordinator adds the
  manifest rows of landed rows only, at landing (this grows the known-function total by the rows landed).

## R1 ruled (owner, 2026-12-06): "For the constructors you asked about, do them the way retail does if possible"
Default constructors follow retail's PDBs. Where Ego_r and FableWin both mark a class's default ctor compiler-generated (R1_CTOR_FLAGS.tsv,
`batches/2026-12-06_landing_beh2/`; DEF's R1_OPTIN_LIST.tsv), the class declares no ctor: the row relies on the implicit one (an `inline` row
models the inlined body through the shared header's members; a `tailjmp` row's out-of-line ctor row is the implicit ctor's COMDAT). Where retail
declares the ctor (user-declared in the type records), it is declared, with the PDB access. This releases the R1 holds (inline-ctor Allocs, R3's 11
classes, R5 CThingNoiseDef, the 7 CThing Allocs). Follow-up: the landed opt-ins marked `// R1: compiler-generated in Ego_r + FableWin` (and round
one's unmarked ones in R1_OPTIN_LIST.tsv) move to the implicit form where the bytes still match; a row whose bytes need the declaration keeps it
and says why ("if possible").
