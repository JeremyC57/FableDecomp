# Row 0x00C6E8F0 header overlay (B13A, run 1). Additive opt-ins only; default builds unchanged.
- engine/CSalRenderDisable.h: `FABLE_RETAIL_CSALRENDERDISABLE_MIX` declares the SDK private static
  `static void Mix(const short*,unsigned int,const FilterPan*,int*);` (?Mix@CSalRenderDisable@@CAXPBFIPBUFilterPan@@PAH@Z,
  GameCODA 2.10 CODAApi.lib Release/SalRenderDisable.obj and the CODAApiDbg.lib CodeView private static record; retail
  out-of-line copy 0x00C6E8B0). Declaration only, no layout change.
- engine/CSalPlatform.h: `FABLE_RETAIL_CSALPLATFORM_GETSWOUTPUTCHANNELS` adds the SDK inline public accessor
  `unsigned int GetSWOutputChannels()const{return m_nSWOutputChannels;}` (?GetSWOutputChannels@CSalPlatform@@QBEIXZ in the
  CODAApiDbg.lib Debug/SalRenderDisable.obj; retail 0x00C6E937 `mov ecx,[0x0143BC2C] ; mov eax,[ecx+1BCh]`). Inline body only,
  no layout change. It sits in the existing public block after GetReverb.
Both files are otherwise verbatim copies of rebuild/include/engine/ at the time of the run.
