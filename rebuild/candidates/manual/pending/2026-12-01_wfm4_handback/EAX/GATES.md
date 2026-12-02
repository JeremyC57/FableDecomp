# wfm4 EAX gates (WM4EAX round 3, 2026-12-02; no landing marker during any counted grade)

## What lands (configuration B, coordinator ruling R-WM4EAX-1)
- UNITS/EAX, one run dir with two units:
  - unit 00c4e2f0 = {0x00C4E2F0, funclet 0x012160C0};
  - unit 00c52840 = {0x00C52840}.
- Then NEW 0x00C604E0 with verify_and_land, straight after UNITS/EAX.
- Round 2 had moved 0x00C52840 out to HELD/ (configuration A). That is undone: the ruling says it lands here. The round-2 HELD folder
  is kept only as work/superseded/HELD_round2.

## Round 3 changes (verifier verify_1 + COORDINATOR_RULING.md)
| Item | Fix in round 3 |
|---|---|
| block 00c52840: RESULTS ACCEPT v VERDICTS held | Ruling R-WM4EAX-1: it lands. VERDICTS now says ready (R-WM4EAX-1), consistent with RESULTS ACCEPT. Its rows, tests, orig and table lines are back in UNITS/EAX; head/payload.json is a fresh 3-row recheck.py payload. |
| ruling condition 2: DEBT | DEBT.tsv has the kept `_00c68f90` callee spelling (queued respell, NAME_FIXES_QUEUE land1120nf165), the strict RELOC_IDENTITY cause (0x00C51A20 label), the self split v binder 0x00C3DF10, and the 0x00C51A20 3-spelling split. The 0x00C51A20 relabel was probed and rejected (below). |
| fix + ruling condition 3: EXPECTED_MOVES per stage | UNITS/EAX/EXPECTED_MOVES.tsv = H -> UNITS; NEW/EXPECTED_MOVES.tsv = UNITS -> UNITS + NEW. Both were measured in configuration B after the expectations were written. EXPECTED_MOVES_AFTER_NEW.tsv is withdrawn (work/superseded). |
| fix + ruling condition 4: name_gate per configuration | Configuration B is the landed one: 0x00C4E2F0 PASS, 0x00C604E0 PASS, 0x00C52840 FAIL (3), all three pre-existing (table below). |
| funclet DESCRIPTIVE line | Kept, in the NF498 SDK funclet form. Those funclets (0x01216180, 0x01216360) read agree_std at HEAD with their lines, through RP-1. 012160c0 does the same: standin -> agree_std. |
| notes | HOLDS.tsv close: the coordinator does it (ruling condition 5). T3 line refreshed by content. The 012160c0 / 0x00C33100 note is in DEBT and F-WM4EAX-3. |

## Re-taken in round 3 at the current HEAD (after the wfr3-C08 landing; tables 02:43:54; graded 02:49:23-02:50:52Z)
Staleness check: all 3 unit HEAD sources and tests equal UNITS/EAX/orig. The 5 headers used are unchanged (11-17 .. 11-28), and so is
auto-re-candidates.tsv (02:01). Two wfr3 landings ran during this round:
- C07 (marker 02:39:46Z) changed reloc_bindings / self_symbols and 3 rows unrelated to EAX. A first tracker pass overlapped its marker and does not count.
- C08 changed the tables again at 02:43:54Z, just after a full post-C07 pass.

Every grade below was taken again after C08, and every result equals the post-C07 pass.

