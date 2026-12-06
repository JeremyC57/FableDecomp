# Landing BEH15 (2026-12-06): the CClass ctor (rsK) and CThing slot 44 with its binders (rs44)

| record | rows | kind |
|---|---|---|
| this (rsK) | 0x00A372D0 `??0CClass@@QAE@AAVCClassFactory@@K_N@Z` (was row-local `??0CClass_Calls@@...`), vftable 0x0129CF60 `??_7CClass@@6B@` (table replace) | port (R522-7) |
| `..._beh15_rs44` | 0x004C78F0 `?IsRenderedThisFrame@CThing@@QBE_NXZ` (Option S owner), 0x004C7BF0 `?IsFrameUpdated@CThing@@UBE_NXZ` (slot 44, thin row), binder 0x0051EAB0 (rename), binder 0x007040E0 (port) | port + rename |

Coordinator checks: header changes all add-only inside new `#ifdef`s that nothing in the repo defines (CClassFactory.h
`FABLE_RETAIL_CCLASSFACTORY_REGISTERALLOCATEDCLASS`, CClass.h `FABLE_RETAIL_CCLASS_CTOR`, CThingObject.h
`FABLE_RETAIL_CTHINGOBJECT_ISFRAMEUPDATED`, NGraphicAppearance_CTCGraphicAppearance.h `FABLE_RETAIL_CTCGRAPHICAPPEARANCE_ISCHANGED`):
removed 0, moved none; BEH15's transitive includer proofs rsK 5,117 same / rs44 409 same. land_check pre PASS x2; land 5, 0 held;
tracker over the round exactly the 5 expected moves (agree_pdb 33,458); pk 0 NEQ; rename stage OK on 0x0051EAB0; witness OK.
Slot line applied: `?Save@CClass@@UAEXAAVCCharString@@@Z` -> 0x00A19AB0 (slot 2 of `??_7CClass`). Skipped: `??_ECClass` (weak alias of
`??_G`; the made-up `CClass_scalar_deleting_destructor` at 0x00A379E0 stays queued for its own respell).
Not applied: the derived `?RemoveFromRenderList@CThingManager@@QAEXPAVCThing@@@Z` line (rs44 HAND_TABLE_CHANGES_not_applied.tsv): the
PDB spelling (Ego_r, landed row 0x0051E000) takes `CThing&`; 0x0051EAB0's local CThingManager model has declared `CThing*` since before
this run (HEAD had it). Queued as `PRIORITY beh16` (port 0x0051EAB0's CThingManager model onto the shared header).

## Rulings on RULINGS_NEEDED.tsv
1. **Confirmed: `IsChanged`, not `WasRenderedLastFrame`.** The inlined query is the public inline
   `?IsChanged@CTCGraphicAppearance@NGraphicAppearance@@QBE_NXZ` (FableWin thing.obj #41, between IsRenderedThisFrame #40 and
   GetUpdatePrimitiveReasons #42); WasRenderedLastFrame is out of line at 0x004BD200 with another body. The brief's name was wrong.
2. **Confirmed: Option S for 0x004C7BF0.** Retail's thing.obj inlines IsRenderedThisFrame into IsFrameUpdated under /Ob2; a header-inline
   IsRenderedThisFrame would need an `inline` retail does not have.

## Open: vtgate2 gap (next BEH agent)
When a retail vftable is longer than the model and its next dword is neither a listed entry nor preceded by 0xCC padding, vtgate2 prints END
instead of failing (unsafe direction). It should also accept a preceding `C3` / `C2 xx 00` as a function start, and fail otherwise.

Worktree HEAD at hand-back 658aab53e3; landed on f1e75861cb.
