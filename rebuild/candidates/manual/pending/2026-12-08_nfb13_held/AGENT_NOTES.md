# NFB13 hand-back (2026-12-08)

## Count
5 runs with rows, 21 rows, all ACCEPT, none held inside a run.

| run | rows | state |
|---|---|---|
| b12b17 | 5 | landed |
| cam2 | 9 | landed |
| b12b18 | 2 | landed |
| rsz | 2 | landed (main carries `batches/2026-12-08_landing_nfb13_rsz`; its two sources equal the run's rows) |
| rbt | 3 | parked by the coordinator until NFB14's mapdesc lands |

Two runs hold drafts or identification only: shape3 (draft) and pkself (README).

## Landing order
1. `runs/b12b17` (acctB_b12b17): landed.
2. `runs/cam2` (acctB_b12b14 leftovers / F-NFB12-1, plus NFB12's held 0x00697E20 and 0x0069C2F0): landed.
3. `runs/b12b18` (acctB_b12b18 line 2, plus R-NFB12-2's 0x0069E2E0 getters): landed. Header opt-in: engine/C2DLineF.h FABLE_RETAIL_C2DLINEF_FLOAT_CTOR.
4. `runs/rsz` (D-NFB12-1): landed.
   - rows 0x00B97A80 (the STLport vector<CEngineSceneGridCell*>::resize instance) and 0x00B93EB0 (CEngineSceneGrid ctor binder port);
   - no header changes.
5. `runs/rbt` (F-NFB12-4, the 0x00AD3720 half):
   - rows 0x00AD6B50, 0x00AD6360 and 0x00AD6FF0 on engine/QuadricOptimiserTypes.h; no header changes.
   - Lands after NFB14's mapdesc run respells the 0x00512CE0 binding to the long spelling (R-NFB13-3, ruled: set<long>).
   - Until then, its rows grade WARN RELOC_CONFLICT. Re-grade it at that HEAD; the recipe and the add-line check are in its README.
   - Checked against main: orig/ and every header the rows include equal main's (CArray.h only gains an unused #ifdef block).

The expected moves are in runs/EXPECTED_MOVES_ALL.tsv (rsz 2, rbt 2, plus the earlier runs).

## Held (HELD.tsv), with the real reason for each
- **H-NFB13-1, g_OpenAL 0x0143BDB0** (acctB_b12b18 line 1): a 27-row family port, not a respell. DESCRIPTIVE_NAMES has a line for it.
- **H-NFB13-2, 0x00A25530** (acctB_b12b13 line 2): its T3 lines (access1 / access2 / nf317 / nf321) do not resolve in NFB13's scope.
- **H-NFB13-3 / -4, shape3** (0x00762E10, then 0x007624E0 / nf303): an object-mode unit.
  - The header port is DIFFER 99 v 101. Retail keeps points._M_start in ebx across GetInstantiationFromEnum / AddNewShape, which needs 0x007624E0's body chain in the same TU.
  - The draft is in runs/shape3/held/, with the NShape_CClosedShapeBase.h opt-in FABLE_RETAIL_NSHAPE_CSHAPE_GETPOINTSLIST.
- **H-NFB13-5, pkself 0x00C19250**: identified as the virtual `??1PKCTRRedblackTree@@UAE@XZ`. The port of about 55 QAE binders waits on R-NFB13-1.
- **H-NFB13-6, pkself 0x00C2C8F0**: a CEventScript member that removes an event and deletes it. It waits on HEADER_REQUESTS (libpk/CEventScript.h) and on R-NFB13-2 (the name).
- **H-NFB13-7, 0x00C36340** (F-NFB12-4, the other half): not small.
  - The PDB OnActivate (NTCScriptedControl::CActionSummonerLightningAttackTarget, UAE) is virtual, but 0x00C36340 is in no vtable and has one direct caller.
  - That caller, 0x00C36430, has a class that does not fit the PDB layout (F-NFB11-3), so it must be identified first.
- **Scope item 6, not done:**
  - The remaining fills are all identification holds in NFB12's TRIAGE: 0x0085D6C0 needs CThingMapCell; five have an unidentified element; two need libpk.
  - F-NFB12-3, the CSymbolMap port, was not attempted. It renames nothing, so it is a header-reconciliation unit (R-NFB11-3), not a naming item.
    - 0x006F9BE0 (150 lines) first needs its local CBaseClassNonCopyable / CCharString / CWideString moved onto shared headers, because they clash with engine/CSymbolMap.h.
    - That is a multi-header change with a ppid proof per header, too big for the context left.

## Root files
- FLAGS F-NFB13-1..7 (7: 0x00AD7E80's made-up namespace model still binds 0x00AD6360 / 0x00AD6B50 and five more).
- DEBT D-NFB13-1..3; HELD H-NFB13-1..7; DESCRIPTIVE_NAMES 0x0143BDB0.
- RULINGS_NEEDED R-NFB13-1, -2 and -3 (R-NFB13-3 has been ruled: J / set<long>, owned by NFB14).
- HEADER_REQUESTS: libpk/CEventScript.h.
- These have header lines only: NAME_FIXES, FOLD_LIST_ADDS, R522_7.

## Correction
The rsz message said "0x00E62E10 is not this one". That was a typo and refers to nothing. Disregard it.
