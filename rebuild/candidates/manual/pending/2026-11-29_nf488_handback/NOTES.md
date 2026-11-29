# NF488 notes (2026-11-29): self-flip pool round 4 + access-only self fixes (continuing NF486)

## Reading (lean, per BRIEF.md)
BRIEF.md; BRIEF_NF_BATCH.md top section + rulings NF480 .. end (R48x, r449d strict check, R484-x, R486-x, R484-1 layout condition);
input/NOTES.md (NF486); landing nf486_b1 README; pending/2026-11-29_self_edit_classes/README.md. GOTCHAS by grep only.

## Setup
NF486's tools copied in by the coordinator; agentNF486 -> agentNF488 and the lock-owner strings NF486 -> NF488 (originals in tools/orig486/);
nf.py's stale "NF484" grade lock check -> NF488; finalize488.py = finalize486 with NF488 provenance strings. Locks only through
naming_batch/lock.sh (release438.sh, which writes owner files directly, is not used). Pool recomputed (pool486.py): 506 rows, 119 flipped,
387 open; NF487 batch rows: 28 (recomputed per batch). Stay-off: reserved486.py (601 reserved / held, 5,481 T3_PORT_QUEUE mentions).


## Gates per batch row (both batches)
Test precheck before the lock (clang NOWCHAR, absolute paths); lock.sh NF488; HEAD / new / test clang prechecks after the lock (work/pre.log);
vland HEAD v new at one path (runpair480); objgate (gate482) ALL_EQ under exactly the self rename: every non-debug section incl. `.drectve`,
relocations, DEF set, COMDAT set equal, UND delta empty; namegate484 NO_WORSE (new row v new self; gate of record); pk OK; /FORCE link
(linkgate488: the self flips are in the watch set: new self DEFINED, old self not; duplicates 0 -> 0, NEW_UNRESOLVED 0) with a planted
duplicate control that fired (LNK4006); xrcheck (no callee renames: 0 checked, 0 bad); strict check r449d HEAD v new (no PASS ->
HEADER_POLICY); post483: the new object DEFs the pool pdb_virtual and not the old self; self census (censuscand483 + census483 VC7.1 HEAD
objects of every landed row naming class AND method, selfcensus486) NONE, with a recall control (each row's own HEAD object DEFs the old
self, its new object the new one: 20 / 20 in b1). No table change, no header change, no `; target` mark.

## Step 1, R486-1 (the 33 (c) rows) -> b1 (20 ACCEPT)
33 (c) rows (UNIT_RANK "virtual declarations missing from the class header"); 3 have T3_PORT_QUEUE mentions (0055c5b0, 005ae86b, 00838ba0:
stay off). bcheck488 gen (bcheck484 + an access label before the declaration on the same line) found a local model of the self's class in
all 30: each row models its class itself (the class header exists but the row does not include it), so R486-1 applies. layout488.py
(clang MS-ABI record layout of the self's class HEAD v new, R484-1 layout condition): 20 SAME, 10 DIFF:
- 5 EMPTY local models (sizeof 1 -> 4, the vfptr only): 0075ee00 0075c940 0075fc10 00903680 00b599c0. No-lock VC7.1 census: MATCH /
  RELOCATION_MATCH both, no COMDAT added, self old -> new. Held for ruling R488-1.
- 5 stand-in base / model without a vfptr (every field shifts by 4): 0075d320 0075d8f0 008db240 00abcf40 00541230. Held, R488-2.
The 20 SAME rows: every pool slot entry names the self's own class; VC7.1 census NO_VTABLE_COMDAT (work/bcheck RESULT -> batches/b1/
evidence/bcheck_census.tsv). **b1 (20 ACCEPT)**: 00540e50 00540ec0 00540f50 (NUISystem::CDynamicList) 0055c810 0055c860 (CMouseCursor)
008dc660 008e07f0 (CModeDragonStrafe) 0066eee0 008d99b0 008dff50 008dffd0 008e06e0 008e0730 008e0d20 008e10e0 008e7600 008e8940 00be5d80
00bf9b40 00bf9b90. Strict: 17 HEADER_POLICY -> HEADER_POLICY, 3 MATCH -> MATCH. Layout re-run on the final rows: 20 SAME
(batches/b1/evidence/layout/). Leaves: 9 bare, 11 prefix leaves (none equal to the old self). Self census NONE; 008e0d20 / 00bf9b40 /
00bf9b90 have callers (008e37c0, 00bfaae0, 00bfb590) that already reference the NEW (U) spelling. Same-class siblings (CDynamicList x3,
CMouseCursor x2, CModeDragonStrafe x2) were in each other's census candidate lists: none references another's old self.

