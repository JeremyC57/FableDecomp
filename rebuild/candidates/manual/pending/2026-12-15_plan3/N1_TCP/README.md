# Plan 3 kit N1_TCP: ~CTCParamsBase and ~CTCParamsPhysicsBase get their own retail bodies, 0x0069EEB0 and 0x0069EEC0; their six binders call ~CBaseClassNonCopyable through the shared header

Staged and gated; nothing landed. **Land N1_TCP0 directly before this kit** (it ports 0x0069F2B0, the thin rows' parent; this kit was gated on origin plus N1_TCP0 applied, `logs/GATED_AT.txt`). PLAN3 N1 round 4, items 1 and 2: the forwarder check for the 0x0099A300 binders, and the
CTCParamsBase / CTCParamsPhysicsBase placement pilot. The pilot is the only placement approved, under the EXTRA_RULES ruling "Forwarder
placement and the unlisted jmp bodies". The coordinator's answers of 2026-12-15 (Q1 and its conditions 1-5) are folded in.

## What the kit does
- **2 new rows**, Option S thin rows of 0x0069F2B0's unit (OPTION_S.tsv). Each has BOUNDS / NEW_ROWS / manifest lines and a
  self-contained test. **The names are one-PDB** (FableWin only; Ego_r has no proc for either, and Ego_d has no `??1` line).
  - 0x0069EEB0 `??1CTCParamsBase@@UAE@XZ`: 5 bytes, `jmp 0x0099A300`.
  - 0x0069EEC0 `??1CTCParamsPhysicsBase@@UAE@XZ`: 5 bytes, `jmp 0x0099A300`.
- **The ctor's selection fix, in the same kit** (coordinator Q1 (2)). Both PDBs mark `CTCParamsBase()` compiler-generated.
  - 0x0069EE90 `??0CTCParamsBase@@QAE@XZ` was a user-written NODUPLICATES definition on a row-local model.
  - It is now a thin row of 0x0069F2B0, so its self is the unit's pick-any copy. comdat_cmp against the old copy: the bytes and relocations
    are equal, only the selection differed (1 against 2).
  - 0x0069EED0 `??_GCTCParamsBase@@UAEPAXI@Z` moves with it. It was a thin row of the ctor row's local model and is now a thin row of
    0x0069F2B0. Its self is unchanged.
- **0x0069F2B0** CCreatureAction_UseObject::FinishAction, the thin parent, is ported onto `engine/CTCParamsPhysicsBase.h` by kit **N1_TCP0**
  (objeq_rename PASS, 0 map lines, so the whole object is unchanged). That kit is separate because step 6b reads a parent that is itself a kit
  row as new, not as the landed parent's debt (N1_TCP0 README). So no home here is defined from a row-local model.
- **6 binders** of the implicit destructors are ported in place onto the shared header and proved by LEAFEQ (the graded COMDAT under the map):
  - 0x0083B7F0 CThingVillage::Create, 0x0083BBF0 CThingHolySite::Create, 0x0083C5D0 CThingSwitch::Create and 0x0083DBE0
    CThingPhysicalSwitch::Create.
    - Each one's local CRightHandedSet / CBaseClassNonCopyable / CTCParamsPhysicsBase is replaced by the header, with the existing opt-ins
      `FABLE_RETAIL_CRIGHTHANDEDSET_DEFAULT_IDENTITY` (the inlined axes) and `FABLE_RETAIL_CTCPARAMSPHYSICSBASE_CTOR_BODY` (the params ctor
      stays out of line).
    - `FABLE_RETAIL_CRIGHTHANDEDSET_RIGHT_COMPONENTS` is also set. It only lets the unused inline GetRight compile without C3DVector's
      `operator^`, and changes no emitted code.
    - Map: `??1CTCParamsPhysicsBase@@UAE@XZ -> ??1CBaseClassNonCopyable@@MAE@XZ`.
  - 0x006AC910 CThingPlayerCreature::Create and 0x006E11F0 (the X_006e11f0 stand-in self, unchanged).
    - Their stand-in-namespace physics parameter models (NFactory006ac910 / X_006e11f0) are replaced by `::CTCParamsPhysicsBase`.
    - Map, two pairs each: the namespaced ~CBaseClass / ~CBaseClassNonCopyable `-> ??1CBaseClassNonCopyable@@MAE@XZ`, and the namespaced
      ctor `-> ??0CTCParamsPhysicsBase@@QAE@ABVC3DVector@@ABVCRightHandedSet@@@Z`.
    - 0x006E11F0 reaches the ctor through casts of its stand-in C3DVector / CRightHandedSet. The row already carries a "Fidelity: cast"
      note and a queued C3DVector / CRightHandedSet port.
- **2 copy fixes:** 0x0082D920 CThingBuilding::Create and 0x00833800 CThingAICreature::Create.
  - Their local CBaseClassNonCopyable had a public ctor, so their pick-any `??0CTCParamsBase` copy called `??0CBaseClassNonCopyable@@QAE@XZ`.
    That copy was DIFFERENT from the home.
  - Respelt in place to the PDB access (protected, `IAE`): objeq_rename PASS under that one map line.
  - The EXTRA_RULES rule "A home's COMDAT selection fix and DIFFERENT caller copies" needs every copy IDENTICAL before 0x0069EE90 turns pick-any.
- **`reloc_bindings.tsv`, 5 deletes:**
  - `??1CTCParamsPhysicsBase@@UAE@XZ` at 0x0099A300 (binders 0x0083B7F0 and three more, all in the kit);
  - `??1CBaseClass@NFactory006ac910@@UAE@XZ` at 0x0099A300;
  - `??1CBaseClassNonCopyable@X_006e11f0@@UAE@XZ` at 0x0099A300;
  - the two namespaced ctor spellings at 0x006A06E0.

  Every binder of each line is a kit row. The two stand-in namespaces occur in no other landed source. The step 3b text hits are other
  functions of the same `Class::member` text, recorded in RESIDUAL_OK.tsv. **Multi-target before 44, after 44.**
- **self_symbols:** 2 added. Step 3c: 1,028 -> 1,028, widened or new 0.
- **Tracker: 4 moves == EXPECTED_MOVES:**
  - 0x0069EEB0 and 0x0069EEC0 - -> agree_pdb (FableWin only, one PDB);
  - 0x006A06E0 split_fixable -> agree_pdb (both namespaced spellings are gone);
  - 0x0099A300 split_pdb_multi -> split_fixable. `??1CTCParamsPhysicsBase@@UAE@XZ` was its second PDB-style spelling, and 58 binders keep other
    placeholder spellings.
- **PK_DEBT.tsv** (4 lines): the parent unit's own `?GetPItem@?$CIntelligentPointer@VCThing@@@@QBEPAVCThing@@XZ` copy (5 bytes, NEQ to
  0x00A01B50). It is HEAD debt of 0x0069F2B0. The thin rows' objects are that unit, so comdat_cmp is object-identical to 0x0069F2B0's HEAD copy.
