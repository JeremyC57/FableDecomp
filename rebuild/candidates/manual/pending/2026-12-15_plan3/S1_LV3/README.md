# Plan 3 kit S1_LV3: CTCCameraPointTrack's factory becomes its static Alloc, and two RTTI-placed members take their PDB virtual selves

Staged and gated by N3 (S1 sweep, round 4). Nothing is landed. This kit holds route-first work items 1 and 2:
- **Item 1:** the 0x004D8264 Alloc self, which waited for S1_SIG4 (landed);
- **Item 2:** the nine unopened letters_virtual lines. Two are built here. The seven Clone rows are read, not built: LEFT `vft_coupled` with T3 lines.

The kit was built with `naming_batch/respell_batch.py` (prep, hand edits, build) and gated by the shared kit gate (stub `land_check.sh`).

- **3 landed rows change**, all below 0x00840000. No header, test or catalog change. No row is made thin, renamed or deleted.
- **Tables:** `reloc_bindings.tsv` gets 2 adds. `self_symbols.tsv` gets 3 replaced lines.
- **3 tracker moves** (`EXPECTED_MOVES.tsv` = the tracker).
- **Scope:**
  - No identity-screen, excl10, K04-K07 or TWO_HOMES_TRIAGE address.
  - No pending N1_* / S2_* kit names these rows (FILES / OWNERS / rows / OPTION_S / staged includes).
  - No rename-map line holds a `??_7` / `??_R` / `??_G` / `??_E` symbol. None of the three objects emits a vftable (vtgate2: 0 objects), before or after.
  - No T3 line names these rows.
- **Includer grep (case-insensitive):** no landed source or test includes any of the three files. include_gate.py: 3 changed paths, 0 includer lines.
- **Census:** HEAD's 0x004D8264 source (changed by S1_SIG4) had no entry in `$S/census/cache`. Its entry was computed with a copy of `census/drv.py` into the lane (`$S/sweep4/cfake`), and prep and build read a lane cache that links the shared one plus that entry. The shared cache was not written.
- **Gated on origin/FullDecomp** c5ed249ca5 (`logs/GATED_AT.txt`). The last line of `logs/land_check.log` is `KIT_S1_LV3_GATES_PASS`.

## The rows (Ego_r + FableWin for every new self)
| row | was | now | proof | how |
|---|---|---|---|---|
| 0x004D8264 | `?CTCCameraPointTrack_Alloc@@YIPAVCTCCameraPointTrack@@J@Z` | `?Alloc@CTCCameraPointTrack@@SIPAVCTCBase@@AAVCThing@@@Z` | OBJEQ_RENAME | S1_ALC1's CTCBase form. The free stand-in becomes the class's static factory, which returns the new component as its CTCBase (offset 0). The owner reference goes straight to the registered `CThing&` constructor S1_SIG4 bound, so the constructor binding is unchanged. The `// Leaf:` line follows the self. |
| 0x004FB2B0 | `?DrawGetDimensions@CWorldMap@@QAEXPAUSDimensions@@@Z` | `?DrawGetDimensions@CWorldMap@@UBE?AVC2DBoxI@@XZ` | LEAFEQ (30 B, 0 relocations) | See the notes below the table. |
| 0x00698430 | `?IsLineOfSightToPos@CGameCameraManager@@QAE_NPBX@Z` | `?IsLineOfSightToPos@CGameCameraManager@@UBE_NABVC3DVector@@@Z` | OBJEQ_RENAME | The virtual replaces the model's `void* __vftable` data member, so the vptr takes the same 4 bytes and every member keeps its offset. The parameter is `const C3DVector&`, forward declared, and passes on as `&pos`, the same pointer. The member is const. The `CTools::IsLineOfSightFiltered` call keeps its landed binding through `const_cast`: 0x00877C40 has no PDB name and three spellings, so that binding is not this line's work. |

