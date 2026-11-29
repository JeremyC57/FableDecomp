# NF486 notes (2026-11-29): self-flip pool round 3, the header route (continuing NF484)

## Reading (lean, per BRIEF.md)
BRIEF.md; BRIEF_NF_BATCH.md top section, NF322 Q1-Q3, rulings NF480 .. R484-6; input/NOTES.md (NF484); landing nf484_p1 README. GOTCHAS not read.

## Setup
NF484's tools copied; `agentNF484` -> `agentNF486` and owner strings `NF484` -> `NF486` (originals in tools/orig484/); release438.sh owner check
fixed to NF486; locks only through naming_batch/lock.sh. work/rsroot (symlinks to the repo top level) for runpair480. Stay-off rebuilt
(tools/reserved486.py: pending/*/RESERVED.tsv + standing held rows = 601 addrs; T3_PORT_QUEUE mentions = 5,481 addrs). NF487 had no batch
rows at any check (tools/pool486.py recomputes per batch). Pool recomputed against self_symbols.tsv: 506 rows, 90 flipped, 416 open.
run484.sh's name gate is namegate438 (vacuous for self flips, R484-6): namegate484.py was run separately for every batch and is the gate of record.

## Batches (all gates per row: tests prechecked before the lock; HEAD / new / test clang prechecks after; vland HEAD v new at one path;
objgate ALL_EQ under exactly the self rename, no new COMDAT, .drectve equal; namegate484 NO_WORSE (new row v new self); pk OK; /FORCE link
PASS with a planted duplicate control that fired; xrcheck (no callee renames); strict check r449d HEAD v new (no PASS -> HEADER_POLICY);
post483: the new object DEFs the pool pdb_virtual and not the QAE self; self census of compiled HEAD objects of every landed row naming
class AND method (selfcensus486.py, recall control on each row's own HEAD / new object); tracker dry run)
- **b1 (12 ACCEPT), R484-1** (the (b) rows): `virtual` added to the self's declaration in the row's own local model (bcheck484 gen; access_fix
  --virtual skips these models: base clause). Every pool slot entry names the self's own class. No b1 row's `// Leaf:` equals the old
  self (bare or prefix leaves; only the held 0069e980 had one, rewritten in its held copy). 0069e8f0 0069edc0 008d6cb0 008d6d70
  008d6e80 008d6f20 008d8ab0 008d8b00 008d8dd0 008d9350 008d93c0 008e0990. Strict: 11 HEADER_POLICY -> HEADER_POLICY, 1 PASS -> PASS.
  Not in b1: 0069e980 (its unchanged landed test fails clang in its own file: R486-2), 008d6da0 (T3_PORT_QUEUE nf305 mention: stay off).
- **b2 (6 ACCEPT), R484-5** (via rows on the direct base's own header CTCDriverBase.h under the landed FABLE_RETAIL_CTCBASE; tools/viaspec486.py
  picks the landed includers' define sets filtered to the macros the header chain tests; port484 PLACEHOLDER=1): 006e0fc0 006e13e0 00778ef0
  007f1890 0080d750 008100a0 (0080d750's mangled Leaf rewritten to U). Strict: 5 HEADER_POLICY -> same, 007f1890 PASS -> PASS.
  The b2 rows' provenance comment reads `NF484 class port (2026-11-28 ...)` (port484's template; gated as is, comment-only; port486.py fixed).
  Held: 004df6f4 (sibling-class slot, R486-3); 3 via rows have no direct-base header (CScriptModuleSelfTerminateBase: 2 skipped-port, 1
  T3); 2 T3 mentions; 10 generator holds (header-chain redefinitions, stand-in members, incomplete CThing, placeholder used by the code).
- **b3 (11 ACCEPT + 3 HOLD)**, rows the step-3 scan found generator-clean (route B stub swap / B-nobase on the DIRECT base header, landed
  opt-ins, CHAIN+RENAME+PLACEHOLDER variants; 4 clean only on the declaring base = re-parent, excluded; 00725e60 then taken on its direct base
  CTCPhysicsStandard.h): 00625950 0065b0b4 006dda20 00771290 00787550 007875d0 00787690 00800460 00b1a700 00be1ba0 00725e60. HOLD (objgate
  NOT_EQ): 007d8140 (.drectve gains an /alternatename for CDefClassBase::GetSubDef), 00b1b710 (a COMDAT dropped, DIFFER 266v250, pk copies
  1->0), 00bad8a0 (COMDAT data differs, DIFFER 670v671); their locks released. 00be1ba0 = empty model + header-chain drop (R486-6). Strict 14 HEADER_POLICY -> HEADER_POLICY.
- Table: no change in any batch (no callee renames; no reloc_bindings line names an old or new self).

## Tracker dry run (sandbox482 HEAD v b1+b2+b3, trackdiff482; evidence/TRACKER_EFFECT.tsv)
agree_pdb 31,186 -> 31,215 (+29), agree_unverified 4,183 -> 4,155 (-28), rtti_identified 2,337 -> 2,336, T3 19,866 -> 19,865. Exactly the 29
ACCEPT addresses change, nothing else.

## Step 3, the header route (main work): no header change this round
Scan (tools/scanspec486.py -> port484 CHAIN=1 RENAME=1 PLACEHOLDER=1 over the 180 open route-B rows (B-stub-same / B-stub-renamed / B-nobase
direct); scan2 re-ran the 33 (d) NO_TABLE rows with the landed define sets; scan3 re-ran 2 CEngineInternalPrimitiveBase rows with the ATTACHED
set; optin483 + gsx re-ran 7 rows with landed opt-ins for undeclared members) and tools/errscan486.py (every clang error of each row's last
probe, classified) + tools/rank486.py (each wanted member checked against the Ego_r / FableWin / Ego_d names and the PDB layout).
- Result, for ROUTE-B MEMBER ADDITIONS ONLY: no add-only header member declaration unblocks a row (evidence/header_rank/HEADER_RANK.tsv).
  The eligible missing PDB members (both sets, not declared): CCombatSequenceBase::PushAction (2 rows) and C2DBoxI::ValidateOrientationAndFlip
  (1 row), each with other blockers. CThing::GetDefName and CEngineInternalPrimitiveBase::Update are already declared under landed opt-ins
  (rows re-run with them: next blocker is stand-in row code); PositionMesh / PeekDefinitionManager are declared but unresolved (guard or
  overload research); C3DVector::Normalise is in one PDB set only. Access lines (POwner 7 rows, CameraManager 3, ...): holds.
- evidence/header_rank/ROW_BLOCKERS.tsv + blocker_counts.txt (scripted): 177 scanned rows not clean; rows per blocker class (several per row
  possible): stand-in row code 82, generator / layout limits 66, stand-in members 29, incomplete stand-in types (CThing, CBase) 18, access 16,
  eligible header member 5 (never alone). Single-class rows: generator / layout 65, stand-in code 55, stand-in members 10, incomplete 9,
  one-set member 2, access 1.
- evidence/header_rank/UNIT_RANK.tsv: header-port units ranked by rows. COUNTED, NOT MEASURED this round: the 33 (c) rows (class headers lack
  the virtual: the brief's add-only vslot opt-in with a ??_7 probe; NUISystem::CDynamicList 4, CMouseCursor 3, CTCCameraPointScripted 2 ...),
  the 53 A-own-header rows (own-class header ports R483-2: NUISystem_CComponent 7, NUISystem_CList 5, CTCTavernGame 5, CGameScriptInterface
  5 ...), B-otherbase / B-MI / dtor rows, and the direct base with no header (NCameraModes::CScriptModuleSelfTerminateBase, 3 rows).
  Triage's NO_TABLE rows of CCombatActionBase (28) / CCombatSequenceBase (12) are not header gaps: with the landed define sets they fail on
  stand-in row code.
- No HEADERS/, no equiv_check, no planted header control: no header change was made (n/a per batch). The (c) vslot route is the natural next
  header candidate (R486-1 / R486-4).

## Slips
- Census compiles (census483.sh) were launched while namegate484 was still running for b1 and b3, against "one heavy compile job at a time".
- run484.sh's built-in name gate is the vacuous namegate438; namegate484 was run after it each time (gate of record).
- The b2 rows keep port484's provenance comment `NF484 class port (2026-11-28 ...)` (gated as is; port486.py writes NF486 for b3 onward).

## Hand-back set
batches/b1, b2, b3 (land_scripted run dirs; head/payload.json; the recheck oracles stay in work/p_<b>h/ (retail bytes, not handed back)).
STATUS.tsv (216 rows touched), TRIAGE.tsv, RULINGS_NEEDED.tsv (R486-1 .. R486-6), NAME_FIXES.tsv / REJECTED.tsv (none), LOCKS.txt (the 29
ACCEPT rows; every other lock released), evidence/ (TRACKER_EFFECT.tsv, header_rank/), tools/ (README.txt).

## Where to resume
1. R486-2 yes: gate 0069e980 with b1's set (row in batches/b1/held/). R486-3 yes: gate 004df6f4 (batches/b2/held/, generated by gv1).
2. R486-1 yes: bcheck484 gen + cmp census of the 33 (c) rows, then gate the clean ones like b1.
3. R486-4: a stand-in-member respell generator over ROW_BLOCKERS' STANDIN rows (largest class), or an own-class header port unit.
