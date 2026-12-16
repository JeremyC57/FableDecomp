# Plan 3 kit N1_E1P0: the Text and 2D-viewport primitive-manager constructors leave their destructors implicit, parent-first for their E1 rows

Staged and gated; nothing is landed. PLAN3 E1, N1 round 11, item 3 A (engine family) and C (CEnginePrimitiveManagerText). This kit is the
parents-first half of a two-kit pair, under the coordinator's advisor ruling and EXTRA_RULES "A thin-row parent is ported first"
(N1_TCP-2):
- Both parents carry pick-any copies of symbols with a strong home elsewhere:
  - 0x00BC6B50: `??4CPixelShader@@QAEXABV0@@Z` (home 0x00987E50);
  - 0x00BE1E20: `??0C2DAlphaMaskInfo@@QAE@XZ` (0x00BE2540) and `?Reset@C2DAlphaMaskInfo@@QAEXXZ` (0x00BE24D0).
- Gate 6b counts those as HEAD debt only while the parent is not a kit row, so their thin rows cannot share a kit with the parent edit.
  The N1_CE and N1_E1EN gate runs stopped there.
- The thin rows follow in **N1_E1EN**, gated once this kit lands.

Gated on origin tip aa90404265 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_N1_E1P0_GATES_PASS`.

**Tracker moves: 0** (EXPECTED_MOVES.tsv empty == tracker). 0x00BC7B00, 0x00BC7B20 and 0x00BE25D0 gain no spelling (step 8).

| tracker moves | count |
|---|---:|
| per kit (N1_E1P0) | 0 |

**Result: 2 picked, 2 passed, 0 failed, 0 unopened.**

## The finding (two PDB sources)
Both PDBs' type records (`$S/w23/agentBEH/pdbq/{Ego_r,FableWin}_types.txt`) mark these destructors `public virtual compiler-generated`:
~CEnginePrimitiveManagerText, ~CEnginePrimitive2DViewportManager, ~CEnginePrimitiveManager and ~CEnginePrimitiveRenderUtil (and
~CEngineWaterSettings, ~CEnginePrimitiveChangerManager and ~CEnginePrimitiveManagerParticleGroup for the follow-on).
- Retail's deleting destructors call ~CBaseClassNonCopyable 0x0099A300 directly (0x00BE25D0 and the follow-on rows). The exception is
  Text's, which calls its own implicit destructor 0x00BC7B20; that one tail-jumps to 0x0099A300.
- The derived destructors appear only as 17-19 B FableWin Debug procs, and Ego_r Release has no body.
- The landed parent models declared them out of line, so their `??_G` bound a derived `??1` with no home (N1_E1A MAP_NO_HOME; T3 "thin-row
  callee self first: identity").

## Rows (2 owners, in place; no row, self or table line changes)
| address | change | proof |
|---|---|---|
| 0x00BC6B50 `??0CEnginePrimitiveManagerText@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` | The local CEnginePrimitiveManager model now derives from the shared engine/CEnginePrimitiveRenderUtil.h (opt-in below) and declares no destructor; CEnginePrimitiveManagerText declares none. | LEAFEQ PASS (597 B, 33 relocations, no map). The unit now emits `??1CEnginePrimitiveManagerText@@UAE@XZ` (130 B, EQ at 0x00BC7B20) and `??_GCEnginePrimitiveManagerText@@UAEPAXI@Z` (unchanged, EQ at 0x00BC7B00). |
| 0x00BE1E20 `??0CEnginePrimitive2DViewportManager@@QAE@AAV?$CArray@PAVCEngineScene@@@@@Z` | Adds the opt-ins FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER_IMPLICIT_DTOR (new, below), FABLE_RETAIL_PASS22_PRIMITIVE_IMPLICIT_DESTRUCTORS (existing, engine/CEnginePrimitiveManager.h) and FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR. | LEAFEQ PASS (77 B, no map). Its `??_GCEnginePrimitive2DViewportManager@@UAEPAXI@Z` keeps its bytes and now calls `??1CBaseClassNonCopyable@@MAE@XZ` (0x0099A300, the landed self) instead of `??1CEnginePrimitive2DViewportManager`; it is EQ at 0x00BE25D0. |

- **Local model, not the shared class headers, for 0x00BC6B50.** engine/CEnginePrimitiveManager.h and engine/CEnginePrimitiveManagerText.h
  exist but bring the full 13-slot vtable. With no Text overrides declared, that turns the parent's vtgate2 BAD (the same effect the action
  family showed, FINDINGS N1_E1SP-1). So the local model is edited in place, on the shared base header.
  - Its HEAD text already carries the same SHARED_HEADER_AVAILABLE warnings, so it is listed in HDR_AS_HEAD.txt; 1e: 0 gained warnings.
- **Includers:** none of the 2 parent files is included anywhere (case-insensitive grep; include_gate 0 lines).
- **Tests:** unchanged and self-contained.

## Shared headers (2, guarded opt-ins; FILES.tsv `replace`)
- engine/CEnginePrimitiveRenderUtil.h: `virtual ~CEnginePrimitiveRenderUtil();` sits under
  `#ifndef FABLE_RETAIL_CENGINEPRIMITIVERENDERUTIL_IMPLICIT_DTOR`. Its one FABLE_STATIC_ASSERT_AT is already pinned (AT(110)).
