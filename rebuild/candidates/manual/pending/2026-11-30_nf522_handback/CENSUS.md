# NF522 item 1: T1 census finish (no compile; HEAD text + demangled names)

Tools (all read only, run from the repo root): `tools/full522.py` (restores the pool's 160-char-cut binder spellings from
reloc_bindings.tsv), `tools/cen522a.py` (llvm-undname on both sides, per-component compare), `tools/scr522.py` (HEAD screen),
`tools/sum522.py` (counts), `tools/merge522.py` (T1_STATUS.tsv). Evidence: `evidence/CEN_A.tsv` (per line, demangled both sides),
`evidence/SCREEN522.tsv`, `evidence/census_a_counts.tsv`, `evidence/census_bcd.txt`, `evidence/NEEDS_PORT_BY_HEADER.tsv`.
T1_STATUS.tsv = NF521's columns (binder_spelling restored in full) + census522 / flags522 / thdr522 / inc522 / member522 / local522 /
t3b522 / stale522 / screen522.

## A pool defect found first: 76 binder spellings were cut at 160 characters
- The pool's binder_spelling column is cut at 160 characters (76 lines). full522 restores all 76 from reloc_bindings.tsv, keyed on
  (target, binder) by prefix. Each match is unique; 0 failed. No target_self_pdb is cut.
- **42 of the 76 restored spellings are equal to the target's PDB spelling, character for character.** The binder already binds the PDB
  name, so these pool lines are artifacts of the cut, not respells. They are `screen522 = already_pdb`: 14 template-scope, 18 unparsed,
  10 types lines.

## (a) The 918 lines not yet tested (llvm-undname compare)
"qual" = access / virtual / static / this-const only. "neutral" = only types differ, and every difference is in the code-neutral set:
`*`<->`&`, pointee const, long<->int, the struct/class keyword, enum<->int. "risky" = also signedness, char<->signed char, or
void*<->T*.

| NF521 shape | n | already_pdb | qual-only | neutral (+qual/+rename) | risky | name only | types | scope | C name |
|---|---|---|---|---|---|---|---|---|---|
| template_scope | 460 | 14 | 0 | 7 (3 + 4 +qual) | 0 | 0 | 7 | 432 | 0 |
| unparsed | 197 | 18 | 1 (+rename) | 9 (1 + 7 +rename + 1 +qual+rename) | 1 | 13 | 63 | 46 | 46 |
| sig types (sig_only:types 191 + name+sig:types 70) | 261 | 10 | 0 | 64 (39 + 16 +qual + 9 +rename/+qual) | 16 | 0 | 171 | 0 | 0 |
| **total** | **918** | **42** | **1** | **80** | **17** | **13** | **241** | **478** | **46** |

- "C name" (46): the binder is an extern-C stand-in such as `@sub_A_00739030@4` or `_helper_9f9020`, and the target is a C++ member.
  Moving it onto a class is a port, not a rename.
- unparsed name-only (13): template instantiation <-> plain overload (`??$sort_heap@...` <-> `?sort_heap@std@@`, `??$IS_THING_ALIVE` <->
  `?IS_THING_ALIVE`), and one `?ScalarDeletingDestructor` <-> `??_G` (line 1025). None of them is a plain rename. The source must
  declare a template specialization, or reach `??_G` through a delete expression.
- Flags on the 80 neutral lines (a line can carry several): ptrref 51, tagkw 53, const 33, enum 25, long 23. A neutral line needs the target's types to be
  declared in the row: an enum, a class (which needs a header if one exists), or a reference. Each is a source edit that should leave
  the object unchanged, so only the object test (R521-1) settles it.

## (b) The 284 standin_alias lines (R521-1)
- 72 have no engine header for the real class. 156 have one that the row does not include. **56 lines (42 binders) are in rows that
  already include the real class's header** (51 direct, 5 through another engine header).
- Of those 56: **0 headers declare the member unconditionally.** 37 declare it only under an opt-in macro that the row does not define
  yet (for example FABLE_RETAIL_CFADEINFADEOUTBASE_DECLS for lines 27 and 28). In 19 the member name was not found in the class at all
  (text search inside `class <Name>`).
