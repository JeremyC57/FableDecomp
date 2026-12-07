# Agent DEF45 (2026-12-07): the def lane after DEF44 (worktree wt_DEF45)

## Status
Five runs in `runs/`, land_scripted format, **11 rows**:
- 9 are ports or respells that pass strict headers + strict leaf.
- 2 are narrow ports (0x005CDCCB, 0x005CD074) that fail strict headers exactly as at HEAD.

All grade RELOCATION_MATCH / MATCH with the test PASS. Stock `land_check pre` on each stops only at the coordinator's DEF45 claim line, and
`lcrest` (the rest of pre) PASSes on all five; sd's lcrest ran with `REL=nf303,nf334` (its T3 pull simulated). No header changed.

| run | rows | what | state |
|---|---|---|---|
| sv | 6 | CTCInventoryStats OnItemSelected / Copy / OpenInventory (ports), FrameUpdate / ConstructScreen (narrow ports), NHeroInformationScreens::CBase::Copy 0x0066E7A6 (respell) | READY |
| sd | 2 | ~CTCInventoryStats 0x005CD2FE (full port, vtmi GATE2 OK; nf303 709 + nf334 pulled) and 0x004518E1 ~_Rb_tree<unsigned long,long> (respell) | READY after sv, **pending R45-1 / R45-2 / R45-4** |
| ic | 1 | CTCInventory::Copy 0x00583A6D (port): deletes one of the two stale `?Copy@CTCInventoryBase@@` lines | READY |
| mc | 1 | vector<CCategory>::_M_clear 0x005C2C42 (port): deletes `?AutoTinyFinishRead_005c2a8e@@` | READY |
| al | 1 | allocator<CItem>::allocate 0x005C0436 (respell) | READY |

## Landing order
1. **sv**, then **sd** (only if R45-1 accepts). sd's vtmi needs sv's five slot selves. To land sd:
   - pull the two T3 lines in `runs/sd/T3_PULL.tsv` (no header line; repo lines 709 and 2454, each present once, by content);
   - run pre, TABLE_CHANGES (3 deletes, 1 add), then relabel;
   - re-run stock vtmi on 0x005CD2FE's object after the tables (F45-1).
2. **ic**, **mc**, **al**: independent of each other and of sv / sd. mc has a new test in `runs/mc/tests/`.

## Moves
`runs/EXPECTED_MOVES_ALL.tsv`: 10 net moves (`runs/EXPECTED_MOVES_ALL_without_sd.tsv`: the 8 if sd is held). `trkrun all sv sd ic mc al` gives exactly these (`runs/TRACKER_MOVES_ALL.txt`). Per-run trackers
(sv alone; sv then sd; ic; mc; al; `runs/tracker_per_run/`) add up to the same set: sv 6, sd 2, ic 1, mc 1, al 0.
- agree_pdb +7: 0x005CCF86, 0x005CD074, 0x005CDC1C, 0x005CDCCB, 0x005D8797, 0x00583A6D, 0x005C00A0.
- agree_std +1: 0x005C2A8E.
- split_fixable +2: 0x0066E7A6, 0x01254ADC. Both keep one made-up binder each (NAME_FIXES).
- Rows with no move:
  - 0x004518E1 / 0x005C2C42 / 0x005C0436 stay split_unknown: other made-up binders remain (NAME_FIXES).
  - 0x005CD2FE was already agree_pdb.

## Recipe / findings
- **CTCInventoryStats on the shared header.** Use the ~CTCInventoryBase 0x005C00A0 complete-method macro set plus
  `FABLE_RETAIL_CTCINVENTORYBASE_GETPDEF_INLINE`; without it, `_PDEF` redeclares GetPDef.
  - **The destructor** also needs `NHeroInformationScreens_CBase.h _PASS22_DTOR`.
  - **Copy** also needs `ORIGINAL_MEMBERS_PASS22`, which declares CBase::Copy(const CBase&).
  - The class header itself needs no change.
- **A destructor that emits its own `??_G`:** under /O2 the `??_G` inlines a small destructor. Retail's separate `??_G` (0x005D88FA) calls it
  out of line, and `optimize("s")` reproduces that (28 bytes, EQ). Check the `??_G` length before choosing /O2 for a destructor row.
- **Null-checked base adjust in Copy:** convert to the secondary base through a pointer *inside* the branch. A conversion before the branch
  hoists the argument load above `mov ebx,ecx`.
- **C2DBoxF corners:** include engine/C2DVector.h before engine/C2DBoxF.h. Otherwise cl fails with C2511 at C2DBoxF.h:169 (the elaborated
  `class C2DVector` in the in-class declaration), and clang -fsyntax-only does not catch it.
- **vector operator=:** engine/CTCInventory.h's complete class needs `FABLE_RETAIL_STLP_VECTOR_ASSIGN`. Without it the copy is three `movsd`.
- **Narrow port to a virtual:** a row-local class with a `_pad00[4]` first word can take a `virtual` declaration in place of the pad. The
  leaf and every copy stay identical. 0x005CDCCB and 0x005CD074 keep their row-local models; their full ports (CTCEntityEvents.h has several
  CEventBase variants; CManager.h) are open.
