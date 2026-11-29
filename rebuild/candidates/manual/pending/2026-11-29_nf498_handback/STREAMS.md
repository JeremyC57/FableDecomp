# NF498 (2026-11-29): the measured stream table (Phase 0 of NAMING_QUEUE_PLAN.md)

Snapshot: the tracker (`tools/ns498.py` = naming_status.py with git turned off) on the working tree at HEAD **453dafb731**
(`work/st_453`): 64,204 addresses, **21,499 open**. Every open address falls in exactly one stream, assigned in this order: G, B, A,
A2, F, C1, C2, C3, E, D, C4, X (`tools/fam_base.py stream_of`). The per-family rows are in `FAMILIES.tsv`.

All readiness numbers are **name-level screens**: what the tracker, the T3 queue, the locks and the PDB type set can show. A "ready"
row can still fail its census or objgate. "live" means "not shown stale". The T3 audit did not check whether a later ruling answered
a line's reason, so the port-line counts rest on the original agents' verdicts.

## The table
| Stream | Plan estimate | Measured | Name-level screen | Ready now (by that screen) |
|---|---:|---:|---|---:|
| A. T1 caller respells | 1,704 | 1,702 | 901 a live T3 line names the binder as a port; 441 the binder row is held; 253 data targets (198 `??_7`); 44 the binder spells a made-up scope or type; 3 census / header | **60** (66 once the stale T3 lines close) |
| A2. T2 self-access | (not listed) | 27 | 25 behind a live T3 line | **2** |
| B. RTTI emission | 2,302 + 98 | 2,302 (the 98 conflicts are in G) | 917 the RTTI name is `??_G` / `??_E` (the fix makes a vtable appear: R487-1 stop); 595 a live T3 line; 259 the self's class is made up (a class move onto a header); 23 the self is under another real class | **508** member renames inside the right class |
| C1. CCountedPointer | ~800 | 843 | 718 identity (692 standin instances); 105 small units; 20 T3 | not screened |
| C2. STL instances | ~1,750 | **2,486** | 2,212 identity (the element type unknown); 188 units; 75 T3 | not screened |
| C3. Invented templates | ~880 | 765 | 645 shared made-up names (AutoTinyCountedHandle::Reset 279, CIVCP::Release 157, List::Clear 74, Slot::VecDel 46, ...); 115 identity | 0 (one identity ruling each, `SHARED_NAMES.md`) |
| C4. Engine function templates (new) | not in plan | 217 | 209 identity (`??$GetDef` / `Transfer` / `GFSerialise*`: the template argument) | 0 |
| D. Placeholder and unclassed | ~5,200 | **6,219** | 4,893 identity; 1,114 shared made-up names (`_$E1` 485, `_Compare@8` 89, `_Forward` 45, ...); 212 T3 | 0. But 349 `_$E1` and 33 `_$E2` are counting, not identity (R498-2) |
| E. split_fixable units | 2,554 | 2,183 here (2,554 split_fixable T3 in all; 371 sit in C / F) | 496 the self's class is made up (a header port); 328 a live T3 line; 99 the self is under another real class; 16 a binder spells a made-up type | **1,244** member renames inside the right class |
| F. libpk / GameCODA | unknown | **2,957** (0x00C086C0..0x00C89C10) | 2,583 identity; 350 shared names; 24 T3 | 0. The SDK matches 79 agree_unverified names (`UNVERIFIED_TRIAGE.tsv`) |
| G. Class rulings | 43 + 98 + wchar_t | 141 (43 split_pdb_multi + 98 rtti_conflict) | `MULTI_PDB.md`: 26 plausible folds (structural / named forwarder), 13 to check, 2 identity conflicts, 1 wrong binder, 1 alias | 0 before R498-5 |
| X. Real class, unknown member (new) | not in plan | 1,657 | 1,259 identity; 317 shared names; 81 T3 | 0 |

Not scheduled: agree_descriptive 2,024; agree_unverified 4,029, which is triaged in `UNVERIFIED_TRIAGE.tsv`.

## What changes in the plan
1. **Stream A is 60 ready addresses, not 1,704.** Most of A is port work:
   - 901 addresses have a binder named by a live T3 port line (a stand-in class / type, STL stand-in, census);
   - 441 have a binder that is itself a T3 address;
   - 253 are vftable / data targets, whose spelling follows the binder TU's class model.

   A T1 wave should take `T1_READY.tsv` (60 targets / 60 caller rows: 50 + 10) and the 2 free T2 rows, then stop: expect about 60, not
   1,700.
2. **B and E carry the volume, but less than their unit counts suggest.**
   - B: 508 are member renames inside the right class. 917 are deleting destructors, which make a vtable appear (R487-1: land the
     class move alone, book the flip as T3). 259 are class moves onto a header.
   - E: 1,244 member renames. 496 + 99 are class moves.
   - So the scripted pool is about 1,750 (508 + 1,244), not 3,500.
   - The class-move parts (755 in B + E) belong to the header lane first.
3. **C2 is larger than estimated and D larger again (6,219).**
   - Both are identity work.
   - D's biggest shared name (`_$E1`) is a tracker counting artefact: the name is TU-local. The tool decision is R498-2: 382 addresses
     with no row edits.
4. **F has a size now: 2,957.** The SDK gives few direct names, so the libpk pass is order / size matching, as planned.
5. **Two streams the plan lacked:** C4 (217) and X (1,657). Both are identity research.
6. **The T3 queue holds closed work.**
   - Of 3,940 lines, 408 are stale. 304 of those are binder / census lines safe to close: no false ones in the samples.
   - The other 98 need a look: 2 of 20 sampled were false.
   - 392 more are `check` (`T3_AUDIT.tsv`).
   - Closing the stale lines frees 6 T1 targets.
7. **Item 2 (RTTI) changes no tracker count.** naming_status.py does not read rtti-vtables.tsv, and the regenerated file is
   byte-identical. The full slot list is what R488-3 / R490-4 need (`rtti/README.md`).
