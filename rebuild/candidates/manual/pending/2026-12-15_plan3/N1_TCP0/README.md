# Plan 3 kit N1_TCP0: CCreatureAction_UseObject::FinishAction (0x0069F2B0) takes the shared CTCParamsBase / CTCParamsPhysicsBase classes; its object is unchanged

Staged and gated; nothing landed. PLAN3 N1 round 4. This kit is the first half of the CTCParams pilot. **Land it directly before N1_TCP,
with nothing between them.** N1_TCP makes four rows of the 0x0069EE90..0x0069EED0 run Option S thin rows of this unit, and N1_TCP is
gated on a tree with this kit applied.

## Why it is a kit of its own
The shared gate's step 6b counts the parent unit's HEAD copies as HEAD debt of its thin rows only while the parent is not itself a row of
the kit (`strongdef_check.py`: `par[a] not in rows`). The 0x0069F2B0 unit already carries, at HEAD, pick-any copies of the NODUPLICATES selves
`??0CRightHandedSet@@QAE@ABV0@@Z` (0x0049CF80) and `??0CTCParamsPhysicsBase@@QAE@ABVC3DVector@@ABVCRightHandedSet@@@Z` (0x006A06E0). So with
this port inside N1_TCP, step 6b reads those copies as new against the re-parented thin rows 0x0069EE90 / 0x0069EED0 and stops. Landed first,
the port leaves those copies as the landed parent's debt, which is what they are. N1_TCP finding N1_TCP-2 proposes the shared-gate fix.

## The row
| row | file | change | proof |
|---|---|---|---|
| 0x0069F2B0 | `00/69/CCreatureActionUseObject_FinishAction_0069f2b0.cpp` | the local CRightHandedSet / CBaseClassNonCopyable / CTCParamsBase / CTCParamsPhysicsBase models replaced by `engine/CTCParamsPhysicsBase.h` with the existing `FABLE_RETAIL_CTCPARAMSPHYSICSBASE_INLINE_CTOR` opt-in (this TU expands the params ctor in place, the 0x0125C818 store at 0x0069F374); CCharString and the other local views unchanged | objeq_rename PASS with 0 map lines: the whole object equals HEAD's, section for section |

No table, self, manifest or header change. No tracker move (EXPECTED_MOVES empty).

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 0 gained warnings (HDR_AS_HEAD 0x0069F2B0) |
| regrade | 2 / 2 MATCH or RELOCATION_MATCH with test PASS (the row and its includer census) |
| pk_all | 0 NEQ gained (EQ 5) |
| vtgate2 | 1 object, OK |
| 6b | 0 clashes, 3 HEAD debt |
| 7c rename equality | OBJEQ_RENAME PASS (0 map lines, 14 sections, 25 symbols) |
| 7b owner link | 0 LNK2005 gained |
| tracker | 0 moves == EXPECTED_MOVES |
| last line | `KIT_N1_TCP0_GATES_PASS` (origin 2f84bce328) |

## T3
No line struck or added. The row keeps its other local views (CCharString, CThing, CBaseIntelligentPointer), as at HEAD.

## Landing
Land it directly before N1_TCP, with nothing between them.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh N1_TCP0 \
      "land: CCreatureAction_UseObject::FinishAction takes the shared CTCParamsBase / CTCParamsPhysicsBase classes, object unchanged (PLAN3 kit N1_TCP0)" \
      "PLAN3 N1 N1_TCP0: 1 in-place port onto engine/CTCParamsPhysicsBase.h (objeq 0 map lines), 0 table changes, 0 tracker moves."
