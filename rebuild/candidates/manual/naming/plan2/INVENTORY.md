# PLAN2 inventory: every open naming address in one work category (2026-11-30)

**Pinned to:** the tracker run in this folder (`trk/`, `rec.json`) on the working tree at commit `0b668bb5c9` (NF524 I1 landed; agree_pdb
32,040). NF525, NF526 and HP30 move these counts while they land; rerun `tools/classify.py` on a fresh rec dump to refresh.

**Files**
- `INVENTORY.tsv`: one line per open address (21,087), with its category and the overlay columns below.
- `ROWS.tsv`: one line per row to edit (20,099), with the addresses that edit closes and the headers involved.
- `OUTSIDE.tsv`: the addresses outside OPEN.tsv that still carry naming work (5,421), with a `group` and a `package` column (the
  selector for the section 5 lines).
- `HIDDEN_SLOT_EXPOSURE.tsv`: the HP27 sandbox slot pairs whose target is counted done today (2,917 pairs).
- `T3_STALE_CANDIDATES.tsv`: 424 T3 lines that name no open address and no binder of one.
- `tools/classify.py` (categories and overlays), then `tools/package.py` (adds the `package` column, PLAN.md's selector), then
  `tools/report.py` and `tools/mkinv.py` (the tables below). Run them in that order on a fresh rec dump.

## 1. The denominator

| Status | Addresses |
|---|---:|
| split_fixable | 4,119 |
| rtti_identified | 2,170 |
| rtti_conflict | 98 |
| split_pdb_multi | 45 |
| standin | 8,424 |
| split_unknown | 6,231 |
| **open (OPEN.tsv)** | **21,087** |

- By tier: T1 1,733 + T2 27 + T3 19,282 + 45 untiered (split_pdb_multi) = 21,087.
- By name evidence: **6,432 have a PDB target** (6,387 one name, 45 two names) and can only end as agree_pdb. **14,655 have none** and
  end as agree_std (STL and compiler-generated) or as registered best guesses.
- Not in the 21,087, and kept apart in section 5: agree_unverified 3,716, unmeasured 17, and the hidden slot exposure.

## 2. The categories (first match wins, in the order of `category()` in `tools/classify.py`)

The category is the fix the address needs. Reservations, holds, debt and in-flight work are overlay columns, never categories, so the
sums cannot break. The package of each address is in the crosstab of section 3. The two "first-pass" columns are what one pass over the category should close at the cited rate; the rest of the
category is its second pass (holds, header items). Where the basis says "guess", no batch of that shape has been measured.

| category | open | fix needed | end state | ceiling agree_pdb | first-pass agree_pdb | first-pass agree_std / descriptive | basis of the rate |
|---|---:|---|---|---:|---:|---:|---|
| A1a_caller_access | 29 | respell the wrong caller(s): access / virtual letters in the caller's class model | agree_pdb | 29 | 9 | 0 | guess; T1 gave 3 rename-only rows over two rounds (NF521 / NF522), ports 14 of 18 (NF524) |
| A1c_caller_standin_class | 271 | port the caller's stand-in class model onto the real class (header) | agree_pdb | 271 | 136 | 0 | NF524 14 of 18 on screened rows, discounted for the unscreened census (571 needs_port) |
| A1d_unlanded_fn_or_data_callers | 85 | respell callers of a function / datum with no landed row | agree_pdb | 85 | 26 | 0 | guess (no measured batch of this shape) |
| A1o_caller_other | 945 | port / respell the wrong caller(s); name or scope differs | agree_pdb | 945 | 472 | 0 | as A1c |
| A1s_caller_signature | 178 | retype the callee declaration in the caller's model | agree_pdb | 178 | 89 | 0 | as A1c; class-type retypes are ports (R491-4) |
| A1v_vftable_binder_models | 225 | port the vftable emitter (ctor / dtor row) so it emits the PDB `??_7` | agree_pdb | 225 | 90 | 0 | guess; same edit as the emitter ports (HP25 / HP26 / HP28 units, 1-6 a round) |
| A2_self_letters | 27 | self access letters (Q/A/I, const) with every caller model | agree_pdb | 27 | 3 | 0 | access route 0 of 64 (NF504); 25 of 27 behind T3 lines |
| B1_emit_same_class_dtor | 200 | emit `??_G` / `??_E` from the header class (HP29 / NF526 shape) | agree_pdb | 200 | 140 | 0 | HP29 15 of 15 where the header emits it; HP30 screen: 56 yes, 161 opt-in, 12 no of 240 |
| B1_emit_same_class_member | 465 | respell the self as the RTTI-named virtual of its own class (port onto the header) | agree_pdb | 465 | 326 | 0 | NF524 14 of 18 (78%) |
| B2_emit_class_move_dtor | 751 | move the free-function / stand-in deleting destructor into the header class | agree_pdb | 751 | 451 | 0 | HP29 15 of 15 on already-emitting headers; HP30 opt-in share unmeasured |
| B2_emit_class_move_member | 754 | port the row from a stand-in class / free function onto the header class | agree_pdb | 754 | 528 | 0 | NF524 14 of 18 (78%); generators 15 of 855 (HP6) |
| C1_countedpointer_instance | 719 | derive the pointee type, respell as CCountedPointer<T>::member | agree_pdb (one-PDB) else descriptive | 180 | 180 | 539 | guess; the drawer DeleteData / Reset rows (NF515-NF523) closed 2-4 a round by hand |
| C2_stl_instance | 2260 | unify callers on the std instance (element type proof), self already std in 1,795 | agree_std | 0 | 0 | 1130 | guess; no measured batch; binder edits are ports per the T1 census |
| C2s_stl_standin | 1345 | replace the stand-in container (CRetailVector / list_T_ / CRetailTree) by the STLport instance | agree_std | 0 | 0 | 471 | guess; HP19 / HP20 LowerBound copies EQ 1 per round |
| C3_invented_template | 760 | one identity ruling per shared made-up template, then a generated respell | agree_pdb or descriptive | 152 | 152 | 608 | guess; 645 share 6 names (NF498 SHARED_NAMES.md) |
| C4_engine_fn_template | 218 | template argument from the caller; self already `??$` in 187 | descriptive (PDB has no instance) or agree_pdb | 22 | 22 | 196 | guess |
| D0_unlanded_vftable_or_datum | 711 | names follow the emitter row's class model (vftable / datum of a stand-in class) | descriptive; 21 have RTTI + PDB | 21 | 21 | 690 | rtti-vtables-full join: 21 of 307 vftable targets carry an RTTI class with a PDB `??_7` |
| D1a_static_initializer_E | 461 | tracker anchor rules (R498-2, R501-1, R502-4/5); no row edit | agree_std | 0 | 0 | 277 | R498-2 78 + R501-1 28 + R502-4 15 closed; NF501: 121 of 253 wait on their datum |
| D1b_tail_thunk | 269 | thunk rule anch_th (NF505) + thunk units | agree_std | 0 | 0 | 134 | NF503 5 units, NF504 +6, NF505 +15 |
| D1c_eh_unwind_funclet | 731 | tracker rule: a funclet thin row has no name of its own; status follows the rule, not the parent's self | agree_std (ruling RP-1) | 0 | 0 | 731 | 768 rows are `// EH unwind funclet @` thin rows of a parent TU (sampled); no PDB public symbol exists for a funclet |
| D2_placeholder_class | 3122 | one research pass (object order / size, callers); else a registered best guess | descriptive | 156 | 156 | 2966 | R497-1 / R502-4 object-order closes: 2-15 a round |
| E1_self_rename_same_scope | 50 | rename the self inside its class (+ callers as a unit) | agree_pdb | 50 | 30 | 0 | NF505-style respell units; guess |
| E1_self_retype_same_name | 561 | retype the self's parameters / return to the PDB types (+ callers as a unit) | agree_pdb | 561 | 224 | 0 | nf491 87 rows on the easy families; gen499 63 of 1,244 on the residue; class-type retypes are ports |
| E2_self_class_move | 1125 | port the self from a stand-in class onto the header class | agree_pdb | 1125 | 788 | 0 | NF524 14 of 18 |
| E3_self_template_instance | 623 | respell the self as the PDB template instance (CCountedPointer / CArray / std / GetDef) | agree_pdb | 623 | 249 | 0 | guess; drawer DeleteData rows 2-4 a round; GetSubDef pilot 1 |
| F_libpk_coda | 2966 | match CODAApi.lib members by order and size; else registered | descriptive | 89 | 89 | 2877 | SDK matched 79 names (R498-6); 2,583 identity |
| G1_pdb_multi_ruling | 45 | compile both PDB-named bodies; equal -> fold_list.tsv (R498-5), else identity | agree_pdb | 45 | 25 | 0 | NF498 MULTI_PDB.md: 26 plausible folds of 43; one landed (0x00A01C10) |
| G2_rtti_conflict_fold_proof | 75 | prove the derived `??_G` folds onto the base body (both PDB names) -> fold_list.tsv | agree_pdb | 75 | 38 | 0 | guess; fold tool 0 of 44 on another shape (NF503), 1 of 1 by hand (R501-3) |
| G3_rtti_conflict_class_unit | 23 | destructor / virtual letter class unit on the header (R507-2) | agree_pdb | 23 | 12 | 0 | HP20-HP24 pairs: 2 a round |
| X_real_class_unknown_member | 1093 | one research pass in the class's PDB object; else registered | descriptive; PDB by order where unique | 109 | 109 | 984 | CheckForRod (NF504 +2), Swizzle twins (HP10) |
| **total** | **21087** | | | **7161** | **4365** | **11603** | |

- Ceiling: for the PDB-target categories it is the whole category (a best guess never goes over a known PDB name). For the others it is
  the first-pass figure, because no PDB name is known yet.
- First pass in all: 4,365 agree_pdb + 11,603 agree_std / descriptive = 15,968 of 21,087. The other 5,119 are the expected holds of a
  first pass; they stay in their category for a second pass.
- **The 4,365 is a guess with a wide range.** The port categories (B1, B2, E2: 3,295 addresses) use NF524's 14 of 18 and NF525's 4 of
  4, which were rows pre-screened from slot evidence. The nearest unscreened measure is the local-model port pilot (HP7: 12%; HP9: a
  ceiling of 53 of 252). At 12% those categories give 395 instead of 2,231, and the first pass gives about 2,530. The first batch of
  each package is the measurement.
- The PDB-target total is 6,432: A 1,760, B 2,170, E 2,359, G 143.

## 3. The arithmetic, per status and per overlay

**Category x status (sums to the open total)**

| category | split_fixable | rtti_identified | rtti_conflict | split_pdb_multi | standin | split_unknown | total |
|---|---:|---:|---:|---:|---:|---:|---:|
| A1a_caller_access | 29 | 0 | 0 | 0 | 0 | 0 | 29 |
| A1c_caller_standin_class | 271 | 0 | 0 | 0 | 0 | 0 | 271 |
| A1d_unlanded_fn_or_data_callers | 85 | 0 | 0 | 0 | 0 | 0 | 85 |
| A1o_caller_other | 945 | 0 | 0 | 0 | 0 | 0 | 945 |
| A1s_caller_signature | 178 | 0 | 0 | 0 | 0 | 0 | 178 |
| A1v_vftable_binder_models | 225 | 0 | 0 | 0 | 0 | 0 | 225 |
| A2_self_letters | 27 | 0 | 0 | 0 | 0 | 0 | 27 |
| B1_emit_same_class_dtor | 0 | 200 | 0 | 0 | 0 | 0 | 200 |
| B1_emit_same_class_member | 0 | 465 | 0 | 0 | 0 | 0 | 465 |
| B2_emit_class_move_dtor | 0 | 751 | 0 | 0 | 0 | 0 | 751 |
| B2_emit_class_move_member | 0 | 754 | 0 | 0 | 0 | 0 | 754 |
| C1_countedpointer_instance | 0 | 0 | 0 | 0 | 693 | 26 | 719 |
| C2_stl_instance | 0 | 0 | 0 | 0 | 332 | 1928 | 2260 |
| C2s_stl_standin | 0 | 0 | 0 | 0 | 628 | 717 | 1345 |
| C3_invented_template | 0 | 0 | 0 | 0 | 633 | 127 | 760 |
| C4_engine_fn_template | 0 | 0 | 0 | 0 | 10 | 208 | 218 |
| D0_unlanded_vftable_or_datum | 0 | 0 | 0 | 0 | 341 | 370 | 711 |
| D1a_static_initializer_E | 0 | 0 | 0 | 0 | 461 | 0 | 461 |
| D1b_tail_thunk | 0 | 0 | 0 | 0 | 265 | 4 | 269 |
| D1c_eh_unwind_funclet | 0 | 0 | 0 | 0 | 731 | 0 | 731 |
| D2_placeholder_class | 0 | 0 | 0 | 0 | 1932 | 1190 | 3122 |
| E1_self_rename_same_scope | 50 | 0 | 0 | 0 | 0 | 0 | 50 |
| E1_self_retype_same_name | 561 | 0 | 0 | 0 | 0 | 0 | 561 |
| E2_self_class_move | 1125 | 0 | 0 | 0 | 0 | 0 | 1125 |
| E3_self_template_instance | 623 | 0 | 0 | 0 | 0 | 0 | 623 |
| F_libpk_coda | 0 | 0 | 0 | 0 | 2029 | 937 | 2966 |
| G1_pdb_multi_ruling | 0 | 0 | 0 | 45 | 0 | 0 | 45 |
| G2_rtti_conflict_fold_proof | 0 | 0 | 75 | 0 | 0 | 0 | 75 |
| G3_rtti_conflict_class_unit | 0 | 0 | 23 | 0 | 0 | 0 | 23 |
| X_real_class_unknown_member | 0 | 0 | 0 | 0 | 369 | 724 | 1093 |
| **total** | 4119 | 2170 | 98 | 45 | 8424 | 6231 | 21087 |

**Category x overlay flags**

| category | n | PDB target | unlanded | T3 line on address | HOLDS | debt class | target class has header | row includes it | header text declares member | in flight NF527 (candidates) | in flight NF526 | in HP27 slot sandbox | distinct edit rows |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| A1a_caller_access | 29 | 29 | 0 | 12 | 0 | 5 | 26 | 16 | 23 | 0 | 0 | 0 | 29 |
| A1c_caller_standin_class | 271 | 271 | 0 | 227 | 0 | 48 | 182 | 37 | 134 | 0 | 0 | 1 | 259 |
| A1d_unlanded_fn_or_data_callers | 85 | 85 | 85 | 5 | 1 | 6 | 50 | 0 | 6 | 0 | 0 | 0 | 170 |
| A1o_caller_other | 945 | 945 | 0 | 842 | 1 | 105 | 561 | 181 | 433 | 0 | 0 | 9 | 1229 |
| A1s_caller_signature | 178 | 178 | 0 | 144 | 0 | 23 | 128 | 51 | 90 | 0 | 0 | 2 | 172 |
| A1v_vftable_binder_models | 225 | 225 | 225 | 0 | 0 | 15 | 201 | 0 | 0 | 0 | 0 | 0 | 245 |
| A2_self_letters | 27 | 27 | 0 | 25 | 0 | 6 | 26 | 0 | 21 | 0 | 0 | 0 | 27 |
| B1_emit_same_class_dtor | 200 | 200 | 0 | 4 | 0 | 12 | 177 | 0 | 61 | 26 | 17 | 71 | 200 |
| B1_emit_same_class_member | 465 | 465 | 0 | 26 | 0 | 27 | 378 | 11 | 288 | 7 | 0 | 68 | 465 |
| B2_emit_class_move_dtor | 751 | 751 | 0 | 35 | 0 | 23 | 583 | 18 | 160 | 59 | 73 | 338 | 751 |
| B2_emit_class_move_member | 754 | 754 | 0 | 521 | 7 | 125 | 706 | 283 | 501 | 53 | 0 | 168 | 754 |
| C1_countedpointer_instance | 719 | 0 | 0 | 0 | 0 | 0 | 690 | 690 | 0 | 0 | 0 | 0 | 719 |
| C2_stl_instance | 2260 | 0 | 0 | 30 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 2260 |
| C2s_stl_standin | 1345 | 0 | 0 | 29 | 0 | 2 | 12 | 1 | 0 | 0 | 0 | 2 | 1345 |
| C3_invented_template | 760 | 0 | 1 | 2 | 0 | 0 | 59 | 7 | 0 | 0 | 0 | 0 | 761 |
| C4_engine_fn_template | 218 | 0 | 0 | 8 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 218 |
| D0_unlanded_vftable_or_datum | 711 | 0 | 711 | 1 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 1002 |
| D1a_static_initializer_E | 461 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 461 |
| D1b_tail_thunk | 269 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 0 | 269 |
| D1c_eh_unwind_funclet | 731 | 0 | 0 | 0 | 0 | 0 | 1 | 0 | 0 | 0 | 0 | 0 | 731 |
| D2_placeholder_class | 3122 | 0 | 0 | 189 | 0 | 0 | 0 | 0 | 0 | 14 | 1 | 59 | 3122 |
| E1_self_rename_same_scope | 50 | 50 | 0 | 3 | 0 | 15 | 39 | 2 | 25 | 0 | 0 | 0 | 50 |
| E1_self_retype_same_name | 561 | 561 | 0 | 108 | 0 | 90 | 491 | 16 | 412 | 0 | 0 | 2 | 561 |
| E2_self_class_move | 1125 | 1125 | 0 | 178 | 9 | 306 | 1016 | 215 | 707 | 0 | 0 | 13 | 1125 |
| E3_self_template_instance | 623 | 623 | 0 | 103 | 0 | 0 | 163 | 18 | 148 | 0 | 0 | 0 | 623 |
| F_libpk_coda | 2966 | 0 | 9 | 22 | 0 | 12 | 116 | 12 | 0 | 0 | 0 | 0 | 2965 |
| G1_pdb_multi_ruling | 45 | 45 | 0 | 18 | 0 | 2 | 16 | 5 | 0 | 0 | 0 | 1 | 45 |
| G2_rtti_conflict_fold_proof | 75 | 75 | 0 | 71 | 0 | 0 | 74 | 0 | 70 | 0 | 0 | 54 | 75 |
| G3_rtti_conflict_class_unit | 23 | 23 | 0 | 1 | 0 | 3 | 19 | 4 | 18 | 4 | 1 | 7 | 23 |
| X_real_class_unknown_member | 1093 | 0 | 0 | 72 | 1 | 77 | 524 | 12 | 0 | 29 | 0 | 68 | 1093 |
| **total** | 21087 | 6432 | 1031 | 2676 | 19 | 902 | 6238 | 1579 | 3097 | 192 | 92 | 863 | 20099 |

**T1 categories x NF522 census screen (worst binder verdict)**

| category | already_pdb | hdr_unincluded | held_nf523 | held_t3 | needs_port | not_in_census | other | shape_template_or_G | stale | tryable_shape |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| A1a_caller_access | 0 | 0 | 0 | 15 | 13 | 0 | 0 | 0 | 0 | 1 |
| A1c_caller_standin_class | 0 | 9 | 0 | 59 | 108 | 10 | 84 | 0 | 1 | 0 |
| A1d_unlanded_fn_or_data_callers | 0 | 0 | 0 | 0 | 0 | 85 | 0 | 0 | 0 | 0 |
| A1o_caller_other | 15 | 61 | 1 | 198 | 360 | 56 | 240 | 8 | 4 | 2 |
| A1s_caller_signature | 0 | 2 | 0 | 51 | 90 | 1 | 31 | 0 | 0 | 3 |
| A1v_vftable_binder_models | 0 | 0 | 0 | 0 | 0 | 225 | 0 | 0 | 0 | 0 |
| **total** | 15 | 72 | 1 | 323 | 571 | 377 | 355 | 8 | 5 | 6 |

**Calibration: my header text grep (columns) v HP30 compiled verdict (rows), open targets only**

| HP30 | - | n | y |
|---|---:|---:|---:|
| inconclusive | 0 | 5 | 0 |
| no | 0 | 11 | 1 |
| opt-in | 1 | 61 | 8 |
| yes | 0 | 16 | 6 |

**No-PDB tail**

| category | n | standin (one spelling, marker) | split_unknown | of those: a spelling with no stand-in marker exists | of those: that spelling is the self (callers-only unify) |
|---|---:|---:|---:|---:|---:|
| C1_countedpointer_instance | 719 | 693 | 26 | 19 | 0 |
| C2_stl_instance | 2260 | 332 | 1928 | 1907 | 1795 |
| C2s_stl_standin | 1345 | 628 | 717 | 615 | 144 |
| C3_invented_template | 760 | 633 | 127 | 114 | 70 |
| C4_engine_fn_template | 218 | 10 | 208 | 196 | 187 |
| D0_unlanded_vftable_or_datum | 711 | 341 | 370 | 301 | 0 |
| D1a_static_initializer_E | 461 | 461 | 0 | 0 | 0 |
| D1b_tail_thunk | 269 | 265 | 4 | 4 | 0 |
| D1c_eh_unwind_funclet | 731 | 731 | 0 | 0 | 0 |
| D2_placeholder_class | 3122 | 1932 | 1190 | 1095 | 658 |
| F_libpk_coda | 2966 | 2029 | 937 | 743 | 515 |
| X_real_class_unknown_member | 1093 | 369 | 724 | 694 | 544 |
| **total** | 14655 | 8424 | 6231 | 5688 | 3913 |

**T3 lines with no open address and no open binder (424), by unit kind**

| unit kind | lines |
|---|---:|
| port | 102 |
| pick-any debt (copy) | 49 |
| debt | 46 |
| shared-name cluster | 30 |
| standin_alias port | 27 |
| defines an owner Alloc | 17 |
| identity | 14 |
| drectve unit | 12 |
| catalog | 11 |
| identity research | 6 |
| self respell | 5 |
| header edit | 5 |
| held | 4 |
| table | 4 |

**Edit rows that close PDB-target addresses**

| edit rows | addresses | rows closing >=5 | rows closing 2-4 | rows closing 1 |
|---|---:|---:|---:|---:|
| 6193 | 7231 | 25 | 717 | 5451 |

**PDB-target open addresses by target-class header**

| headers | addresses | top 10 | top 50 | top 100 | top 300 | headers with 1 |
|---|---:|---:|---:|---:|---:|---:|
| 1559 | 4820 | 493 | 1162 | 1630 | 2653 | 629 |

**Category x package (the `package` column; PLAN.md selects by it)**

| category | P0 | P1 | P2 | P3 | P4 | P5a | P5b | P6 | P7 | P8 | P9 | P10 | P11 | P12 | P13 | P14 | H | total |
|---|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|---:|
| A1a_caller_access |  |  |  |  |  |  |  |  |  | 29 |  |  |  |  |  |  |  | 29 |
| A1c_caller_standin_class |  |  |  |  |  |  |  |  |  | 271 |  |  |  |  |  |  |  | 271 |
| A1d_unlanded_fn_or_data_callers |  |  |  |  |  |  |  |  |  | 85 |  |  |  |  |  |  |  | 85 |
| A1o_caller_other |  |  |  |  |  |  |  |  |  | 945 |  |  |  |  |  |  |  | 945 |
| A1s_caller_signature |  |  |  |  |  |  |  |  |  | 178 |  |  |  |  |  |  |  | 178 |
| A1v_vftable_binder_models |  |  |  |  |  |  |  |  | 225 |  |  |  |  |  |  |  |  | 225 |
| A2_self_letters |  |  |  |  |  |  |  |  |  |  | 27 |  |  |  |  |  |  | 27 |
| B1_emit_same_class_dtor |  | 17 | 26 |  |  | 131 | 23 |  |  |  |  |  |  |  |  |  | 3 | 200 |
| B1_emit_same_class_member |  |  | 7 |  | 11 | 359 | 87 |  |  |  |  |  |  |  |  |  | 1 | 465 |
| B2_emit_class_move_dtor |  | 73 | 59 |  | 12 | 432 | 168 |  |  |  |  |  |  |  |  |  | 7 | 751 |
| B2_emit_class_move_member |  |  | 53 |  | 260 | 387 | 48 |  |  |  |  |  |  |  |  |  | 6 | 754 |
| C1_countedpointer_instance |  |  |  |  |  |  |  |  |  |  |  |  | 719 |  |  |  |  | 719 |
| C2_stl_instance |  |  |  |  |  |  |  |  |  |  |  | 2260 |  |  |  |  |  | 2260 |
| C2s_stl_standin |  |  |  |  |  |  |  |  |  |  |  | 1345 |  |  |  |  |  | 1345 |
| C3_invented_template |  |  |  |  |  |  |  |  |  |  |  |  |  | 760 |  |  |  | 760 |
| C4_engine_fn_template |  |  |  |  |  |  |  |  |  |  |  |  |  | 218 |  |  |  | 218 |
| D0_unlanded_vftable_or_datum |  |  |  |  |  |  |  |  |  |  |  |  |  |  | 711 |  |  | 711 |
| D1a_static_initializer_E | 461 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | 461 |
| D1b_tail_thunk | 269 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | 269 |
| D1c_eh_unwind_funclet | 731 |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | 731 |
| D2_placeholder_class |  | 1 | 14 |  |  |  |  |  |  |  |  |  |  |  | 3107 |  |  | 3122 |
| E1_self_rename_same_scope |  |  |  |  |  |  |  | 50 |  |  |  |  |  |  |  |  |  | 50 |
| E1_self_retype_same_name |  |  |  |  |  |  |  | 561 |  |  |  |  |  |  |  |  |  | 561 |
| E2_self_class_move |  |  |  |  | 215 | 801 | 109 |  |  |  |  |  |  |  |  |  |  | 1125 |
| E3_self_template_instance |  |  |  |  |  |  |  |  |  |  |  |  | 623 |  |  |  |  | 623 |
| F_libpk_coda |  |  |  |  |  |  |  |  |  |  |  |  |  |  |  | 2966 |  | 2966 |
| G1_pdb_multi_ruling |  |  |  | 45 |  |  |  |  |  |  |  |  |  |  |  |  |  | 45 |
| G2_rtti_conflict_fold_proof |  |  |  | 75 |  |  |  |  |  |  |  |  |  |  |  |  |  | 75 |
| G3_rtti_conflict_class_unit |  | 1 | 4 |  | 3 | 11 | 4 |  |  |  |  |  |  |  |  |  |  | 23 |
| X_real_class_unknown_member |  |  | 29 |  |  |  |  |  |  |  |  |  |  |  | 1064 |  |  | 1093 |
| **total** | 1461 | 92 | 192 | 120 | 501 | 2121 | 439 | 611 | 225 | 1508 | 27 | 3605 | 1342 | 978 | 4882 | 2966 | 17 | 21087 |

**How to read the overlays**
- `t3`: the address is in T3_PORT_QUEUE columns 2 / 3 (2,676 open addresses), so the lander holds its row until the line is pulled
  (T3_PULL.tsv). For a T1 address the row to edit is the caller, not the address: 1,230 T1 addresses carry a T3 line, but only about
  420 have a T3 line on a wrong caller (`wrong_binders.json`).
- `hold`: named in `pending/2026-11-29_research/HOLDS.tsv` (19 open addresses).
- `debt`: the address or its target class is in DEBT_BY_CLASS.tsv (902).
- `in_flight`: NF527 (NF525's 322 `candidate` pairs of the 532 port_onto_header pairs; 192 open addresses), `NF525screen:<verdict>`
  (screened out: t3 109, inherited_slot 29, header_lane 2, folded 2 open addresses; they stay in their category's package), NF526
  (HP30's yes / opt-in pairs; 92 open addresses), HEADER_QUEUE (18).
- `header`, `row_includes_header`, `hdr_declares`: the target class has an engine header; the landed row includes it; the header text
  names the member. The last is a text grep. Against HP30's compiled screen it is weak (calibration table above): of 93 targets my grep
  called "not declared", HP30 found 16 declared plainly, 61 declared under an opt-in macro and only 11 truly missing. Use it to rank,
  never to decide.
- `edit_rows`: the rows an agent edits to close the address (the self; for T1 and unlanded targets the wrong callers).
- `slot_other`: the address is a target in HP27's SLOT_OTHER sandbox.

**What the overlays say**
- Headers do not concentrate: 4,688 PDB-target addresses sit under 1,542 headers; the top 100 headers hold 1,574. A batch is 50 rows
  over 15 to 30 headers, grouped by opt-in macro family and by a landed sibling form, not "one header per batch".
- Edits do not concentrate either: 6,193 edit rows close 7,231 PDB-target address-edits; only 742 rows close two or more.
- Missing header declarations are rare. HP30: 12 "no" in 240 screened pairs (5%). The header lane is a small queue, not a gate.
- No open no-PDB address can close by a records-only line: `standin` means the one spelling carries a stand-in marker, and
  `split_unknown` means the callers disagree. 3,913 split_unknown addresses already have a marker-free self, so their fix is in the
  callers only.

## 4. Categories the tracker does not show

| Hidden or overlay group | Addresses | Where it is counted | Plan package |
|---|---:|---|---|
| T3-reserved open addresses | 2,676 | overlay `t3` | pulled per batch (T3_PULL); 424 stale lines in P0 |
| Held open addresses | 19 | overlay `hold` | each goes with its category's second pass |
| Debt classes | 902 addresses, 475 debt lines | overlay `debt` | P5 header ports retire them |
| Hidden slot exposure, agree_pdb today | 1,585 targets gross (1,966 pairs, 694 emitter rows); HP27's net figure is -1,519 (1,553 leave, 34 arrive, on its own HEAD) | outside OPEN | P7 |
| Hidden slot exposure, agree_unverified / std / descriptive today | 685 / 84 / 19 | outside OPEN | P7 |
| HP27 sandbox coverage | 2,400 of 21,592 input rows compiled | - | P7 sampling step (1,151 prefilter rows next) |

The hidden figures are a **lower bound**: they come from the first 2,400 of the 3,551 rows that witness a `??_7` line. Do not scale
them linearly; the 18,041 `virtual`-text rows are poorer in vftables.

## 5. Outside OPEN.tsv (never mixed into the 21,087)

| Group (disjoint, assigned in this order) | Addresses | Evidence | End | Package |
|---|---:|---|---|---|
| agree_unverified in the funclet block 0x01210A00.. | 601 | source grep: 569 `// EH unwind funclet @` thin rows + 32 `__ehhandler` thin rows | agree_std by RP-1 | P0a |
| agree_unverified, PDB name under other letters (`pdb_letters`) | 278 | NF498 UNVERIFIED_TRIAGE, still unverified today | agree_pdb | P6 |
| agree_unverified, PDB name with other types (`pdb_sig`) | 493 | same | agree_pdb | P6 |
| agree_unverified, PDB name in another scope (`pdb_scope`) | 241 | same (3 include their class header) | agree_pdb | P5a |
| agree_unverified, calling convention / class key (`pdb_cc`, `pdb_classkey`) | 11 | same | agree_pdb | P6 |
| agree_unverified with a PDB slot name | 312 | SLOT_PDB_CLASSES x today's status (HP30: 103 of them yes / opt-in) | agree_pdb | P1 / P2 |
| agree_unverified, libpk / CODA | 388 | address range | registered | P14 |
| agree_unverified, unlanded datum / vftable | 277 | landed = n | follows the emitter's class | P7 / P13 |
| agree_unverified, another source (Anniversary RTTI, FSE, SDK letters) | 30 | triage buckets | agree_pdb or registered | P13 |
| agree_unverified, no hint | 1,085 | triage `none:*` | registered (records only) | P0 records |
| **agree_unverified total** | **3,716** | | | |
| unmeasured | 17 | SUMMARY.md | measured | P0 |

The unverified rows are the cheapest agree_pdb left outside the two in-flight pools: 1,023 have a PDB name one respell away (plus 312 named by a vftable slot), and
they are not T3-reserved as a group.
