# WM4EAX unit run EAX (round 3; 3 rows, two units): binder port 0x00C4E2F0 + its funclet 0x012160C0, and 0x00C52840

Configuration B, coordinator ruling R-WM4EAX-1 (2026-12-02): 0x00C52840 lands in this run. The NEW row 0x00C604E0 (../../NEW) lands
with verify_and_land **straight after** this run. This run is what clears the NEW row's name_gate split. Between the two landings
0x00C604E0 reads agree_unverified, and its DESCRIPTIVE line travels with NEW.

Before any strict stage, apply relabel.tsv. It relabels 0x00C4E2F0 and 0x00C52840 only. Do **not** add a 0x00C51A20 line: the round-3
probe shows it turns landed 0x00C51EB0 strict RELOC_IDENTITY (../../GATES.md, evidence/relabel_probe_00c51a20). land_scripted's
recheck is non-strict. There are no header changes (no HEADERS/), and no hash-keyed list names a unit address. Locks: WM4EAX on
00c4e2f0, 012160c0 and 00c52840, released at hand-back.

**Round 3 vs round 2.** Round 2 had moved 0x00C52840 out to a HELD folder (configuration A); the ruling reverses that. Its rows/,
tests/, orig/ and its RESULTS (ACCEPT), UNITS, SELF_SYMBOLS, relabel, CATALOG, DESCRIPTIVE and 4 TABLE_CHANGES lines are back here.
head/payload.json is a fresh recheck.py payload of all 3 rows. EXPECTED_MOVES_AFTER_NEW.tsv is withdrawn: the ruling asks for the two
per-stage files only.

**The funclet is a run row**, as in NF404 b5 (batches/2026-11-24_landing_nf404_b5: 0x01216360 and its siblings, RESULTS `(parent)` form).
- Its unit is its parent's, so land_scripted treats it as a binder (`unit[a] != a`) and checks only its grade.
- A lander simulation (`V.obj_text` on the final object) reads `?CreateEAXListener@CCodaEAX@@AAEHXZ`.
- Being in the run lets the lander copy its new test from tests/. Its SELF_SYMBOLS line has the NF404 form: the parent symbol, with leaf_given `Unwind@012160c0`.
- It keeps a DESCRIPTIVE line with the parent symbol, in the form of the NF498 SDK funclet lines (0x01216180..0x01216368, R498-6).
  Those read agree_std at HEAD through RP-1. With 0x00C52840 in the run the parent closes, so this funclet also reads agree_std.

**Tracker, by stage** (evidence/tracker/moves.txt; expectations written first, in EXPECTED_round3_written_at.txt):

| file | stage | moves |
|---|---|---|
| EXPECTED_MOVES.tsv | HEAD -> UNITS/EAX; land_check post after land_all | 00c4e2f0 split_unknown -> agree_descriptive; 012160c0 standin -> agree_std; 00c604e0 standin -> agree_unverified |
| ../../NEW/EXPECTED_MOVES.tsv | UNITS -> UNITS + NEW | 00c604e0 agree_unverified -> agree_descriptive |

- 00c52840 does not move. It stays split_unknown at 2 -> 2 spellings: the self against binder 0x00C3DF10's `?Resize@CIndexBuffer_00c3df10@@QAEJXZ` (DEBT, F-WM4EAX-2).
- 00c51a20 stays split_unknown at 3 spellings: `Apply@AudioEnvironment` is replaced by `ProcessChanges@CCodaEAX`.
- 00c3c360 goes from 20 to 19 spellings.
- No stage has a new or wider split.

