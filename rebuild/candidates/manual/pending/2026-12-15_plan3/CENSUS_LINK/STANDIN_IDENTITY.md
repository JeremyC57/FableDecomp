# The 653 "stand-in body" deleting destructors: identity check (coordinator item 2)

Question: same bytes, different callee name. Is one side a stand-in name (a respell), or is the body different?

**Top group: `??_G?$CLevelScriptBase<T>` (84 symbols).** These are the Sunnyvale 58, EmptyData 12 and DanyalTestScripts 7 groups the
first ranking named by kept callee. The kept copies come from the class's constructor rows (for example 0x00CDD160, 0x00CDD1C0 and
0x00CDD220, which store the vftable), and they call `??1?$CLevelScriptBase<T>@@UAE@XZ`. The homes (0x00CDD250, 0x00CDD290, 0x00CDD2D0)
call `??1CScriptBase@@UAE@XZ`.

The retail bytes settle it (Fable.exe):
- 0x00CDD250 / 0x00CDD290 / 0x00CDD2D0 (`??_G`): `56 8b f1 e8 ..` = `call 0x00CBD510`, which is `~CScriptBase`.
- 0x00CDD100, 110, 120, 130, 140 and 150: `e9 ..` = `jmp 0x00CBD510`. These are the six implicit `~CLevelScriptBase<T>` instances, kept as
  separate jmp thunks, not folded. Chunk 664's label note says the same.

So the two names bind two different retail addresses, and both names are right. Retail's `??_G` inlines `~CLevelScriptBase<T>` and calls
`~CScriptBase` directly. The constructor rows' TU calls the out-of-line `~CLevelScriptBase<T>` instead. That is a body / model-shape
difference, not one address with two names, so there is **no respell and no naming yield**. The fix is a model change in the
constructor rows (or the shared CLevelScriptBase header), so that their `??_G` copy equals the home's.

**The rest of the 653.** Most are `??_G` of quest entity script classes (`NScript::C<Quest>Script::C<Entity>`). Their kept copy calls the
class's own `??1` and the home calls `??1CEntityScriptBase@@UAE@XZ`: the same shape.

**Address split of all 669 `callees` lines** (do the two differing callee names bind the same retail address in reloc_bindings?):

| result | `??_G` | other |
|---|---|---|
| a differing callee name is bound nowhere (an in-object / unlanded implicit destructor: the shape above) | 633 | 26 |
| different retail addresses (a real body difference) | 10 | 0 |
| same retail address (one address, two names: a respell) | 2 | 3 |

Only 5 of the 669 are respells (table below). The PDB sets cannot name the retail
addresses directly: Ego_r / FableWin / Ego_d are other builds, whose `obj_functions` addresses are their own images.

**In catalog order the group nearly vanishes.** A catalog-ordered link (the linkorder gate's and N2's order) keeps the home's copy for all
but 18 stand-in-body symbols (CAUSES_NONHOME_CATALOG.tsv), because the `??_G` homes precede their constructor rows in the catalog.

**The 5 same-address respells** (the two differing callee names bind one retail address):

| symbol | rows | kept-copy callee | home callee | the one address |
|---|---|---|---|---|
| `??$Transfer@VC2DVector@@@CPersistContext@@QAEXPBDAAVC2DVector@@ABV1@@Z` | 0x00800B90 (home) / 0x008008B0 (kept) | kept `?Read2DVector@CDataInputStream@@QAE?AVC2DVector@@XZ` | home `?ReadC2DVector@CMemoryDataInputStream@@QAE?AVC2DVector@@XZ` | 0x00995030 |
| `??1CSurfaceCompositor@@UAE@XZ` | 0x00B2E6C0 (home) / 0x00B2B180 (kept) | kept `?StateManager@CRenderStateCaptureBlock@@0PAVCRenderStateManager@@A` | home `?g_pRenderStateManager@@3PAVCRenderStateManager@@A` | 0x013CB508 |
| `??_GCGameMap@@UAEPAXI@Z` | 0x006B81A0 (home) / 0x006B7570 (kept) | kept `??1CBaseClassNonCopyable@@MAE@XZ` | home `??1CBaseClass@N_0099a300@@QAE@XZ` | 0x0099A300 |
| `??_GCHeightMap@@UAEPAXI@Z` | 0x008F6DE0 (home) / 0x008F6170 (kept) | kept `??1CBaseClassNonCopyable@@MAE@XZ` | home `??1CBaseClass@N_0099a300@@UAE@XZ` | 0x0099A300 |
| `?GetChecked@?$PKCAutoDelete@VCUnprovenPKObject_00c099f0@@@@QAEPAVCUnprovenPKObject_00c099f0@@XZ` | 0x00C09920 (home) / 0x00C08D40 (kept) | kept `?g_pfnAssertHook@@3P6IXPBD@ZA` | home `?g_pfnErrorReport@@3P6IXPBD@ZA` | 0x0143BB2C |
