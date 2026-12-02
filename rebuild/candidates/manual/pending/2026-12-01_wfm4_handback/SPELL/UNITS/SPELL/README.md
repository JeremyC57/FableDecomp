# UNITS/SPELL (wfm4, porter WM4SPELL, round 2, 2026-12-02): header-only unit for NEW 0x005458A0 (R-WM4SPELL-2)

**No landed co-row changes.** `rows.txt` is empty, and every TSV holds only its header line. The unit is `HEADERS_SPELL.diff` against the
current repo headers: +40 / -0, every added line inside a new `#ifdef`.

Land it first (apply the diff; it changes no landed object, see below). Then land NEW `../../NEW/` (0x005458A0
NUISystem::CSpellContainer::AssignSpell) with verify_and_land. NEW was graded on these headers
(`FABLE_HDR_OVERLAY=UNITS/SPELL/HEADERS/rebuild/include`), and it needs them: on HEAD headers its test link fails (LNK2019 on both
CDeletion constructors).

If land_check refuses an empty rows.txt, apply HEADERS_SPELL.diff together with the NEW landing. Nothing else in this run dir carries
content.

| header | opt-in | what it is |
|---|---|---|
| engine/NUISystem_CDeletion.h | `FABLE_RETAIL_CDELETION_SIZE_BODIES` | The two declared constructors, defined `inline` after the class under `optimize("s", on)` ... `("", on)`. A /O2 caller may expand them; the TU's pick-any copies equal the size-TU owners 0x0042BED4 (22 B) / 0x0042CD84 (29 B). It sits after the `FABLE_STATIC_ASSERT` line, so no `__LINE__` moves. `#error` without FABLE_RETAIL_CDELETION, or with _INLINE / _BODIES. Fidelity: scaffolding |
| stlport/fable_containers.h | `FABLE_RETAIL_STLP_LIST_BASE_DTOR_NUISYSTEM_CCOMPONENT_SPEED_BODY` | The per-type explicit specialization `_List_base<NUISystem::CComponent*>::~_List_base`: the default body token for token. It is placed after bitset's per-type specializations, below the header's last `abort()`, because tests that `#define abort() fixtureAbort(__LINE__)` would otherwise see a moved line (the first placement, right after the class, gave 2 test DIFFs). An explicit specialization takes the optimize mode at its own point (/O2), not the end-of-TU mode a row's trailing `optimize("s", on)` sets. `#error` with any class variant whose ~_List_base is not the default inline body. Fidelity: scaffolding |

These replace the row-text CDeletion constructor bodies and the row-local `~_List_base` specialization of the round-1 row, which the
ruling's header usage rule forbids. The NEW object is 49 / 49 symbols RAW_EQUAL to the round-1 object (probe k1 / k3 against c0;
`../../NEW/evidence/probes`).

## Includer closure (evidence/header/)
- **Census.** No landed source, test, header or build_candidates CompilerFlags entry names either macro (0 / 0). So no includer's
  preprocessed text can change.
- **equiv_check**, repo headers against these:
  - **Full run.** The whole text closure of both headers (hclosure.py, conditions ignored, a superset): 21,767 rows, each source and
    test. Result on the final placement: **0 DIFF** (`equiv_full_new.tsv`). The first placement gave 2 test DIFFs (`round1_equiv_full_new.tsv`).
  - **Planted control.** One unguarded typedef in each header, on 1,162 rows: all 633 of the CDeletion.h closure plus every 40th row of
    the rest. Result: 906 rows DIFF. The 256 that read equal reach these headers only through untaken `#if` includes (for example
    0x00401660 via engine/CAFile.h `#ifdef FABLE_RETAIL_CAFILE`). Expectations were written first (`EXPECT.txt`).
- **hdrcheck.py.** Every macro of the repo copies reads `=same`: CDeletion.h 5, fable_containers.h 242. No LOSES_OPTINS.
- **objeq sample** (`objeq.txt`). Each row's HEAD source is compiled twice by vland recheck and compared per external symbol: once with
  exact copies of the repo headers, once with these, both in overlay trees of equal path length.
  - Rows: 0x00545B10, 0x00627BE0, 0x00628000, 0x005A887D and 0x00626E40, which carry the same bodies in row text or emit the same copy,
    plus 6 picked from the closure.
  - Result: 11 / 11 objects RAW_EQUAL.
  - An overlay at a path of another length moves VC7.1's `$L` label numbers in switch rows even for the unchanged repo header, so
    equal path lengths are required (NOTES.md).

## Gates that a header-only unit has
- vland of the rows in the sample, HEAD and unit headers: equal objects.
- Tables: no line changes. Tracker: the unit stage moves nothing (no source, table or catalog input changes).
  NEW's stage is in `../../NEW/GATES.md`.
- T3: no T3_PORT_QUEUE line names the two headers' rows.
- Locks: none taken (no landed row edited).