**0x004FB2B0 in detail:**
- The row includes `engine/C2DBoxI.h` for the return type, with opt-ins `FABLE_RETAIL_C2DBOXI` and `FABLE_RETAIL_C2DBOXI_COPY`. These give the memberwise user copy constructor: FableWin.pdb `??0C2DBoxI@@QAE@ABV0@@Z`, debug 0x018B1BF0; Ego_d also lists it.
- The landed CWorldMap.cpp row 0x004FC4D0 returns its box through the same copy constructor.
- With the implicit copy, VC7.1 copies through esi and the function is 36 bytes against retail's 30. That was measured on the first build round of this kit, which proved it with OBJEQ only and failed.
- `this` is the CIDrawWorldMap view (+0x04 in CWorldMap; `engine/CWorldMap.h`), so the box at +0x58 is CWorldMap::Area, which sits at +0x5C in the header's retail branch.
- The local `struct SDimensions` stand-in is gone. The row keeps its existing local CWorldMap model (in-place respell, PLAN3 rule). Porting it onto `engine/CWorldMap.h` stays in the header queue.
- The object now also emits the pick-any copy constructor (see Copies below). OBJEQ therefore sees one more section, and the proof is the leaf compare.
- The row's test is unchanged and not staged. It is the landed behaviour test, and it does not include the row.

Each row carries a `// Naming (N3 S1_LV3)` comment.

## Copies
- 0x004FB2B0 gains one no-home pick-any copy, `??0C2DBoxI@@QAE@ABV0@@Z` (31 B, no relocations). The graded leaf does not reach it, because it is inlined, so the gate lists it and does not stop (`logs/NOHOME_gained.txt`).
  - comdat_cmp against the landed CWorldMap.cpp row 0x004FC4D0's copy: **IDENTICAL**.
  - `$S/orphan_cache` shows 34 landed objects that define the symbol. The 34-byte FORCEINLINE copy of 0x00537776 (`FABLE_RETAIL_C2DBOXI_COPY_FORCEINLINE`) was already DIFFERENT before this kit.
- No other copy is gained or changed. NEQ 0 (NEQ_AMBIG included). No COMDAT selection changes.
- **Coordinator interim 6b rule** (N4_TOOLS3 is at the tip, 28c9df40d3; done by hand as well). For the three new selves, `$S/orphan_cache` holds no definer (`D`).
  - Two landed rows already reference the PDB spellings (`U`): 0x004EE23F binds `?Alloc@CTCCameraPointTrack@@...`, and 0x0069AE80 binds `?IsLineOfSightToPos@CGameCameraManager@@UBE...`.
  - The rows' selves now agree with those binders.
  - The gate's new-self check read 7 candidate objects: 0 define a new self.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| include gate (step 1) | 3 changed paths, 0 includer lines |
| header policy | 3 staged sources, 0 gained warnings, 0 notes; HDR_AS_HEAD 2 rows (0x004FB2B0 / 0x00698430 carry their HEAD local models) |
| tables | 2 adds, misses 0; multi-target 44 -> 44, none new; self_symbols 3 replaced; 2+-address symbols 1027 -> 1027 |
| 3d orphans | 3 symbols lose their last address (the three old selves); 502 landed candidate objects; 0 define or reference any |
| 3b residual binders | 0 |
| regrade | 3 / 3 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | EQ 0, NOADDR 1, NEQ 0 gained; debt copies changed 0 |
| no-home copies | 0 stopping, 1 listed (unreached), 0 booked |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes, 0 HEAD debt, 0 selection changes; new-self check 3 selves, 7 candidates, 0 define them |
| 7c / 7d | OBJEQ_RENAME PASS 0x004D8264, 0x00698430; LEAFEQ PASS 0x004FB2B0 (30 B) |
| owner link 7b | 3 owner objects: 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 3 moves = EXPECTED_MOVES; no address gains a spelling outside it |
| 8b | 7 T3 lines added |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 1 listed (0x004FB2B0's `??0C2DBoxI@@QAE@ABV0@@Z`, unreached, IDENTICAL to 0x004FC4D0's), 0 booked.
- Orphan census: 3 symbols, 502 candidates, 0 definers or referrers. Every old self has a census line.

**LNK2005, kept apart from LNK1169:** 0 and 0 (HEAD 0 and 0). **Multi-target before / after:** 44 / 44. 0x004D8264 and 0x00698430 go from 2 spellings to 1 (their binders 0x004EE23F / 0x0069AE80 already used the PDB names); 0x004FB2B0 keeps 1.