## Step 2, the 66 "generator or layout limit" rows split by cause (tools/split488.py -> work/gen_split.tsv, TRIAGE.tsv)
**Count correction:** ROW_BLOCKERS.tsv has 159 address rows, not 177; 48 of them carry GENERATOR/LAYOUT, not 66. The 18 extra lines are
class-rank lines (class, kind, rows_sole, rows_any, members) appended to the same file, which blocker_counts.txt counted as rows.
By cause (48; generator the only blocker class in 47): CHAIN_BASE_REDEF 14, PLACEHOLDER_USED 9 (a `vNN` stand-in slot the row code calls:
a slot is not an offset, ruling-shaped), MODEL_SMALLER_BASE 8 (sizeof(HEAD model) < sizeof(base): 7 are CWideString-chain rows of 240-byte
bases), LAYOUT_GROWS 6, GEN_CRASH 4 (the spec's define-set key maps to an EMPTY block in blocks.json), NAMED_FIELD_DROP 3,
CHAIN_STD_REDEF 2 (vector / pair), RENAME_NO_FIELD 1, STRADDLE_NO_DROP 1.
CHAIN_BASE_REDEF splits three ways: 7 B-nobase rows keep a bodiless callee declaration of the direct base (`class CAFile { virtual ... };`
for qualified base calls); 6 rows were scanned on an INDIRECT base header (a re-parent, R484-5); 1 row's own class is defined by the chain
(00852fd0, own-class header, R483-2).
**Generator fix (largest correct cause): port488.py BASEDROP=1**: when the base header's chain redefines the direct base X and the row's
local X is a bodiless callee declaration (access labels and member-function declarations only, no data, no nested type, no base clause),
it is dropped for the header's X (route B, R482-1: the stand-in base model replaced by the shared header). The derived class is never
dropped. Run on the 7: 3 generator-clean -> **b2 (3 ACCEPT)**: 00581ae1 00587749 (CTCInventory, on NInventory_CTCInventoryBase.h, unused
pad straddling the base end split R484-3; CTCInventory's second RTTI base NHeroInformationScreens::CBase@0x130 stays inside the kept
pad, as at HEAD) and 00a5b0a0 (CCachedFile on CAFile.h, plus a header-chain drop of the local CCharString, R486-6). Strict 3
HEADER_POLICY -> HEADER_POLICY; namegate484 4->2, 5->3, 12->9 NO_WORSE; self census NONE (00826380 already references the new spelling).
4 held: 0072e7f0 (RENAME: `pad` declared elsewhere), 007b2a90 (RENAME: f0c @0xc has two header members PActionUseDef / Object; UNIT_RANK
also shows a slot MISMATCH), 00a5b260 (CAFile.h has no ConvertPathToFullPath / ToCharString), 00bc5970 (field SceneList not droppable).
Re-spec of the 6 indirect-base rows on the DIRECT base header with its landed define sets (work/port_gdb<k>.tsv): 005ee418 (namespace stub
removal leaves a qualified NInventory reference: generator limit), 006ad580 (template<> GetTCDriver line), 00726920 (vfunc_41 stand-in),
00750780 (PeekComponent stand-in, all 7 define sets) fail; 00911f80 / 0093d030: CAIStateGroup_FlyingThingBase.h has no landed includer.

## Step 3, stand-in-member respell pilot (port488 STUBRENAME=1): 5 rows run, none fit (ruling R488-4)
The pass respells row code naming a stub-base member to the header base's member at the same offset (one candidate, never a cast). On the
data-member STANDIN rows it found no such shape: 004e0a4e / 004ebbf2 / 005db3b0 name fields the row modelled in the BASE stub that are
the DERIVED class's own members (PDB: CBoastingPodiumDef::HeroOnPodiumRadius float @40, CAnimatingObjectDef::Animation @40,
CAnimComponentCombatFlourishTargetOffset::TargetOffset / TargetOffsetVector @8 / @9); the header base ends before them. 008c6b20 / 008c0fb0
hit the GEN_CRASH empty block. STUBRENAME reads only the stub base's own fields. Untested shapes: 007b2a90 (derived field f0c @0xc inside the base bytes, two header
candidates PActionUseDef / Object) and 004dc83e (B-nobase, no stub, not run); CThing::PDef (007d7fd0) and C2DBoxI::TopLeft (00725a30) behind
other blockers. The rest name methods (CThing::GetInterface 5, CBaseObject::SetCurrentAction 3, GetPos 3 ...) or another class's members
(CBaseObject m_flags91 / LifeFlags). No pilot batch was formed; nothing was locked.