- engine/CEnginePrimitive2DViewportManager.h: `virtual ~CEnginePrimitive2DViewportManager();` sits under
  `#ifndef FABLE_RETAIL_CENGINEPRIMITIVE2DVIEWPORTMANAGER_IMPLICIT_DTOR`. Its FABLE_STATIC_ASSERT_AT lines are already pinned.
- 4b: 200 includers via 21 headers; 2 differ, kit rows only.
- No unlanded pending kit stages either header (grep of every pending FILES.tsv). S2_PMC touched 0x00BC6B50 but has landed.
- The opt-ins are staged in this kit only; the follow-on uses them.
- **T3 exit line added:** n1_e1p0 `0x00BC6B50 0x00BE1E20` "header default". Flip the defaults once every includer is checked, as N1_RS did.

## No-home copies
- **Two TEMPORARY addr: bookings** (NOHOME_BOOK.tsv; both grade EQ in this gate, step 5):
  - `??1CEnginePrimitiveManagerText@@UAE@XZ addr:00bc7b20` (reached through Text's vftable slot 0);
  - `??_GCEnginePrimitive2DViewportManager@@UAEPAXI@Z addr:00be25d0` (a changed debt copy, reached).
  - **Exit: kit N1_E1EN**, where both addresses take these selves as thin rows. That kit lists both lines as strikes for the coordinator,
    since a kit cannot delete a booking.
- **Listed only (unreached, unbooked, 5 B each; coordinator ruling: fine as listed):** `??1CEnginePrimitiveManager@@UAE@XZ` and
  `??1CEnginePrimitiveRenderUtil@@UAE@XZ`, in both parent objects. They are the implicit bases' out-of-line jmp bodies; nothing references
  them.

## Definer census of the emitted copies (round 11, after gating; `logs/DEFINER_CENSUS.txt`)
The kit adds no self, so 6b's new-self check read 0 candidates (the item-1 hole). From the symbol cache:
- `??1CEnginePrimitiveManagerText`, `??_GCEnginePrimitiveManagerText` and `??_GCEnginePrimitive2DViewportManager`: no definer outside the two parents.
- `??1CEnginePrimitiveManager` (landed definers 0x00B47B50, 0x00BBBBC0, 0x00BCE160) and `??1CEnginePrimitiveRenderUtil` (0x00B47B50, 0x00B8C790,
  0x00B8C7C0, 0x00BB6730, 0x00BBBBC0): every copy is pick-any (selection 2) and comdat_cmp IDENTICAL to the P0 copies (5 B, `jmp ??1CBaseClassNonCopyable`).
- The two P0 parents' copies are IDENTICAL to each other. 0x00BC3F30 defines none of them.
- No pending overlap: the two headers and the 11 engine addresses appear only in N1_E1P0 and the landed S2_PMC (tip a6432c51a8).

## Gates (`logs/land_check.log`)
- 1: include_gate 0 lines. 1e: 0 gained warnings. 3: no table lines; 3c 1,027 -> 1,027; 3n bookings added 2; 3d 0 symbols.
- 4: 2 / 2 MATCH or RELOCATION_MATCH with PASS (strict). 4b: 200 includers, only kit rows differ.
- 5: pk_all EQ 4, NOADDR 25, NEQ 0; booked and graded EQ 2; 4 listed; 0 stopping.
- 6: vtgate2 2 / 2 OK (HEAD verdicts unchanged).
- 6b: 0 clashes; 3 HEAD debt (above).
- 7d: LEAFEQ PASS 2 / 2. 7b: **LNK2005 0, LNK1169 0**; gained 0.
- 8: moves 0 == 0; no address gains a spelling.
- **N1_TOOLS3:** NEQ 0, debt changed 1 (the booked ??_G, cleared by its EQ addr booking), 0 stopping; 3d 0 uncleared.
- **Multi-target:** 44 -> 44 (no table change). **Rows at or above 0x00840000:** 2 / 2. **T3 fixed:** none yet (the follow-on fixes them).

## Landing block
Queue subject: `land: the Text and 2D-viewport primitive-manager constructors leave their compiler-generated destructors implicit, parent-first for their E1 thin rows (PLAN3 kit N1_E1P0)`

Body:
> Both PDBs' type records mark ~CEnginePrimitiveManagerText, ~CEnginePrimitive2DViewportManager, ~CEnginePrimitiveManager and
> ~CEnginePrimitiveRenderUtil compiler-generated. 0x00BC6B50 and 0x00BE1E20 now leave them implicit (two new guarded header opt-ins), so
> their units emit ~CEnginePrimitiveManagerText EQ at 0x00BC7B20 and a 2D-viewport ??_G that calls ~CBaseClassNonCopyable as retail does.
> Constructors are LEAFEQ-unchanged. Two temporary addr bookings cover the reached copies until the follow-on kit N1_E1EN makes them thin
> rows. Tracker: 0 moves.