- **VT_ACCEPT.tsv** (0x006E11F0): the owner's vtgate2 verdict loses one of its two HEAD BAD lines.
  - HEAD's stand-in `??_7CTCParamsPhysicsBase@X_006e11f0@@6B@` (no retail vftable found) is gone. The row now declares the params ctor
    0x006A06E0 instead of carrying a noinline body, so it emits no params vftable and no pick-any copy of that ctor or of
    `??0CRightHandedSet@@QAE@ABV0@@Z`. Those two copies would otherwise be new pick-any copies of the NODUPLICATES homes 0x006A06E0 /
    0x0049CF80; step 6b stopped on them in a first build.
  - The leaf is unchanged (LEAFEQ PASS).
  - The other BAD line (the stand-in `CParticleUpdateParameters` vftable) is unchanged from HEAD (`logs/vt_006e11f0.expected`).
- **OWNER_DEFINERS** (21): the landed emitters of the new selves outside the kit, from the copy census, with 0x0069F2B0 among them. Two are
  left out: 0x006A5D90 and 0x00835FD0.
  - Both define `??0CTCParamsPhysicsBase@@QAE@ABVC3DVector@@ABVCRightHandedSet@@@Z` (the 0x006A06E0 self) NODUPLICATES, which is an
    LNK2005 of HEAD's owner link as well.
  - With them in, the first try's 7b (`logs/link_try1/`) read "+0069f2b0" as a gained definer of that clash. The only change was that the
    `already defined in` object moved from 0083b7f0.obj to 0069ee90.obj (the 0x0069F2B0 unit, now first in link order). The clash itself is
    the same, and the owner link's LNK2005 lines fell from 26 to 4.
  - Their `??1` copies are IDENTICAL (COPY_CENSUS, and 6b's new-self check).
  - Without them, 7b: 23 HEAD lines, 3 new lines, 0 gained.

## Forwarder check 1 (EXTRA_RULES "Forwarder placement and the unlisted jmp bodies")
1. **Implicit or user-written.** In both type dumps (FableWin and Ego_r, `pdbcls.py`), `~CTCParamsBase`, `~CTCParamsPhysicsBase`,
   `~CAFile`, `~CActionBase@CTCScriptedControl` and `~CActionTurnToFacePosition` are "public virtual compiler-generated".
   `~CDataStream` is "public virtual" (user-written; 0x00993B10 keeps its vtable store). `CTCParamsBase()` is also compiler-generated in both.
2. **The compile probe.** A TU on the shared header that passes a CTCParamsPhysicsBase temporary by const reference emits pick-any
   `??1CTCParamsBase` then `??1CTCParamsPhysicsBase`. Each is `e9` to `??1CBaseClassNonCopyable@@MAE@XZ` (retail's 5-byte shape), and the call
   site binds ~CBaseClassNonCopyable directly.
   - So the ported binders emit both `??1` copies.
   - Placement therefore matters (homeless copies otherwise), which is why this pilot gives them their homes.
3. **The copy census** (`logs/COPY_CENSUS.tsv`): every landed object whose source names either class, 151 rows, compiled with the kit applied.
   - The four symbols of the run are defined only pick-any, and all are comdat_cmp IDENTICAL to the 0x0069F2B0 unit's copy:
     `??0CTCParamsBase` 29, `??1CTCParamsBase` 33, `??1CTCParamsPhysicsBase` 33, `??_GCTCParamsBase` 29.
   - The 22 emitters outside the kit are OWNER_DEFINERS (7b links them).
   - Before the two copy fixes, 0x0082D920 and 0x00833800 were the only DIFFERENT copies.
4. **No binder of either `??1` is left at 0x0099A300.** The object census at the tip found four binders of `??1CTCParamsPhysicsBase@@UAE@XZ`
   (0x0083B7F0 / BBF0 / C5D0 / DBE0), plus 0x006AC910 and 0x006E11F0 through stand-ins. All six are kit rows, and `??1CTCParamsBase` had none.

## The placement: the three conditions
| condition | evidence |
|---|---|
| FableWin order | `tcd_particle_emitter.obj` procs 13 `??0CTCParamsBase`, 14 `??1CTCParamsBase`, 15 `??1CTCParamsPhysicsBase` (calls ~CTCParamsBase), 16 `??_GCTCParamsBase`, 19 bytes each for the destructors. Retail: 0x0069EE90 ctor, 0x0069EEB0 jmp, 0x0069EEC0 jmp, 0x0069EED0 ??_G |
| a proven anchor on each side (by vftable, not body) | **0x0069EE90** (agree_pdb): its only vftable store is `mov dword ptr [esi],0x0125C810` at **0x0069EE9A**; 0x0125C810 is RTTI `.?AVCTCParamsBase@@`. **0x0069EED0** (agree_pdb): **vftable 0x0125C810 slot 0** (the pointer at 0x0125C810 itself, rtti-vtables.tsv). Its body is not unique: 0x006A0730, the PhysicsBase ??_G, has the same bytes and callee |
| the VC7.1 unit compile emits them in that order (the second witness) | the 0x0069F2B0 object at catalog flags: `??0CTCParamsBase` (18 B), `??1CTCParamsBase` (5 B), [`??0CRightHandedSet` copy ctor], `??1CTCParamsPhysicsBase` (5 B), `??_GCTCParamsBase` (30 B), then `??0CTCParamsPhysicsBase` (80 B) / `??_GCTCParamsPhysicsBase`. That is retail 0x0069EE90 / EEB0 / EEC0 / EED0 and then 0x006A06E0 / 0x006A0730. The interleaved copy ctors (25 B C3DVector, 43 B CRightHandedSet) have retail homes below 0x0069EE90 (for example 0x0049CF80), so retail discarded this unit's copies |

**0x0069F2B0 is the witness, not necessarily the emitter.** Retail's own emitter of the run is a unit next to creature_action_use:
0x0069EF80 is creature_action_use.obj proc 5, and 0x0069F374 inside FinishAction stores the PhysicsBase vftable inline. Retail also splits
this unit's inline copies, with 0x006A06E0 sitting apart. The adjacent landed rows emit none of these copies: 0x0069EDE0
CEngineInterpolationInfo's ctor and 0x0069EF80 CCreatureAction_SheatheItemToInventory's ctor. So the thin parent is the witness unit
0x0069F2B0 (coordinator Q1 (4)).

**Retail references.** 0x0069EE90, 0x0069EEB0 and 0x0069EEC0 have no call, jmp or pointer anywhere in the image. They are unreferenced
pick-any copies kept by /OPT:NOREF. 0x0069EED0's one reference is the vftable slot.

## Rows touched
| row | file | change | proof |
|---|---|---|---|
| 0x0069EEB0 (new) | `00/69/CTCParamsBase_CTCParamsBase_0069eeb0.cpp` | thin: `#include` of 0x0069F2B0 | regrade RELOCATION_MATCH + test |
| 0x0069EEC0 (new) | `00/69/CTCParamsPhysicsBase_CTCParamsPhysicsBase_0069eec0.cpp` | thin, the same include | regrade + test |
| 0x0069EE90 | `00/69/CTCParamsBase_CTCParamsBase_0069ee90.cpp` | thin of 0x0069F2B0 (was a strong user-written ctor) | LEAFEQ (self unchanged) |
| 0x0069EED0 | `00/69/CTCParamsBase_scalardeletingdestructor_0069eed0.cpp` | thin of 0x0069F2B0 (was a thin row of 0x0069EE90) | LEAFEQ |
| 0x0069F2B0 | `00/69/CCreatureActionUseObject_FinishAction_0069f2b0.cpp` | shared header + INLINE_CTOR, **in kit N1_TCP0** | objeq (0 map lines) |
| 0x0083B7F0 / 0x0083BBF0 / 0x0083C5D0 / 0x0083DBE0 | `00/83/CThing{Village,HolySite,Switch,PhysicalSwitch}_Create_*.cpp` | shared header | LEAFEQ, 1 pair |
| 0x006AC910 | `00/6a/global_Create_006ac910.cpp` | `::CTCParamsPhysicsBase` | LEAFEQ, 2 pairs |
| 0x006E11F0 | `00/6e/CTCDParticleEmitter_Create_006e11f0.cpp` | `::CTCParamsPhysicsBase` | LEAFEQ, 2 pairs |
| 0x0082D920 / 0x00833800 | `00/82/CThingBuilding_Create_0082d920.cpp`, `00/83/CThingAICreature_Create_00833800.cpp` | local base ctor protected | objeq, 1 pair |

No row is at or above 0x00840000. No file is in another pending kit's FILES.tsv (checked at the gate tip), and no shared header changes.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (HDR_AS_HEAD: the 8 binder owners) |
| new rows | catalog 2, manifest 2, oracle 2, bounds 2 |
| tables | 5 deletes; multi-target 44 -> 44 |
| 3c one name, one address | 1,028 -> 1,028, widened or new 0 |
| 3b residual census | 0 (5 text hits recorded in RESIDUAL_OK.tsv) |
| regrade | 12 / 12 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all | 0 NEQ gained (EQ 63; 4 PK_DEBT lines: the parent's GetPItem copy, object-identical to 0x0069F2B0's) |
| vtgate2 | 11 objects, 10 OK, 0x006E11F0 as recorded (VT_ACCEPT) |
| 6b | 0 clashes, 20 HEAD debt; the selection-change check reads the 2 symbols that turn pick-any (`??0CTCParamsBase`, and `??_GCTCParamsBase` with its thin row); new-self check: 4 new selves, 28 defining objects, 28 IDENTICAL pick-any copies |
| row link (Option S) | 1 row object, 0 LNK2005 |
| 7c rename equality | 0x0082D920 / 0x00833800 OBJEQ_RENAME PASS (1 map line) |
| 7d leaf equality | LEAFEQ PASS: 0x0069EE90, 0x0069EED0, 0x006AC910 (2 pairs), 0x006E11F0 (2 pairs), 0x0083B7F0, 0x0083BBF0, 0x0083C5D0, 0x0083DBE0 |
| 7b owner link | 10 owners + 21 definers: LNK2005 gained 0 (HEAD 23 lines, new 3) |
| tracker | 4 moves == EXPECTED_MOVES; 0 addresses gain a spelling |
| last line | `KIT_N1_TCP_GATES_PASS` |

## T3
- **Strike:** the nf308 line for 0x006A06E0 (port of binders 0x006AC910 / 0x006E11F0: "both binders keep the class in a stand-in
  namespace"). Both now bind the PDB ctor through the shared class.
- **No line added.** The 0x0069F2B0 GetPItem copy is HEAD debt, recorded by PK_DEBT. 0x006E11F0's cast note and the queued
  C3DVector / CRightHandedSet port stay as they were.

## Findings
- N1_TCP-1: the shared `engine/CRightHandedSet.h` default branch's inline `GetRight` uses `C3DVector::operator^`, which only the
  `FABLE_RETAIL_C3DVECTOR` branch defines. So `FABLE_RETAIL_CRIGHTHANDEDSET` without a GetRight opt-in does not compile. The kit sets the
  existing component-form opt-in, which emits nothing here. A header round could give the default branch a body that always compiles.
- N1_TCP-2: the gate has no rule that a thin row inherits its parent's HEAD pick-any debt. PK_DEBT lines were needed for the parent's own
  copy. A shared-gate fix: an OPTION_S thin row's gained NEQ that its parent's HEAD object also has counts as HEAD debt.

- N1_TCP-3: `lnk_gained.py` counts a changed `already defined in` object as a gained definer, even when the clash and its strong
  definers are unchanged and only link order moved the first pick-any copy (`logs/link_try1/`). A fix: compare the strong definers, or
  ignore the `already defined in` side when it is a pick-any copy present at HEAD in the same unit.

## Landing
Independent of the other pending kits (no shared file).

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh N1_TCP \
      "land: ~CTCParamsBase and ~CTCParamsPhysicsBase get their retail bodies 0x0069EEB0 / 0x0069EEC0 as Option S rows of FinishAction's unit, the implicit ctor 0x0069EE90 turns pick-any, and six binders call ~CBaseClassNonCopyable through the shared header (PLAN3 kit N1_TCP)" \
      "PLAN3 N1 N1_TCP: 2 new rows (Option S, one-PDB), 2 rows re-parented onto N1_TCP0's unit, 6 binder ports (LEAFEQ), 2 copy fixes, 5 table deletes (multi-target 44 -> 44)."
