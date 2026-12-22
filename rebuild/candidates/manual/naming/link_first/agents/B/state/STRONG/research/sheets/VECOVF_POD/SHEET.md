# VECOVF_POD: _M_insert_overflow of small value elements in single engine callers
Nothing was compiled. 8 binder rows and one home edited. Element types are not POD for STLport, so the tag is `__false_type` (homes say so); several binders wrote `__true_type`, which gives the same code.
| home | element | binder |
|---|---|---|
| 005479A0 | pair<unsigned long,float> | 00547500 |
| 00640670 | C2DBoxI | 00640560 |
| 0084F5E0 | pair<C3DVector,float> | 0084E390 |
| 007FFAB0 | pair<EClothingSuitPart,bool> | 007FF8A0 |
| 00889010 | CEnvironmentThemePriorityStackEntry::CThemeWeight | 00886D70 |
| 00F380E0 | CGPUScratchBufferTextureManager::CScratchPool | 00F370C0 |
| 00708E40 | CTCHeroAttachableAppearanceModifiers::CModifierEntry | 00706880, 00706950 |
Sources: home selfs and the engine headers' members (PDB types): CEngineManager.h, CEnvironmentThemePriorityStackEntry.h, CGPUScratchBufferTextureManager.h, CTCHeroAttachableAppearanceModifiers.h.
## Recipe (every binder row)
1. Remove the local vector / array template, the `#pragma auto_inline(off)` growth stub, its helper extern, the tag struct and the placement new.
2. `#define FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE`, include stlport/fable_containers.h (engine/CArray.h where the PDB member is a CArray) and give the member its real type. push_back then calls `_M_insert_overflow` with the shared name.
3. OUTOFLINE keeps the body visible and out of line: all these rows needed a visible body at HEAD (the empty tag shares an argument slot). The copy it emits is the STLport body, so it must be compared with the home. If the bytes hold with FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY, prefer that: no copy, nothing to compare.
4. `__false_type` bodies call __uninitialized_copy and __uninitialized_fill_n out of line in retail (homes bind 00640220 / 00640260, 0084EF50 / 0084EF90, 00885CA0 / 00885CE0): add FABLE_STLP_OUTOFLINE_UNINIT_COPY and _FILL_N. The visible body then emits copies of those helpers too: compare them, or take DECL_ONLY.
## Edits besides the binders
- 00889010: only QAE -> IAE (protected member). The other caller 008890F0 (`_M_fill_insert` of the same vector, QAE as the shared header emits it) and 00889440 are edited by sheet THEMEWEIGHT, which already binds the IAE spelling: any order.
- CThemeWeight and CModifierEntry are nested types: declare them inside their class (the local class may stay). CModifierEntry is a class (V), CThemeWeight and CScratchPool structs (U).

STATUS: READY TO TRY (compile the 8 binders; copies against the homes)