## Unit 00c4e2f0 = {0x00C4E2F0, 0x012160C0}
- 0x00C4E2F0: the row-local `CBankFile_00c4e2f0` / `CProgress_00c4e2f0` stand-ins become `int CCodaEAX::CreateEAXListener()` on
  engine/CCodaEAX.h and engine/CEAXListener.h. The opt-ins `FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS` and `FABLE_RETAIL_CEAXLISTENER_CREATE_PASS30` are both
  already in the headers. The body is `m_pEAXListener = new CEAXListener(EAX1); return 0;`.
  - Leaf: 91 bytes, RAW_EQUAL to HEAD. Two relocations are respelled:
    - `??2CProgress_00c4e2f0` -> `_CodaMalloc` (the CCodaObjectBase inline forwarder);
    - `??0CProgress_00c4e2f0@@QAE@J@Z` -> `??0CEAXListener@@QAE@W4EAXVERSION@@@Z` (the NEW row's self).
  - The object gains two 5-byte pick-any copies: `??2CCodaObjectBase` (NOADDR, n/n) and `??3CCodaObjectBase` (EQ at 0x00C33100).
- 0x012160C0, the EH funclet, includes the parent's file.
  - The source change is comment-only: the parent's name and the test line.
  - Its `.text$x` bytes equal HEAD's. The call is respelled `??3CProgress_00c4e2f0` -> `??3CCodaObjectBase@@SAXPAX@Z`; retail 0x00C33100 is
    `jmp CodaFree`, the same 5 bytes the new object emits.
  - Funclet relocations are not table-derived.
  - New test: it links the row object itself and drives the throwing-constructor path. CodaFree gets the block once, the exception
    reaches the caller and the member is untouched; then the test runs the normal path.
- Tests: the HEAD tests of both rows were stand-ins that never called the row, so both are replaced.
  - 00c4e2f0: the row is pasted verbatim, with stub CodaMalloc / CodaFree and a stub ctor. It checks the 0x4f0 size, EAX1, the store,
    return 0 and the null-allocation path.
  - Mutations `EAX1` -> `EAX4` and dropping the store both FAIL.
- vland, round 3 at the current HEAD (after the wfr3-C08 landing; evidence/grades/r3_c3*.txt):
  - non-strict: HEAD RM PASS -> new RM PASS, both rows;
  - strict, with the relabel shadow: HEAD LEAF_MISMATCH -> new **RM PASS**; the funclet is RM PASS -> RM PASS;
  - still RM PASS once NEW's catalog line exists (r3_c3pn_st.txt).
- name_gate (configuration B; evidence/name_gate/r3/r3B_00c4e2f0.txt): HEAD FAIL (6) -> **PASS**. The self split closes, because binder
  0x00C52840 now binds the same SDK spelling.

## Unit 00c52840 = {0x00C52840} (ruling R-WM4EAX-1)
- The row-local `N00c52840::AudioEnvironment` / `ReverbProperties` stand-ins become `int CCodaEAX::Create()` on engine/CCodaEAX.h
  (which brings `CENVIRONMENT` from engine/CodaEnvironment.h) and engine/CEAXListener.h, with the existing opt-ins
  `FABLE_RETAIL_CCODAEAX_SOURCE_BINDERS` / `FABLE_RETAIL_CCODAEAX_SOURCE_PROPERTY`. The body has:
  - a local `CENVIRONMENT env` with 27 member stores, then `m_EnvState = env`;
  - `CreateEAXListener()`;
  - the slot-0 `EAXREVERB_ROOM` -10000 set through the listener;
  - `ProcessChanges(lpChanges, 0)`.
- Leaf: 311 bytes, RAW_EQUAL to HEAD, with the 3 relocations at the same offsets. Two are respelled:
  - `?Probe@AudioEnvironment@N00c52840@@QAEHXZ` -> `?CreateEAXListener@CCodaEAX@@AAEHXZ` (0x00C4E2F0, the binder above);
  - `?Apply@AudioEnvironment@N00c52840@@...` -> `?ProcessChanges@CCodaEAX@@AAEXPAU_CHANGES@@PAUEAXSOURCE_tag@@@Z` (0x00C51A20; the queued SDK respell, NAME_FIXES_QUEUE land1120nf165).
  - The 0x00C68F90 call keeps HEAD's landed spelling `?SetEffectProperty_00c68f90@CEAXListener@@QAEJKKPBXKPAPAU_CHANGES@@@Z`. That is
    what the ruling allows: its respell to `EAX4FXSlot` is queued (land1120nf165), and it is DEBT for F-WM4EAX-1.
- vland: non-strict RM PASS -> RM PASS; strict HEAD LEAF_MISMATCH -> RELOC_IDENTITY. The only cause is 0x00C51A20's catalog label
  `CEAXManager::QueueCommit` (DEBT). `.drectve` is equal.
- name_gate: HEAD FAIL (6) -> FAIL (3), and all three are pre-existing (../../GATES.md, line by line).
- Test: the row is pasted, with three instrumented callees, and the order is logged. Mutations c1, c3 and c4 FAIL (evidence/mutations_r3_00c52840.txt).

## Files
- rows.txt, rows/, orig/ (HEAD sources and tests), tests/;
- head/payload.json (a fresh round-3 recheck of the 3 rows);
- RESULTS.tsv (3 ACCEPT), UNITS.tsv, SELF_SYMBOLS.tsv;
- TABLE_CHANGES.tsv: 4 deletes and 3 adds. `apply_table --dry`: misses 0, multi-target 21 -> 21;
- HAND_TABLE_CHANGES.tsv (none);
- EXPECTED_MOVES.tsv;
- relabel.tsv (00c4e2f0, 00c52840), CATALOG.tsv, DESCRIPTIVE.tsv (00c4e2f0, 012160c0, 00c52840), T3_PULL.tsv, evidence/
  (evidence/u00c52840_round1 holds the round-1 00c52840 evidence; evidence/*/superseded holds configuration-A material).

Gate summary: ../../GATES.md. Bookkeeping at landing: the coordinator closes the wfm2 hold of 00c604e0 in
`rebuild/candidates/manual/pending/2026-11-29_research/HOLDS.tsv` (line 322 at 02:46Z; match by content) once NEW lands.