- Caveat: member522 matches the member NAME inside `class <Name>`, not the signature. Line 563 reads `decl` (included, declared),
  yet the binder emits the QAE spelling. The parser also cannot see `template<...> class` headers or inherited members, so the 19
  not-found lines are candidates for the header lane, not proven lacks.
- So R521-1, read strictly ("the header already declares the member"), allows 0 of the 56 as they stand. With "an existing opt-in the
  row may define" it allows up to 37. The per-line list is in evidence/census_bcd.txt.

## (c) needs_port, grouped by engine header
needs_port means the target class has engine/<Class>.h, the binder row does not include it (directly or through another header), and
the row has a local class/struct model of the target or binder class. Over the whole pool, before the hold screen: **955 lines under
361 headers**. After the screen order below, 696 lines are needs_port. 205 of the headers have one binder. The top 11 by binders
(lines / binders / targets):

| header | lines | binders | targets |
|---|---|---|---|
| CCountedPointer.h | 31 | 28 | 26 |
| CThing.h | 23 | 21 | 15 |
| CMessageEventManager.h | 19 | 19 | 10 |
| CThingSearchTools.h | 19 | 18 | 17 |
| CPersistTraits.h | 18 | 17 | 18 |
| CAIStateGroupBase.h | 18 | 15 | 10 |
| CTCCreatureModeManager.h | 16 | 14 | 5 |
| CThingCreatureBase.h | 13 | 13 | 10 |
| NGraphicAppearance_CTCGraphicAppearance.h | 13 | 13 | 10 |
| NInventory_CTCInventoryBase.h | 13 | 13 | 9 |
| CTCVillage.h | 16 | 11 | 16 |

The full sorted list is evidence/NEEDS_PORT_BY_HEADER.tsv.

## (d) Hold and stale screen, whole pool
- T3 columns 2/3 name the binder: **440 lines, 332 binders** (NF521 found 36 among its shape candidates; the pool generator never
  screened this). T3 names only the target: 1,328 lines (informational; the binder row is not reserved).
- **Stale: 9** (26, 39, 142, 373, 479, 531, 603, 1550, 1551). Stale means the binder identifier is absent from the binder's HEAD
  source with comments stripped. The control passes: line 39 (NF520 A1 replaced `?Cleanup_00443d70@T`) is caught, and it is the one
  line whose (binder spelling, target, binder) table line is gone. 479 and 531 are ctors, which may be implicit, so they are unproven.
  603 is also T3-held. No line lacks a binder source.
- already_pdb (the cut artifact): 42.
- Locks held by others on pool binders: 0. Open claim lines naming a binder or target (address grep of COORDINATION_CLAIMS, every
  address checked): 15 addresses.
  - 9 have a later `done` or `released` line.
  - 0x006542A4 is the live HP28 claim (HP27 stay-off line 1756, held).
  - 0x005BFF07 and 0x0099B4D0 have only old `claimed` lines (NF219 / NF222, 2026-11-21/22), never closed. Treat them as held until
    the coordinator closes them.
  - The other 3 are claimed then released.
- screen522 (precedence held_nf523 > held_hp27 > already_pdb > held_t3 > stale > needs_port > hdr_unincluded > shape): held_nf523 1 (line 38), held_hp27 1 (line 1756), already_pdb 42, held_t3 437, stale 8,
  needs_port 696, hdr_unincluded 97, other 617, and the shape lines:
  - **shape_template_or_G 11** (228 579 632 778 901 902 1025 1027 1128 1421 1422): local re-implementations of std algorithms
    (`__sort_heap`, local pair structs), template instantiation <-> plain overload, and one `??_G`. Not renames.
  - **tryable_shape 13** (202 313 517 549 563 765 907 1328 1642 1789 1826 1830 1866). Of these, 202 and 549 need an enum declared
    (no header), and 1826 and 1830 change void* to CBaseObject* (a cast may adjust the pointer). That leaves 9 for item 2.

## What this ranks
- A rename-only T1 round has at most 9 shape lines plus 37 opt-in lines. Most of the pool (696 needs_port + 437 held) is port
  work by header. CCountedPointer / CThing / CMessageEventManager / CThingSearchTools / CPersistTraits would each be a port recipe
  worth 17 to 28 binders.
- The pool should be regenerated: restore the 160-char cut (and drop the 42 already_pdb lines), screen T3 columns 2/3, and drop stale
  lines.
