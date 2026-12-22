# RENDERSTATE_INIT: CRenderStateManager::Init and SetDefaultRenderStates

## Names
- 00a059e0 ?SetDefaultRenderStates@CRenderStateManager@@QAEXXZ (right at HEAD). Ego_r.pdb and FableWin.pdb.
- 00a07900 ?Init@CRenderStateManager@@QAEXPAUIDirect3DDevice9@@@Z. Ego_r.pdb and FableWin.pdb.

## Rows to edit (3; symbols and opt-ins: rows.tsv)
- 00a07900 (recipe: /opt/fable_lane/sr/SR12/recipes/00a07900.cpp): owner: shared class; the two-line stand-in body of SetDefaultRenderStates (what the link takes) gives way to the real one.
- 00a059e0 (draft, NOT compiled: /opt/fable_lane/sr/sheets/RENDERSTATE_INIT/src/00a059e0.cpp): thin row on 00a07900 (Option S). Name unchanged.
- 00a0a940 (draft, NOT compiled: /opt/fable_lane/sr/sheets/RENDERSTATE_INIT/src/00a0a940.cpp): calls the base class Init by its real name.

## Settled: do not decide again
- The self of 00a0a940 (Init@CRenderManagerCore_Init; both PDBs: Init@CRenderManagerCore) is another finding: needs the full CRenderManagerCore model. Not here.

## Read or inferred
- SR12 compiled the owner: both addresses match, 0 differing copies.
- 00a0a940 is NOT compiled; the call is the same. Its stage: if engine/CRenderStateManager.h clashes with a local class of the row, drop the 00a0a940 edit; it is not part of the finding.

STATUS: READY TO TRY (compile 00a0a940 and the thin row). All three rows are claimed.
