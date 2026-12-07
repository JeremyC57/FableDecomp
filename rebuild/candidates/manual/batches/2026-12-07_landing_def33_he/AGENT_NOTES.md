# Agent DEF33 (2026-12-07): the def lane after DEF32 (worktree wt_DEF33)

## Status
| hand-back | rows | state |
|---|---|---|
| runs/he | scope 1: DEF32's unit (ctor 0x006D7170, implicit ~CTCHeroExperience 0x006DB7E0, ~_List_base<pair<EDamageAttribute,long> > 0x006DA9A0) under R32-2 | **READY pending R33-1 (+ R32-3, R33-2)**: strict RM PASS x3; every gained copy accounted (DEBT.tsv): 3 /Os-owner (owners landed, retail-order VC7.1 link keeps theirs), 1 EQ (NF532-4, 20 identical landed carriers), the 5th no longer emitted (fill-form initialisers); 1 move; land_check pre PASS after the claim check |
| runs/hs | scope 2: 0x006D6330 DrawPreparePrimitivesForRendering, 0x006D8CA0 Copy onto CTCHeroExperience.h (PDB selves) | **READY** (after he): strict MATCH / RM PASS, pk 0, relsym 0, 2 moves; land_check pre PASS after the claim check |
| runs/hs2 | scope 2: 0x006D8B00 OnInitialActivate | **HELD**: needs the stlport/fable_containers.h list::resize declaration (HEADER_REQUESTS) and T3 nf378; ready otherwise (strict RM PASS with the request overlay) |
| held | scope 3 (campaign runs 4 / 5, 0x0056FC5D), CWorld rows | HELD.tsv (context) |

## Landing order
he, then hs (hs needs he's CTCHeroExperience.h MEMBER_TYPES / UPGRADESTAT; same header file, no new opt-in), then hs2 once granted. Each
EXPECTED_MOVES is measured alone against the worktree (gen/trkrun.sh; he: 0x006DA9A0; hs: 0x006D6330, 0x006D8CA0; hs2: 0x006D8B00,
0x006DB9D0); applied in order he+hs+hs2 the union is exactly these 5. All stop at the claim check (the coordinator adds the DEF33 claim
line). Catalog flags (no FLAGS.tsv). HAND_TABLE_CHANGES: runs/he (the ??1CPickupList re-witness, R33-2). he carries DEF32's relabel.tsv.
Headers: engine/CTCHeroExperience.h only (DEF32's overlay, unchanged; base unchanged at wt_DEF33; 93 includer rows + 11 tests, as DEF32's
preprocess compare). BRIEF_BEH39's set (BEH38's + the CAnimFilter headers) names neither it nor stlport/fable_containers.h; CWorld.h untouched.

## Findings
- R32-2 recipe for he: census (gen/census.py) compiled 4,251 landed rows with their catalog CompilerFlags (rows naming list<pair<long,long> >
  / vector<long>, rows directly including the 73 engine headers naming them, the owners' retail callers); limit: transitive includers not
  compiled. Link: gen/linkord.sh + gen/kept.py (as DEF21).
- VC7.1 emits a COMDAT for every inline function a TU uses, even when every call is expanded (the he ctor object defines vector(n),
  __true_type(), allocator ctors ... with no reference). So the COMDAT set, not the leaf, can tell two source spellings apart: DEF32's
  vector(size_type) initialisers emit vector<long>(n) that contradicts retail's first-wins placement; `(n, 0L)` emits vector<long>(n, v, a),
  EQ to retail 0x00512630 (R33-1).
- Retail has no identical-COMDAT folding: gen/bsearch.py (masked byte search of an object's COMDAT body over Fable.exe) finds the 56-byte
  _Vector_base<4-byte>(n,a) body at 22 addresses, the 47-byte list clear at 8+. Several landed row comments assume ICF (0x0050FA40,
  0x00512630 "one COMDAT shared by every 4-byte instantiation"); their element types should come from typed callers instead (NAME_FIXES).
- reloc_bindings.tsv keeps one witness per line: a census by binding witness misses other landed users (DEF32 missed 0x0056FC5D's
  ??1CPickupList). Check the owners' retail callers' HEAD objects with llvm-nm before deleting a made-up line.
- pk_all's address for a symbol can come from a wrong binder (`b`): DEF33 he's _Vector_base<long> "NEQ 56 v 52" was 0x005D85DE's
  row-local spelling; `--addrs` (source `o`) shows the copy EQ at a retail body of its shape.

- Open (not a NAME_FIX yet): retail 0x0053CAA0 (manifest module `std::list<CClass*>`, _Insert) calls the list<pair<long,long> > _List_base
  ctor / dtor 0x0053C94A / 0x0053C965 (0x0053CAD9 / 0x0053CAE3); its HEAD object was not inspected beyond a filtered nm; worth a look.
- Staleness: after the mid-session landing, the repo's copies of the six row sources and tests, CTCHeroExperience.h, fable_containers.h,
  CDefPointer.h, CGameDefinitionManager.h, CHeroStatsDef.h and the reloc_bindings / self_symbols lines at every address these runs touch
  equal the worktree's; repo includers of CTCHeroExperience.h 93 rows + 11 tests; ppcheck re-run after it: same x5.

## Process disclosures
No git (the no-op shim on PATH only for gen/trk.py via gen/trkrun.sh; land_check ran without it). Wrote only under $A. Background job: the
census (PID 907, mine), waited on until it exited; no job left running. LANDING_IN_PROGRESS appeared once mid-session (the census and the
hs compiles waited). Context ran out before scope 3.
