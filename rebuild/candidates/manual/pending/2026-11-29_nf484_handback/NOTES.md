# NF484 notes (2026-11-29): self-flip pool round 2 (continuing NF483)

## Reading (lean, per BRIEF.md)
BRIEF.md; BRIEF_NF_BATCH.md top section + rulings NF480 .. R483-5; input/NOTES.md (NF483); landed nf483 b1 README. GOTCHAS not read.

## Pool state
Recomputed against rebuild/oracles/self_symbols.tsv (work/pool_open.tsv): 506 rows, 43 flipped (NF483's landing), 463 open.
B-nobase (a): 128, all open: 106 whose RTTI direct base IS the declaring base ("direct"), 22 through an intermediate ("via", R484-5).
Stay-off at selection: work/reserved484.txt rebuilt from every pending/*/RESERVED.tsv + the standing held rows (589 addresses), T3_PORT_QUEUE
mentions (8 direct rows skipped), NF485 batch rows (work/nf485_rows.txt, recomputed before each batch: none of mine), Option S / included-by
flags. 98 direct rows generated.

## Generator (tools/port484.py; README in tools/)
port483 + R483-1 checks (straddle, dropped-field uses bind the header member, no new vftable slot, override at the retail slot, clang
defines the pool pdb_virtual) + file-scope insertion fix (namespaced rows had failed falsely inside `namespace X {`) + variants RENAME / CHAIN /
PLACEHOLDER. Verdicts of the 98 direct rows (work/port_gnc.tsv, plain): LAYOUT_OK 16 (10 clean, 6 pad-split), EMPTY_MODEL 19, R483_FAIL 24
(all 24 add vftable slots from the model's own virtuals: under PLACEHOLDER=1 15 become layout-clean, 7 keep a placeholder
name used elsewhere in the row, 2 declare real named new virtuals), LAYOUT_FAIL 38 (the row's code reaches base bytes through its own stand-in types:
`ParentThing->provider70`, local CThing members, private POwner of CScriptModuleBase, header-chain redefinitions), GEN_FAIL 1.
RENAME=1 CHAIN=1 over the 88 non-pilot rows (work/port_gnr.tsv): no new clean row (renamed m_pOwner / Thing -> ParentThing then fails on
the header's incomplete CThing; chain drops then fail on stand-in members the header lacks).

## Step 1: R483-1 pilot = batch p1 (10 rows, 3 bases: CTCBase 8, CAEnvironmentInteraction 1, CPSCBase 1)
0049bdc0 0055d5d0 0071ab10 0071b200 007224e0 0077cd50 00783a10 007cee40 007e59b0 00b0f8e0; 4 of them name a dropped field (ParentThing)
and bind the header's member at the same offset. Gates (each row): clang prechecks (test before the lock, HEAD / new / test after),
vland HEAD v new one path (same grade, PASS), objgate ALL_EQ under exactly the self rename (no new COMDAT, .drectve equal), namegate484
NO_WORSE (HEAD - 1 each: the self's agree_unverified FAIL gone, nothing added), pk OK, /FORCE link PASS (0 -> 0 duplicates, 0 new
unresolved), xrcheck (no callee renames), strict check r449d HEAD v new (9 HEADER_POLICY -> HEADER_POLICY, 007224e0 PASS -> PASS: no
regression), post483 (the new object DEFs the pool pdb_virtual, not the QAE self), self census (12 compiled HEAD objects of every landed
row naming class AND method: the old QAE spellings NONE; 0055d590 and 007cf0b0 already reference the UAE spellings from their vftables,
unresolved at HEAD, resolved now). **10 / 10 ACCEPT.** Table: no change. SELF_SYMBOLS.tsv 10 lines.

## Rest of the B-nobase rows "by script"
The pilot was clean, but no further direct row passes R483-1 as written: the rest are R484-2 (empty model), R484-3 (unused pad
straddles the base end), R484-4 (placeholder virtuals), or real holds. The three variants (40 rows) were gated in full as batch r1 with
verdict HOLD pending the rulings, so a yes turns them into ACCEPT without a rerun: **37 of 40 pass every gate** (R484-2 16, R484-3 6,
R484-4 12, R484-3 + R484-4 3); 3 fail regardless (007da090 .drectve gains an /alternatename; 00b17910 / 00b18720: their landed tests
declare the non-virtual self, so the test link fails). On a yes: flip the 37 `HOLD pending ...` verdicts to ACCEPT in batches/r1/RESULTS.tsv,
rename SELF_SYMBOLS_PENDING.tsv / UNITS_PENDING.tsv to SELF_SYMBOLS.tsv / UNITS.tsv (each row's reason already carries the ACCEPT text).

## Step 2: header-chain collisions (CHAIN=1)
76 distinct rows tried (NF483's 69 still-open other-stub / CTCBase rows that were not layout-equal + 7 of mine; 3 namespaced rows rerun
after the file-scope fix; evidence/step2_chain/COLLISIONS.tsv: per row the local duplicates dropped and the next blocker). 40 rows had a
local duplicate dropped (CCharString 18, CWideString 12, CThing 11, ETCInterfaceType 8, C3DVector 5, ...), 36 were blocked before any
redefinition (stand-in members the header lacks, private members, incomplete types). optin483 over the undeclared-member errors found landed
opt-ins for 6 rows (CTCPhysicsBase / CThing / CTCTavernGame / CAIStateGroupBase members); regenerated (work/port_gch3.tsv): still 0 clean
(sizeof grows, more stand-in members). Only 00a4e150 (C3DAnimation2 GetMovementAtTime, local C3DVector dropped for the chain's) reached a clean layout, and
objgate is NOT_EQ (the header's C3DVector inline operator* / += have other signatures and bodies). 0 rows land. evidence/step2_chain/.

## Step 3: the 14 (b) rows
Census (no locks): `virtual` on the self's declaration in the row's own model, VC7.1 HEAD v new: all 14 flip QAE -> UAE with NO ??_7 /
??_G / ??_E COMDAT added or changed (evidence/step3_b_rows/RESULT.tsv). Not landed: the stand-in base's slot list makes R482-2 unprovable
(R484-1).

## Slips
- The first generator run inserted the define block inside open namespaces (false failures), caught by the advisor before any gating.
- namegate438 (NF483's tool) gives a vacuous NO_WORSE for self flips (R484-6); p1 was re-gated with namegate484.
- I claimed locks for generation (clang drafts) before prechecking those rows' tests; afterwards released all, prechecked every test,
  then re-claimed (pre.log `preclaim_test_*`).

## Tracker dry run (sandbox482 + trackdiff482, HEAD v p1; batches/p1/evidence/TRACKER_EFFECT.tsv)
agree_pdb 31,131 -> 31,141 (+10), agree_unverified 4,223 -> 4,214, rtti_identified 2,344 -> 2,343, T3 19,873 -> 19,872; exactly the 10 p1
addresses change (9 agree_unverified + 1 rtti_identified -> agree_pdb), no other address. No table change. r1 lands nothing (pending).
If R484-2/3/4 are all yes, r1 adds 37 more (not dry-run: run sandbox482 with p1 r1 after flipping the verdicts).

## Hand-back set
batches/p1 (10 ACCEPT, land), batches/r1 (37 HOLD pending R484-2/3/4 + 3 HOLD; lands nothing as is). STATUS.tsv (211 rows touched),
RULINGS_NEEDED.tsv (R484-1 .. R484-6), LOCKS.txt (the 50 rows of p1 + r1; every other lock released), tools/ (README.txt), evidence/
(step2_chain, step3_b_rows, pool_open.tsv, reserved484.txt). NAME_FIXES.tsv / REJECTED.tsv: none this round.

## Where to resume
1. Rulings R484-2/3/4: on yes, flip r1 (37 rows) and dry-run it with p1.
2. R484-5 (via rows): route B on the DIRECT base's header (CTCDriverBase.h etc.) where it reaches the slot under a landed opt-in.
3. R484-1 (b) rows: gate them in full if the T2 `virtual` form is allowed.
4. The remaining B-nobase holds need the row code moved off its stand-in types (ParentThing->provider70, local CThing members): a CThing /
   header port, not a model swap. 00b17910 / 00b18720 need their tests ported with the row.

## Notes for the lander
- 00b109b0 (r1, pending) carries `// Leaf: vfunc_31` (HEAD's leaf_given): vland grades the largest function at HEAD and new alike; the
  new object's DEF set has the UAE self (post483). On a yes, land_scripted compares the graded symbol with RESULTS `new`: check that row.
- batches/r1/evidence/ng/ is a partial namegate438 run (stopped; vacuous for self flips); ng484/ is the gate of record.
- Link controls fired for p1 and r1 (evidence/link_control.txt: the planted duplicate is reported).
- The 3 r1 hard holds' locks are released; LOCKS.txt = 47 (p1 10 + r1's 37 pending rows).
