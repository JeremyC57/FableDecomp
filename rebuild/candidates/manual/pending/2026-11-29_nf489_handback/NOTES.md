# NF489 hand-back (2026-11-29): R487-1 destructor units, R487-2 census, EXT triage, self-retype pilot

## Setup
- NF487's tools were copied in, with agentNF487 / agentNF485 / agentNF481 changed to agentNF489 and the lock owner to NF489.
- The symbol cache was copied from NF487 (1,665 entries). Entries are keyed by source hash, so a source that changed misses and is rebuilt.
- Sandboxes: work/rsroot and work/trk, as NF487's (tools/setup489.sh), plus work/rscat (tools/rscat489.py). rscat holds catalog and
  oracle copies with the landing-time catalog / label / self_symbols changes applied, so name_gate can be read as it will be after landing.
- Baseline tracker at session start (work/trk_base.log): agree_pdb 31,232, T1 1,680.
- A HEAD-now rerun at hand-back reads agree_pdb 31,255. The 23-line difference comes from landings during the session, not from NF489.

## Batch u1: R487-1 CHeroMorphDef unit. 1 ACCEPT (the self); the caller is held (R489-1 / R489-2)
- **0x004E424B, self:**
  - the local model `struct __declspec(novtable) CPatchTesselationEdgeStrip : CDefPointeeBase` becomes
    `class __declspec(novtable) CHeroMorphDef : public CDefPointeeBase { public:` (R480-5 class key, with `public:` and a public base);
  - the destructor declaration and definition are renamed to match;
  - a full mangled `// Leaf: ??1CHeroMorphDef@@UAE@XZ` is added (NF299 Q2), with a `// Naming (NF489, R487-1)` evidence block;
  - the standalone test carries the same identifier-only rename (q2, batches/u1/tests).
- **R480-5 list** (evidence/r4805_004e424b.txt): the only symbol that changes is `??1CPatchTesselationEdgeStrip@@UAE@XZ` ->
  `??1CHeroMorphDef@@UAE@XZ`.
- **dtorsym:** no `??_7` / `??_G` / `??_E` of the renamed class appears. The only ones present are CDefPointeeBase's, unchanged from HEAD.
- **Gates:**
  - vland HEAD = new: RELOCATION_MATCH PASS.
  - objgate (gate489, self rename as a DEF rename): ALL_EQ.
  - strict: HEADER_POLICY -> HEADER_POLICY. HEAD already models CResource / CDefPointeeBase, header classes.
  - namegate489 (new row against its new self): 5 -> 4, NO_WORSE.
  - pk: OK. link: PASS (duplicates 0 -> 0).
  - New vland WARN STANDIN_LEAF: the catalog label is still `CPatchTesselationEdgeStrip::~...`. It goes away with the CATALOG_CHANGES
    label (`standin_leaf.standin` returns None for `CHeroMorphDef::~CHeroMorphDef`).
- **Census of the old self spelling** (ref_scan489, cap 150): REFS 004e0d7e, 00bfc410, 00be8e60, plus 00be5d80 locked by NF488 (not compiled).
  - 004e0d7e and 00bfc410 are definers: the sibling self, and the real ~CPatchTesselationEdgeStrip.
  - 00be8e60 defines its own inline COMDAT copy, so it is a definer too, not a caller.
  - 00be5d80 is NF488's lock in the real CPatchTesselationEdgeStrip family (0x00BE...). The tracker record of 004e424b / 004e0d7e lists
    only the self and the caller stand-in as spellings, so no table line or self binds the old spelling to these targets from elsewhere.
  - No table line binds `??1CPatchTesselationEdgeStrip@@UAE@XZ` at all, so there is no table change.