## Tracker moves (3)
- **split_fixable -> agree_pdb (1):** 0x004D8264.
- **rtti_identified -> agree_pdb (2):** 0x004FB2B0, 0x00698430.

## The seven Clone rows: read, not built (LEFT `vft_coupled`, N1; 7 T3 lines)
The rows are 0x006DFCB0, 0x006F8390, 0x006F8500, 0x006F8830, 0x006F88E0, 0x0074DF80 and 0x007F06D0. All seven targets are Ego_r + FableWin `?Clone@<C>@@UBE|EBEPAVCCreatureActionBase@@XZ`.

Why they are not built:
- Each local model has one stand-in virtual (`v00`) and a non-virtual Clone.
- The inlined implicit copy stores the class vftable, so the object emits a one-slot `??_7`. The HEAD verdict is GATE2 BAD: slot 0 is `v00`, against the deleting destructor.
- `rtti-vtables.tsv` places every one of these Clones at **slot 11**. The virtual letter would add slots 1..11, which are new BAD lines. That is not the improvement-only shape, so these rows are `vft_coupled` for N1 and no VT_ACCEPT is asked for.

Per-row notes:
- 0x0074DF80 and 0x007F06D0 also emit their base's `??_7`.
- For 0x006F8390, 0x006F8500 and 0x006F8830, the slot-0 want is a free `_scalar_deleting_destructor` stand-in, which is N1 E1 ground.
- These classes have engine headers: CCreatureAction_ShowTrophy, CCombatAction_GenericStrikeResponseBase, CCombatAction_StrikeResponseScorpionKing, CCreatureAction_BanditKingGetHit, CCombatActionBase, CCreatureAction_UndeadRiseUp / RiseUp and CCombatAction_GenericStrikeResponseKnockdownRecover{Base,FromDeath}.

This follows S2_LV1's precedent (Clone header ports, read, not built). `T3_PORT_QUEUE.tsv` had no line for these rows or classes' Clones, and N1_E1SP's action-family line does not cover them.

## Rate per kind (this kit)
| kind | lines | passed | failed (T3) | LEFT | unopened |
|---|---|---|---|---|---|
| other (a) Alloc selves | 1 (0x004D8264) | 1 | 0 | 0 | 0 |
| letters_virtual | 9 (round 3's unopened) | 2 | 0 | 7 vft_coupled, not built (T3_ADD) | 0 |

After this kit:
- **other (a) Alloc:** 9 of 18 remain, the namespaced classes, held for the nesting kit.
- **letters_virtual:** 0 unopened.

## T3
- **Added (7):** the seven Clone header ports (`T3_ADD.tsv`).
- **Fixed:** none. No line names 0x004D8264, 0x004FB2B0 or 0x00698430.

## S kit
No S kit follows. There is no COMDAT selection change and no GetDef / GetSubDef copy change.

## Landing
This kit is independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_LV3 \
      "land: CTCCameraPointTrack's factory becomes its static Alloc, and two RTTI-placed members take their PDB virtual selves (PLAN3 kit S1_LV3)" \
      "N3 S1 kit (round 4, items 1-2): 0x004D8264 becomes the Ego_r + FableWin ?Alloc@CTCCameraPointTrack@@SIPAVCTCBase@@AAVCThing@@@Z; 0x004FB2B0 CWorldMap::DrawGetDimensions becomes the const virtual returning C2DBoxI (memberwise copy opt-in of engine/C2DBoxI.h, LEAFEQ 30 B); 0x00698430 CGameCameraManager::IsLineOfSightToPos becomes the const virtual taking const C3DVector& (OBJEQ_RENAME). 2 table adds; 3 tracker moves (0x004D8264 split_fixable, 0x004FB2B0 / 0x00698430 rtti_identified -> agree_pdb); 1 unreached no-home C2DBoxI copy-ctor copy, IDENTICAL to 0x004FC4D0's; 7 T3 lines for the slot-11 Clone header ports (vft_coupled, N1)."
