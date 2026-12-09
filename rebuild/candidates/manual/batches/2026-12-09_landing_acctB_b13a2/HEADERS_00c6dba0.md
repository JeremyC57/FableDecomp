# Row 0x00C6DBA0 header overlay (B13A, run 2). Additive opt-ins only; default builds unchanged.
- engine/CSalRenderPan.h: the current repo header in full plus `FABLE_RETAIL_CSALRENDERPAN_MIX`, declaring the SDK private static
  `static void Mix(const short*,unsigned int,const FilterPan*,int*);` (?Mix@CSalRenderPan@@CAXPBFIPBUFilterPan@@PAH@Z, GameCODA 2.10
  CODAApi.lib Release/SalRenderPan.obj; CODAApiDbg.lib Debug/SalRenderPan.obj CodeView private static record; retail out-of-line copy
  0x00C6DB60). Declaration only, no layout change. pin_asserts.py: pinned 0.
- The run-1 overlay of 0x00C6E8F0 (engine/CSalPlatform.h GETSWOUTPUTCHANNELS, engine/CSalRenderDisable.h MIX) was copied as asked and
  found byte-identical to the current repo headers (both opt-ins have been merged), so those copies were dropped: the repo headers serve.