- **0x004E422F, the caller (u1_hold, lock released):** respelled to `class CHeroMorphDef { public: virtual ~CHeroMorphDef(); };` (r3) with
  `static_cast<CHeroMorphDef*>(def)->CHeroMorphDef::~CHeroMorphDef();`.
  - Passes: objgate ALL_EQ, strict PASS -> PASS (no engine header, only _quarantine), link PASS, xrcheck OK, dtorsym clean.
  - Fails: name_gate is WORSE, 2 -> 3 raw and 1 -> 2 in rscat. The new FAIL is LOCAL_CLASS of the r3 class. The stand-in it replaces was a
    DEBT line, so no FAIL goes away to offset it (NF487 d1's r3 rows replaced FAIL stand-ins).
  - Ruling R489-2. On a yes, the table line is `replace ?CHeroMorphDef_Destruct@@YIXPAX@Z -> ??1CHeroMorphDef@@UAE@XZ` (004e424b, witness
    004e422f).

## Batch u2: R487-1 CBossDef unit. 1 ACCEPT (the self); the caller is a header port
- **0x004E0D7E:** the same edit as u1, onto `CBossDef`, with the same gates and results: ALL_EQ, strict HP -> HP, name_gate 5 -> 5
  NO_WORSE, pk OK, link PASS, dtorsym clean. R480-5: only the `??1` changes.
- **0x004E0D62, the caller (u2_hold, lock released):** strict PASS -> HEADER_POLICY, because the bodiless `class CBossDef` exists while
  engine/CBossDef.h does. name_gate is also WORSE.
  - The header gives no route: it declares no destructor and has three `std::vector` members, so a call through it would expand the
    implicit destructor inline.
  - This is a header-port T3 line (R489-1).
- **The self lands alone in both units.** The callers bind the stand-ins (`?CBossDef_Destruct` / `?CHeroMorphDef_Destruct`), not the old
  self spelling. Their table lines stay valid, so the unit rule does not tie the callers to the self. RULINGS_NEEDED R489-1 asks to confirm.
- CATALOG_CHANGES.tsv: the Module and label and the self_symbols line for each self. The file names may follow.

## Batch t1: R487-2, 9 table-only deletes (CInputProcess* -> 0x00A0D3D0)
- **ref_scan489 rule:** a scope token is waived only when a rebuild/include header declares the member identifier inside that class (a
  class / struct body of the innermost scope, `class Outer::Inner` included). Otherwise the row's own text must spell it.
- **`--dry`:** candidates 0, 2, 0, 0, 5, 2, 0, 0, 0 (the old rule said TOO_MANY for 7 of the 9). Every symbol is REQUIRED (no header
  declares these members).
- **Compiled:** the 5 candidates, the witness TU's owner 0x00488D10 (one object per Option S TU) and one thin witness 0x0048B3B0, all
  RELOCATION_MATCH. Result: NONE for all 9, with nothing locked_not_compiled. The 9 deletes are TABLE_CHANGES.
- **Recall control** (tools/recall489.py, evidence/recall_summary.txt): every (cached HEAD object, member symbol) pair is a known reference.
  - 20,700 pairs over 1,664 rows: 0 LOST, meaning no pair the old rule found is dropped by the new one.
  - A first run found 1 LOST (`?GetParentThing@CActionBase@CTCScriptedControl@@`): the class regex missed the out-of-class
    `class CTCScriptedControl::CActionBase : ... {`. It was fixed and rerun.
  - **Finding:** 4,850 pairs are MISS_BOTH. These are references the row text never names, mostly vftable slots a shared header emits
    (CScriptThing, CScriptGameResourceObjectScriptedThingBase, std). It is a limit of the identifier rule itself, not of this tightening.
    It matters only for symbols a header declares; a stale made-up member like these 9 cannot be pulled in that way.

## EXT lines (task 3): 5 triaged, 18 not reached
- **The `_x@N` / `_x` family (5):** every one is a `__stdcall` / `__cdecl` stand-in for a `__thiscall` PDB member, with every argument on
  the stack and no object in ecx (for example 0x009FC540 `Helper_9fc540(0)` -> `?UnloadNextResource@CResourceList@@QAE_NK@Z`).
  - A parse fix would only reach NF487's decline "no object expression at the call site".
  - Booked as R481-3 research (R489-4).
- **Not reached (18):** non-call references (5), overlapping edits (6), callee text (4), no header comment (2), shared line (1). I took
  the self-retype pilot (the brief's main new route) before these; they are left for the next agent (STATUS `not-reached`).

## Self-retype pilot (task 4): batch p1, 12 units / 14 rows, 14 ACCEPT
### Family ranking (tools/rank489.py; work/pilot/families.tsv, pairs.tsv; no compiles)
SELF_EDIT_CLASSES signature_unique / both: 1,540 rows.
- **721 TYPES_ONLY:** only parameter / return types differ.
- **The rest also differ in access / virtual (+ACCESS), const, the name, the convention or the parameter count.** These are not pure
  retypes. 227 of them show no differing type position at all (for example +ACCESS only, or +PARAMCOUNT, where positions are not
  compared): unclassified here, not shown to be two-edit rows.

Ranked by differing positions among the TYPES_ONLY rows (stand-in type -> PDB type):

| rank | family | positions | typical pair |
|---|---|---:|---|
| 1 | pointer -> reference, same type | 212 | `CThing*` -> `CThing&` (46), `CDataOutputStream*` -> `&` (27), `CPersistContext*` -> `&` (24) |
| 2 | reference, stand-in / other class -> PDB class | 154 | `CMemoryDataInputStreamReader&` -> `CMemoryDataInputStream&` (25), `CDataOutputStreamWriter&` -> `CDataOutputStream&` (18) |
| 3 | pointer -> value, other type | 104 | mostly function-pointer parameters the splitter does not parse (`)(class CThing *`): unparsed, not a real family |
| 4 | pointer -> reference, other type | 80 | |
| 5 | enum by value | 69 | `long` -> `EEnginePrimitiveType` (18); needs a complete enum (shared header or the row's own enum) |
| 6 | pointer, other class -> PDB class | 52 | `CCombatActionBase*` -> `CCreatureActionBase*` (20) |
| 7 | by-value class | 32 | r450b: hold unless a complete type is available |
| 8 | cv only (value / pointer / reference) | 23 / 19 / 18 | `CCharString` -> `const CCharString` return (27) |
| 9 | integer width / sign / bool | 17 + 12 + 10 + ... | `long` -> `bool` (56 pairs over all rows), `long` -> `unsigned long` (32), `int` -> `bool` (33) |
| 10 | wchar | 12 | the `G` / `_W` cases |

Over all 1,540 rows (any class) the top pairs are: `long` -> `bool` 56, `CThing*` -> `CThing&` 46, `int` -> `bool` 33, `long` -> `unsigned long` 32.

### Pilot route (tools/sr489.py, mkb489.py, finalize489.py)
- **Generator:** the clang JSON AST locates every main-file declaration whose mangledName is the old self, in the self row and in each
  census caller. Edits by change kind:
  - **ptr2ref:** the parameter type `T*` -> `T&`. In the self's body, `*p` -> `p`, `p->m` -> `p.m`, and any other use -> `(&p)`. In each
    caller, the argument `&x` -> `x`, else `*x`.
  - **cv_add / cv_drop:** `const` added to or dropped from the type text.
  - **int:** the scalar type replaced.
  - **Both:** a full mangled `// Leaf:` equal to the old self is respelled, and one `// Naming (NF489 sr489)` line is added.
- **Declines:**
  - a caller that declares the member through a shared header: 0x00408C90's unit (0x00652FA4 / 0x00651B04);
  - a self the locator cannot find because it does not apply the row's CompilerFlags (0x004138D0, a /Gr row).
- **Units (unit rule: the census over the old spelling decides the callers):**
  - **pointer -> reference (5):** 00408f50, 006473b9, 00749e40, 00852750, 009896b0, each a unit of one (old spelling NONE outside the self).
  - **cv (3):** 0063bbc0 (drop), 00bf1030 (add), and 00a36010 (add) with its caller 00a36e70.
  - **integer (4):** 009f9fa0 and 0080f210 (`unsigned long` -> `long`), 00a892a0 (`long` -> `unsigned long`), and 00408900 (return
    `long` -> `unsigned long`) with its caller 00548790.
- **One hand change:** 0x00A36010 stores the now-const parameter into `C3DMeshObject::MeshInfo`. That member is non-const in the PDB
  (struct_layouts_egor), so the row writes `const_cast<C3DMeshInfo*>(meshInfo)`. It adds no bytes.
- **Gates (14 / 14):**
  - prechecks: clang PASS on every HEAD row and test and every new row;
  - vland HEAD = new: RELOCATION_MATCH PASS;
  - strict: HEADER_POLICY -> HEADER_POLICY, no flip;
  - objgate: ALL_EQ under exactly old -> new. No codegen change in any family, including the integer sign / width and return-type
    changes and the const_cast;
  - name_gate (namegate489, new row against its new self): NO_WORSE 14. Every self row drops one FAIL;
  - pk: OK, and pk resolves each self's leaf to the new PDB symbol;
  - link: duplicates 0 -> 0, NEW_UNRESOLVED 0, 12 / 12 new names defined;
  - xrcheck: the 2 caller renames OK. The self lines are checked as the graded self instead: the new object defines the new self and not
    the old, and a prefix or full leaf matches it;
  - census: the old spellings are NONE outside the units (REFS only 00548790 / 00a36e70, both in their units);
  - new-name census: no other address has any of the 16 new selves in self_symbols.tsv, and every census hit of a new spelling is an
    UND (work/newname_census.txt).
- **Already-bound PDB spellings:** 8 of the 12 new spellings already had a table line binding them to the self, with a caller witness
  (00652fa4, 00830d80, 007c99f0, 0091c3d0, 00859ef0, 00a24520, 00bb3e80, 00b4fc40). Those callers were unresolved at HEAD and resolve
  now by their table lines. Those callers were not linked here: the link set holds the batch rows only. 2 units replace their old line
  (00408900, 00a36010); 2 have no table line at all (0063bbc0, 009f9fa0).
- **TABLE_CHANGES:** 2 replaces (GetMaxResolution `J` -> `K` @ 00408900 witness 00548790; SetMesh `PAV` -> `PBV` @ 00a36010 witness
  00a36e70). HAND: none.
- **Pilot result:** the route works on all three families with zero byte drift.
  - The blockers are not codegen: they are header-declared callers and locator flags.
  - The next waves by size: pointer -> reference (212 positions), then reference to a PDB class (154, which needs the PDB class's
    members in the row model), then enums by value (69, which need complete enums).
  - Before the next wave, add the row CompilerFlags to sr489's locator and handle the return-type ptr2ref.

## Tracker dry run (tools/trackdry489.sh u1 u2 t1 p1; batches/p1/evidence/trackdry_all.txt v trackdry_headnow.txt)
- apply_table: 0 misses in every file. Multi-target count 1 -> 1, so no new multi-target symbol. SELF_SYMBOLS applied 1 / 1 / 14.
- Against HEAD now: agree_pdb 31,255 -> 31,267 (+12), split_fixable 4,308 -> 4,300, agree_unverified 4,134 -> 4,130, T3 19,863 ->
  19,855, T1 1,680 -> 1,680.
  - The 12 targets are the 12 pilot units: 8 split_fixable -> agree_pdb and 4 agree_unverified -> agree_pdb.
  - 0x004E424B / 0x004E0D7E stay split_fixable. Their selves are now the PDB names; the held callers' stand-ins remain.
  - 0x00A0D3D0 keeps its status, but its spellings go 13 -> 4 (the t1 deletes).

## T3 debt lines to book
- CBossDef destructor caller 0x004E0D62: header port (strict flip).
- 0x004E422F (if R489-2 is no): the r3 bodiless CHeroMorphDef.
- The pilot adds none (no new class model, no header).

## Hand-back
- **Batches:**
  - batches/u1: 1 ACCEPT (004e424b);
  - batches/u2: 1 ACCEPT (004e0d7e);
  - batches/t1: 9 table deletes, no rows;
  - batches/p1: 14 ACCEPT (12 units).
  Each has RESULTS (old / new self, no `; target`), SELF_SYMBOLS, UNITS, TABLE_CHANGES, HAND_TABLE_CHANGES, head/payload.json, orig/, and
  evidence/. u1 / u2 also carry tests/ (the q2 renamed self tests).
- **Holds:** u1_hold (004e422f) and u2_hold (004e0d62), locks released.
- **Locks:** NF489 holds exactly the 16 ACCEPT rows (LOCKS.txt).
- **Overlap:** no table line or target is shared between batches; no NF488 row and no lock held by another owner.
- No header changes, so no equiv_check is needed.

## Housekeeping
- **Deviations from the precheck rule (disclosed):**
  - the clang prechecks of u1 / u2 and p1 ran before the locks were claimed, in an earlier call;
  - for 0x00A36010 (the const_cast hand edit) the new-row precheck, the lock and the vland launch were in ONE call, run in sequence (PASS
    first);
  - all 16 ACCEPT sources and the 2 renamed tests were prechecked again with the locks held at hand-back: PASS 18 / 18
    (evidence/pre_final.log).
- **One background loop:** a `while kill -0 ...` loop waiting on a finished PID was started once by mistake. It exited at once, because
  the PID was already gone.
- **The u1 / u2 ACCEPTs are conditional on R489-1.** R487-1 defined each unit as self plus caller, and here each self lands alone.
- **Task order:** task 3 (EXT) was only partly done before the pilot. 18 EXT lines are not reached, including the 5 non-call references
  of the largest family.
- p1 vland WARN lines: HEAD and new are identical (no new WARN kind). The two unit callers are in neither T3_PORT_QUEUE.tsv nor any
  pending RESERVED.tsv. No landed source or test includes any of the 16 ACCEPT sources (no Option S / funclet includers). Every shared
  header that declares a pilot member already spells the PDB signature, so no unit needs a header change.
- No git, and nothing written under /home/user/FableDecomp.
- Repo tools ran from work/rsroot / work/trk / work/rscat.
- Removal went through clean.py only. Two of my commands were refused by the permission classifier: a script with `shutil.rmtree` and one
  with `os.remove`. I rewrote both without the removal and used clean.py instead.
- No processes were killed.