- **0x0066E7A6** (`ret 4`) is NHeroInformationScreens::CBase::Copy: retail's only two references are the Stats and Abilities Copy calls on
  the +0x130 subobject.
- **R41-1 finding (R45-1):** map<unsigned long,long>'s tree members are emitted as /O2 pick-any copies by four CVertexGroupBlock-family
  objects. Their clear / _M_erase copies are already NEQ, and ~_Rb_tree would join them once 0x004518E1 is respelt.
- **0x005BF77D:** see HELD.tsv and HEADER_REQUESTS.tsv. DEF44's 15-instruction gap is 9 instructions of CDefPointer release form (retail
  stores no null into the address-taken local) and 6 of register allocation.

## Header-set check
No header was edited.
- **Read-only uses:** engine/CTCInventoryStats.h, NInventory_CTCInventoryBase.h, NHeroInformationScreens_CBase.h, CThing.h, CInventoryDef.h,
  C2DBoxF.h, C2DVector.h, CTCInventory.h, ETCInterfaceType.h, stlport/fable_map.h and fable_containers.h.
- **Overlay probe only:** engine/CDefPointer.h, for 0x005BF77D under `$A/x/r1/HEADERS`, never in a run. It is not in BRIEF_BEH52's set; see
  HEADER_REQUESTS.
- No hdrcheck2 or includer compare was needed. ppcheck is `same` on every row and test, against both the worktree's and the repo's
  rebuild/include.

## Narrow ports (strict headers, per row)
- 0x005CDCCB, 0x005CD074: narrow ports; each fails strict headers exactly as at HEAD. Their strict verdict and WARN lines are identical to
  HEAD's (runs/sv/evidence/NARROW_STRICT_vs_HEAD.txt), so they fail in no new way. Full header ports: HELD.tsv.
- Every other row passes strict headers. At HEAD:
  - 0x005CD2FE / 0x005CDC1C / 0x005CCF86 / 0x00583A6D failed strict with HEADER_POLICY;
  - 0x004518E1 / 0x005D8797 / 0x005C2C42 / 0x005C0436 failed with LEAF_MISMATCH;
  - 0x0066E7A6 matched with a STANDIN_LEAF warning.

## Census (R41-1)
- **sv / sd** (runs/*/evidence/CENSUS.txt): 715 rows, 0 CLFAIL.
  - sv: every new or deleted spelling is defined or referenced only by the run's own rows (0x005D88FA references the unchanged ~CTCInventoryStats).
  - sd: see R45-1. All four carrier objects are already NEQ at HEAD and gain one NEQ copy each, so no object is newly NEQ (an R42-2 case,
    runs/sd/evidence/CARRIERS_PK.txt).
- **ic / mc / al** (runs/*/evidence/CENSUS.txt): 1,957 rows, 0 CLFAIL. No landed object defines any of the three new selves. Each deleted
  binder is referenced only by its own row. The old made-up selves are shared multi-self placeholders, and each run removes only its own
  address.
- **pk_all new v HEAD:** no new NEQ in any new object. Every NEQ copy is byte-identical to the HEAD object's (symeq, sv evidence), so no
  R42-2 case.

## Process disclosures
- **git:** none. The no-op shim (`shim/git`) was on PATH only inside trkrun.sh (naming_status). land_check / lcrest ran without it.
- **Writes:** only under $A. Probe compiles used absolute paths under $A/x. Superseded combined run: `x/st_superseded` (not for landing).
- **LANDING_IN_PROGRESS polling:**
  - Polled (wait loop): every grade (grade_run2.sh), the cl1 compile and pk in try.sh, the start of gates.sh, mkrun.sh, census2 (per row),
    lcall (before pre and before lcrest), the vtmi runs on the s1 / s3 probes and on sv, the stock vtmi on the after-tables, and the
    five carrier pk pairs (CARRIERS_PK).
  - Not polled:
    - the stock vtmi on HEAD 0x005CD074;
    - sd's vtmi45 and its stock vtmi before the tables;
    - the first two carrier pk_all calls (0x00A96DA0 / 0x00ADD020);
    - the pk_all calls inside gates.sh's per-row loop after its single wait at the start.
  - Not polled, read-only: clang -E (ppcheck), llvm-nm / objdump, symeq, relsym on HEAD objects, the retail xref scans.
- **Processes:** no pkill. Every background job (grades, two censuses, trackers, land_check) was waited on to completion; none are running.
- **Patched gate:** `gen/vtmi45.py` (F45-1) is used for the simulation only. Stock vtmi.py, with W pointed at the tracker sandbox holding
  all five runs' after-tables, also gives GATE2 OK on 0x005CD2FE (runs/sd/evidence/VTMI_stock_after_tables.txt). The sandbox was deleted
  afterwards; `trkrun.sh all sv sd ic mc al` rebuilds it.
- **Disk:** the lvw_* grade dirs, census objects, land_check work dirs and tracker sandboxes were deleted (the workspace is 2.6 MB).
- **T3:** given by content in runs/sd/T3_PULL.tsv. No new line carries a 0x address.
