# Agent BEH24 (2026-12-06): behaviour lane after BEH23 (worktree wt_BEH24 = HEAD 5359bb8e05)

Tools: BEH23's tools/ copied, paths repointed to agentBEH24 / wt_BEH24, claim tag BEH24. newpay.py gains `<run>/noflags.txt` (unused in the hand-back: 0x008385B0 keeps its registered /Gr, EQ either way). git disclosure as BEH22 / BEH23: naming_status runs with the `nogit` shim; lcpre.sh drops the shim
only for land_check's own read-only `git show`. I ran no git command myself.

(Work in progress: the sections below are filled as the checks finish.)

## Landing order
1. runs/u4C9030 (the rest of the 0x004C9030 unit) -- see runs/u4C9030/README.md.

## Recipe notes
- CThingNoise::Create inlines the private CThingNoise::ConstructFromParams (Ego_r 0x0082C380 + FableWin 0x02802430; retail out of line at
  0x00838580, no manifest row, UNREFERENCED_INCOMPLETE_01 `MISSING`). Defining it in the Create TU gives both functions' bytes (Create EQ 303,
  0x00838580 EQ 42).
- Create's physics call matches only with the component in a named local first (`CTCPhysicsBase* p_physics = GetPhysicsTC();`); the one-expression
  form schedules the CRightHandedSet stores between the two pushes (DIFF at +0x58).
- CThingSoundEmitter::WorldUpdate's `dec/neg/sbb/inc` tail with a `bool` return: `if (CThing::WorldUpdate() == true) return true; return false;`
  (EQ 14); `return CThing::WorldUpdate() == true;` is 13 bytes.
- The CThingSoundEmitter dtor TU does not inline ~CThingSoundEmitter into its ??_G (EQ 28 call form in the 0x00836A50 object, as in the ctor
  object): no R-LINKORDER-1 record needed there, unlike ~CThingPhysical 0x006A5D50 (81 v 28).
- 0x00749800 is SetDistanceCanBeHeardFrom's only body (callers: Create's two sites only), so the Create port takes it along as a respelt row.

## Result
runs/u4C9030 is READY: 13 rows, RELOCATION_MATCH x11 + MATCH x2, all PASS (strict headers + strict leaf), 0 RELOC_IDENTITY; vtgate2 12 OK,
0x006A5D50 BAD on slot 0 only (R-LINKORDER-1 record + DEBT.tsv, ruling 2); pk 0 new NEQ; ruling 3's ??_GCThing census done (three
identical retail-form copies, 0x004C8310's fixed by including the operator delete row); land_check pre: claim copy stops only on the claim
line, port copy (T3PORT=nf310) PASS. EXPECTED_MOVES: 9 moves to agree_pdb. T3: closes nf310 lines 1016 and 1030; nf437 line 3093 loses
0x008385B0 (six rows left). Details in runs/u4C9030/README.md.

Ported / respelt beyond BEH23's stage: 0x008385B0 Create, 0x008367B0 ctor, 0x00836780 / 0x00836BD0 slot respells, 0x00836C10 thin ??_G,
0x00749800 SetDistanceCanBeHeardFrom (respelt because Create binds it and it has no other caller), 0x00836A50 moved onto the ctor TU's opt-in
set, 0x004C8310 now includes the operator delete row.

Headers touched (none in BRIEF_DEF19's NUISystem set): engine/CThing.h (_NOTHINGS, rebase), stlport/fable_containers.h (_BITSET_CTOR,
rebase), engine/CThingNoise.h (new _CONSTRUCTFROMPARAMS), engine/CTCNoise.h (new non-HEARING _SETDISTANCECANBEHEARDFROM, granted),
engine/CThingSoundEmitter.h (new _OVERRIDES). Macros added to CThing.h: FABLE_RETAIL_CTHING_NOTHINGS only.

Recipe additions:
- pk_all reads FABLE_ROOT, and the lane env.sh sets FABLE_ROOT=/home/user/FableDecomp: pass FABLE_ROOT=$W (or the shadow) explicitly, or
  pk compares against the main repo's tables, not the worktree's (pkrun.sh as copied does not).
- naming_status takes the catalog from rebuild/oracles/auto-re-candidates.tsv: a trksim that applies relabel.tsv must patch that file too
  (tools/trksim2.sh), else a relabelled row shows catalog_standin.
- The ??_GCThing census: any TU that stores CThing's vptr emits ??_GCThing; without CThing::operator delete in reach its copy calls the
  global ??3@YAXPAX@Z (RELOCATION_MATCH on the row itself does not see it; symeq does).

## Rulings needed (RULINGS_NEEDED.tsv)
- 0x004C8310 as a third Option S owner of ??3CThing@@KIXPAX@Z (ruling 3 named 0x004C9030 only).
- 0x00838580 CThingNoise::ConstructFromParams offered as a thin row of 0x008385B0 (needs a manifest row).

## Landing order
1. runs/u4C9030 (READY; keep its src/ dir: the thin rows reach their owners through HEADERS/../src).
Scope item 2 (beh_unlanded.tsv) was not started.
- trk/rec.json (naming_status on HEAD 5359bb8e05) was deleted at hand-back to save disk; tools/headrec.sh rebuilds it; tools/trksim2.sh measures a run.