| gate | NEW 0x00C604E0 | 0x00C4E2F0 | 0x012160C0 (funclet) | 0x00C52840 |
|---|---|---|---|---|
| vland non-strict | RM PASS | HEAD RM PASS -> new RM PASS | RM PASS -> RM PASS (new test) | HEAD RM PASS -> new RM PASS |
| vland strict (relabel shadow) | RM PASS (repo and unit shadow) | HEAD LEAF_MISMATCH -> **RM PASS** | RM PASS -> RM PASS | HEAD LEAF_MISMATCH -> RELOC_IDENTITY (DEBT: 0x00C51A20 label) |
| strict after NEW lands (shadow + 00c604e0 catalog line) | - | RM PASS | RM PASS | RELOC_IDENTITY (same cause) |
| leaf HEAD v new | - | 91 bytes raw EQUAL, 6 relocs same offsets / types | `.text$x` equal | 311 bytes raw EQUAL, 3 relocs same offsets / types |
| `.drectve` | - | EQUAL | EQUAL | EQUAL |
| name_gate | repo FAIL (1) (the blocker) -> configuration B **PASS** (DESC self, 3 GUID DEBT) | HEAD FAIL (6) -> **PASS** | cannot grade a funclet (DIFFER 91v11); its name is the parent's | HEAD FAIL (6) -> **FAIL (3)**, all pre-existing |
| tracker, H -> UNITS | standin -> agree_unverified | split_unknown -> **agree_descriptive** (split closed) | standin -> agree_std (RP-1) | split_unknown 2 -> 2 (no move) |
| tracker, UNITS -> +NEW | agree_unverified -> agree_descriptive | - | - | - |
| `apply_table --dry` (7 lines) | - | {'delete': 4, 'add': 3} misses 0; multi-target 21 -> 21, new [] | | |
| pk_all `--leaf` | 0 NEQ | 0 NEQ (EQ `??3CCodaObjectBase` 0x00C33100) | EQ / NOADDR | no copies (header line only), 0 NEQ |
| purity | genuine | genuine | genuine | genuine (all 8 sources and tests; no `__asm` / `naked` / `_emit` / `volatile`) |
| test | PASS | PASS | PASS (links the row object) | PASS; mutations c1 (lRoom), c3 (ProcessChanges(0,0)), c4 (Error >= 0) all FAIL |

Files:
- UNITS/EAX/evidence/grades/r3_c3{h,f}_{ns,st}.txt, r3_c3pn_st.txt, r3_leafcmp.txt;
- UNITS/EAX/evidence/name_gate/r3/;
- UNITS/EAX/evidence/tracker/moves.txt, with its expectation in EXPECTED_round3_written_at.txt;
- UNITS/EAX/evidence/relabel_probe_00c51a20/;
- UNITS/EAX/evidence/mutations_r3_00c52840.txt, pk_r3_00c52840.tsv, purity_r3.txt, census_r3.txt, t3_grep_r3.txt;
- NEW/evidence/final_grades.txt and NEW/evidence/name_gate/r3*_00c604e0.txt.

The 00c52840 mutations and purity ran at 02:36Z, before C07. Their inputs (sources, tests, headers) did not change, and neither does a test read the tables.

### name_gate in configuration B, line by line
Configuration B is HEAD tables plus all 7 UNITS/EAX TABLE_CHANGES (apply_table.py run on a copy of the post-C08 table, name_gate `TBL`), the relabel shadow (`RIROOT`), and the UNITS + NEW DESCRIPTIVE lines.
- **0x00C4E2F0: PASS.**
  - DEBT `__except_list`.
  - DEBT `_CodaMalloc` at the already-split 0x00C3C360.
  - DESC self.
  - DESC 0x00C604E0 `??0CEAXListener@@QAE@W4EAXVERSION@@@Z`, with NEW's DESCRIPTIVE line present.
  - At the UNITS stage alone (unit DESCRIPTIVE only, evidence/name_gate/r3/r3U_00c4e2f0.txt) it is still **PASS**, and that line reads DEBT
    `agree_unverified` until NEW lands.
  - HEAD was FAIL (6): the self split, the `??2CProgress` split and its RELOC_NAME, the `??0CProgress` stand-in, and 2 LOCAL_CLASS.
- **0x00C52840: FAIL (3).** HEAD FAIL (6) had the same three, plus the `Probe` RELOC_NAME and 2 LOCAL_CLASS (`AudioEnvironment`, `ReverbProperties`). So the port removes three FAILs and adds none:
  1. FAIL self split_unknown `?Create@CCodaEAX@@QAEHXZ` v `?Resize@CIndexBuffer_00c3df10@@QAEJXZ`. Binder 0x00C3DF10 opened it. HEAD had the same split with the same count (2: `?InitialiseReverb@AudioEnvironment@N00c52840` v the same Resize). DEBT, F-WM4EAX-2.
  2. FAIL 0x00C68F90 standin `?SetEffectProperty_00c68f90@CEAXListener@@...`. This is HEAD's landed spelling, kept under ruling R-WM4EAX-1. The respell is queued (NAME_FIXES_QUEUE land1120nf165 `?EAX4FXSlot@CEAXListener@@QAEHKKPAXKPAPAU_CHANGES@@@Z`). DEBT, F-WM4EAX-1.
  3. FAIL RELOC_NAME `?ProcessChanges@CCodaEAX@@...` -> 0x00C51A20 labelled `CEAXManager::QueueCommit`. HEAD had the same failure with `Apply@AudioEnvironment`. `?ProcessChanges@CCodaEAX` is the queued SDK respell of 0x00C51A20 (land1120nf165). DEBT, F-WM4EAX-1.
  - Also: DESC 0x00C4E2F0 (the binder now binds the SDK self), and DEBT 0x00C51A20 split_unknown with 3 -> 3 spellings.
