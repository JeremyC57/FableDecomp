# Landing def73_vsync (2026-12-09, account A, agent DEF73)

One row, 0x009C0E50 `?Init@CDisplayManager@@QAEXABVCDisplayManagerInit@@_N@Z` (self unchanged): its made-up `CDynamicTextureList` constructor and
destructor callees become `??0CVsyncCallbackTimer@@QAE@XZ` 0x009F70E0 and `??1CVsyncCallbackTimer@@QAE@XZ` 0x009F7330 (both PDBs; no
CDynamicTextureList symbol exists anywhere). This settles the two-spelling flag F-DEF72-3 in favour of CVsyncCallbackTimer.
- Header: engine/CVsyncCallbackTimer.h, add-only `FABLE_RETAIL_CVSYNCCALLBACKTIMER_CTOR` and `FABLE_RETAIL_CVSYNCCALLBACKTIMER_SIZE`; PPID.txt.
- Table: 2 deletes (census: only binder), 1 add. T3: nf303 0x009F70E0 and nf303 0x009F7330 resolved.
- Tracker: 009f70e0 and 009f7330 split_fixable -> agree_pdb.
Ruling RN73-1 (a): the row's open T3 line nf297 (the CreateDevice stand-ins, not touched here) was set aside for the landing and restored
unchanged. Inherited from HEAD and unchanged: one NEQ pick-any copy (`??1CRenderManager2D`), the vtgate2 finding (RN67-2), five strict
SHARED_HEADER_AVAILABLE warnings.