## Step 4, access-only self fixes: triage only (ACCESS_TRIAGE.tsv; tools/access_fix488.py --dry, tools/acctriage488.py)
337 rows (access_only_unique, pdb_sets both, minus the 506 pool rows). access_fix488 = access_fix.py + `--dry` (no compile) + a per-row
wide-stage reason (WIDE_WHY.tsv), run from work/rsroot with `--wide --virtual --ret` and again with `--unit-self`, `--only` the 337.
By letter change: virtual + protected 59, protected 57, virtual 45, private 44, const 41, virtual + const 39, virtual + private 33,
protected + const 5, private + const 2, virtual + protected + const 2, unparsed 4, singles 6 (virtual + private + const, private -> public,
protected -> public, unvirtual, unconst, unvirtual + const). No static change.
Why access_fix has not taken them: virtual without RTTI agreement 164 (labels_rtti_port.tsv lacks the address; 93 have an rtti-vtables slot,
88 naming the self's own class, 5 another; 71 none: ruling R488-3), reserved in T3_PORT_QUEUE 48, unit (a table binder references the old
spelling) 23 generated by --unit-self (+8 unit-run skips: 5 nested scope / operator, 3 identity), identity (PDB name claimed by another
address) 32, virtual target with a base clause in the local model 20, declaration does not start its line 10, virtual target with no
leading vptr slot 9, nested scope / operator 8, self already a PDB name 4 (stale input: their self is a PDB name now), self not a member spelling 4, no trusted measured self 3, no
single near PDB symbol 2, several local definitions 2. The non-unit run generated 0 rows, so no ordinary self fix exists to land; the 23
unit candidates need unit_fix.py (caller units, locks on every caller), not attempted this round. Nothing landed from step 4.

## Tracker dry run (sandbox482 HEAD v b1+b2, trackdiff482; evidence/TRACKER_EFFECT.tsv)
agree_pdb 31,232 -> 31,255 (+23), agree_unverified 4,155 -> 4,134 (-21), rtti_identified 2,336 -> 2,334 (00a5b0a0, 00be5d80),
T3 19,865 -> 19,863. Exactly the 23 ACCEPT addresses change.

## Slips
- The port488 generator scans (gbd, gsr, gdb1..7; clang only) ran in the foreground, some while a VC7.1 gate chain was running in the
  background (against "one heavy compile job at a time").
- TRIAGE.tsv was first written in a new schema (48 rows); it is now NF486's 216-row table carried forward (+33 (c) rows, this round's
  status), and the generator split lives in TRIAGE_GEN_SPLIT.tsv.
- CHECKS.tsv's link column first carried linkgate488's trailing self-flip clause; finalize488 now writes the parsed PASS / FAIL (the
  verdict test `; PASS` was already exact: a FAIL would have held the row); finalize488 + post483 re-run for b1 / b2, verdicts unchanged.
- linkgate438's first b1 run failed (top-level evidence/ missing; its watch set was empty for self flips). Rerun as linkgate488 with the
  self flips watched; the b1 RESULTS link column carries linkgate488's text.
- The b1 RESULTS / CHECKS were written by finalize488 (NF488 strings). nf.py's grade lock check was a stale "NF484" (fixed; nf.py grade not used).
- GOTCHAS.md was not read (grep only per brief; no grep was needed).

## Hand-back set
batches/b1 (20), batches/b2 (3): rows/, orig/, head/payload.json, RESULTS.tsv, CHECKS.tsv, SELF_SYMBOLS.tsv, UNITS.tsv, TABLE_CHANGES.tsv
(empty), HAND_TABLE_CHANGES.tsv (empty), CATEGORY.tsv, route.txt, evidence/. The recheck oracles stay in work/p_<b>h/ (retail bytes).
STATUS.tsv (51 pool rows touched), TRIAGE.tsv (249: NF486's 216 carried forward + 33 (c)), TRIAGE_GEN_SPLIT.tsv (48 generator rows), ACCESS_TRIAGE.tsv (337), NAME_FIXES.tsv / REJECTED.tsv (none),
RULINGS_NEEDED.tsv (R488-1 .. R488-5), LOCKS.txt (the 23 ACCEPT rows; no other lock claimed), evidence/TRACKER_EFFECT.tsv, tools/.

## Where to resume
0. Step 4: the 10 "declaration does not start its line" rows need the bcheck488 access-label fix in access_fix (first resume item).
1. R488-1 yes: gate the 5 empty-model rows (work/bcheck/<a>.cpp) as a b1-shaped batch. R488-2: pilot the vfptr-field drop on 008db240 / 0075d8f0.
2. R488-3 yes: access_fix488 with a slot-identity switch over the 88 own-class-slot rows (dry first).
3. The 23 access-only unit candidates through unit_fix.py with locks on every caller (work/acc_u/RESULTS.tsv lists them).

## Repo check (read-only find, at hand-back)
Files newer than BRIEF.md under the repo are the coordinator's NF487 landing (agent_tools/nf487, pending/2026-11-29_nf487_handback,
reloc_bindings.tsv, COORDINATION_CLAIMS.tsv, naming/status, 17 compiled / test sources, BRIEF_NF_BATCH.md); none is a b1 / b2 row (each
HEAD source still equals its orig/rows copy) and no reloc_bindings line names an old b1 / b2 self after it. NF488 wrote nothing there.