- **0x00C604E0: PASS** (see NEW/GATES.md).

### Probe: a relabel.tsv line for 0x00C51A20 (ruling condition 2)
Strict grades of {new 0x00C52840, HEAD 0x00C51A20, 0x00C51EB0, 0x00C51F00}, without and with `00c51a20 CCodaEAX ProcessChanges`, at the post-C07 HEAD:
| row | control (unit relabel only) | with the 0x00C51A20 line |
|---|---|---|
| 0x00C52840 (new) | RELOC_IDENTITY (RELOC_NAME -> 'CEAXManager::QueueCommit') | RM PASS |
| 0x00C51A20 (landed self `?QueueCommit@CEAXManager@@QAEXPAU_CHANGES@@PAUCEAXVoice@@@Z`) | RM PASS | RM PASS + WARN STANDIN_LEAF (catalog names another function) |
| 0x00C51EB0 (landed binder, `?QueueCommit@CEAXManager` -> 0x00C51A20) | RM PASS | **RELOC_IDENTITY** (RELOC_NAME -> 'CCodaEAX::ProcessChanges') |
| 0x00C51F00 | HEADER_POLICY (pre-existing) | HEADER_POLICY (same) |

The line clears this row only by moving the identity break onto landed 0x00C51EB0, so it is **not added**. DEBT.tsv books the cause;
F-WM4EAX-1 relabels 0x00C51A20 together with its self and binders.

## Not re-taken in round 3 (inputs byte-identical; the verifier re-took them after wfn4-N2)
| gate | result |
|---|---|
| link census | The expectation was written first (link/EXPECT.txt). Sets A and B already hold the 00c52840 object (HEAD in A, new in B). Results: X -> A: 0 added; A -> B: 0 added; the planted control B -> C (+ the funclet object): exactly +1, `?CreateEAXListener`. The 4 rows that name CCodaObjectBase and changed since (wfn4-N2) include the engine headers, so their copies are pick-any. |
| tests / mutations of 0x00C4E2F0, the funclet and NEW | 0x00C4E2F0: EAX1->EAX4 and dropping the store both FAIL. NEW: slot2 lLock and m_dwFlags both FAIL. Funclet: the control parent built without /EH reads FAIL unwind. |
| laymove (UNITS/EAX/evidence/layout) | All 7 lines are SAME_OFFSET. 0x00C4E2F0: m_pEAXListener +0xE4, sizeof CEAXListener 0x4F0. 0x00C52840: N00c52840::AudioEnvironment Current -> CCodaEAX::m_EnvState +8; Properties -> m_pEAXListener +0xE4; ReverbProperties sizeof 108 -> _CENVIRONMENT sizeof 108; P16 -> fSize +64; P26 -> iAirAbsorptionHF +104 |

## Table, census, T3, claims
- TABLE_CHANGES has 4 deletes and 3 adds; they re-derive from the round-3 leaf pairs (r3_leafcmp.txt renames).
- The `_CodaMalloc -> 0x00C3C360` pair is already in the table, under witness 0x00C42DD0.
- `SetEffectProperty_00c68f90 -> 0x00C68F90` is unchanged, under witness 0x00C52980.
- Old-spelling census at HEAD (census_r3.txt): `CProgress_00c4e2f0`, `CBankFile_00c4e2f0`, `N00c52840` and `AudioEnvironment` appear only in the unit's own sources and tests, and their 4 table lines are exactly the 4 deletes.
- T3: no T3_PORT_QUEUE line names a unit row, the NEW row or a relocation target (t3_grep_r3.txt). The nf404 line on 0x00C3C830 (a pick-any copy address) is in T3_PULL, matched by content.
- Claims: locks WM4EAX on 00c4e2f0, 012160c0 and 00c52840 are held during the round and released at hand-back. No other owner holds a unit address or 0x00C51A20 / 0x00C51EB0 / 0x00C51F00 / 0x00C68F90 / 0x00C3DF10.
