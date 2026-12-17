# CX_D9_GameCODAMath_1

Base: 60b6fec959b56b9b5304715eb83f9bacd7f09e62

## Scope

The 67-byte F32vec4 constructor and two 31-byte vector operators have unique exact SDK section matches. The other 17 names use module or role inference. The antilog module scopes distinguish local copies. The MMX and SSE2 mixer names follow GameCODA and the qualifiers follow the caller. Retain the landed integral signatures where they differ from the SDK. The two local MixBlock16 names follow the enclosing namespace. Six callers and ten binding replacements are included. No SDK implementation is included.

Header claims: none. No header or filename changes. All staged paths replace existing sources or tests. DECISIONS.tsv records the full decorated names checked before editing. PROOF.tsv gives the old and new self for every owner.

## Evidence

These are descriptive entries under PLAN5. No direct PDB or RTTI attribution is claimed. The basis column identifies the supporting source. LABELS.tsv carries the readable labels and DESCRIPTIVE.tsv carries the evidence classification.

| Address | Label | Basis | Reason |
| --- | --- | --- | --- |
| 00c40e60 | `Coda3DSource::sal_alog` | `sdk:GameCODA 2.10 CODAApi.lib CodaSource.obj sal_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from CCoda3DSource::Create at 00c41060 and distinguishes the local copies. This SDK has the helper in CodaSource.obj, with no separately named Coda3DSource copy. |
| 00c42c30 | `CodaSource::sal_alog` | `sdk:GameCODA 2.10 CODAApi.lib CodaSource.obj sal_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from the source methods at 00c42dd0 and 00c42f50 and distinguishes the local copies. |
| 00c54a80 | `SalSw3DVoice::sal_alog` | `sdk:GameCODA 2.10 CODAApi.lib SalSw3DVoice.obj sal_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from CSalSw3DVoice::StartRunOut at 00c54c00 and distinguishes the local copies. |
| 00c5c0b0 | `SalSw2DVoice::sal_alog` | `sdk:GameCODA 2.10 CODAApi.lib SalSw2DVoice.obj sal_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from CSalSw2DVoice::Create at 00c5c1b0 and distinguishes the local copies. |
| 00c6bf60 | `SalIIRFilter::sal_alog` | `sdk:GameCODA 2.10 CODAApi.lib SalIIRFilter.obj sal_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from CSalIIRFilter::CSalIIRFilter at 00c6bff0 and distinguishes the local copies. |
| 00c77690 | `FloatReverbParameterTranslator::ds_alog` | `sdk:GameCODA 2.10 CODAApi.lib FloatReverbParameterTranslator.obj ds_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from mBToLinear at 00c77700 and the reverb parameter update at 00c77800 and distinguishes the local copies. |
| 00c5bef0 | `SalMixerMMX::mmxMixFade` | `sdk:GameCODA 2.10 CODAApi.lib SalMixerMMX.obj mmxMixFade` | Caller 00c5c090 selects the SalMixerMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample. The scope identifies the module and the landed integral types are retained. |
| 00c6e1f0 | `SalRenderPanSSE2::sse2Mix` | `sdk:GameCODA 2.10 CODAApi.lib SalRenderPanSSE2.obj sse2Mix` | Caller 00c6e410 selects the SalRenderPanSSE2 copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain stays constant. The scope identifies the module and the landed integral types are retained. |
| 00c6e290 | `SalRenderPanSSE2::sse2MixFade` | `sdk:GameCODA 2.10 CODAApi.lib SalRenderPanSSE2.obj sse2MixFade` | Caller 00c6e410 selects the SalRenderPanSSE2 copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample. The scope identifies the module and the landed integral types are retained. |
| 00c6ecd0 | `SalRenderDisableSSE2::sse2Mix` | `sdk:GameCODA 2.10 CODAApi.lib SalRenderDisableSSE2.obj sse2Mix` | Caller 00c6eef0 selects the SalRenderDisableSSE2 copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain stays constant. The scope identifies the module and the landed integral types are retained. |
| 00c6ed70 | `SalRenderDisableSSE2::sse2MixFade` | `sdk:GameCODA 2.10 CODAApi.lib SalRenderDisableSSE2.obj sse2MixFade` | Caller 00c6eef0 selects the SalRenderDisableSSE2 copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample. The scope identifies the module and the landed integral types are retained. |
| 00c6f1a0 | `SalRenderPanDelayMMX::mmxMixFadeUnaligned` | `sdk:GameCODA 2.10 CODAApi.lib SalRenderPanDelayMMX.obj mmxMixFadeUnaligned` | Caller 00c6f3e0 selects the SalRenderPanDelayMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample, and the caller subtracts a per-ear sample delay from the source address. The scope identifies the module and the landed integral types are retained. |
| 00c6f730 | `SalRenderPanMMX::mmxMix` | `sdk:GameCODA 2.10 CODAApi.lib SalRenderPanMMX.obj mmxMix` | Caller 00c6f990 selects the SalRenderPanMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain stays constant. The scope identifies the module and the landed integral types are retained. |
| 00c6f800 | `SalRenderPanMMX::mmxMixFade` | `sdk:GameCODA 2.10 CODAApi.lib SalRenderPanMMX.obj mmxMixFade` | Caller 00c6f990 selects the SalRenderPanMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample. The scope identifies the module and the landed integral types are retained. |
| 00c6fbb0 | `SalRenderDisableMMX::mmxMix` | `sdk:GameCODA 2.10 CODAApi.lib SalRenderDisableMMX.obj mmxMix` | Caller 00c6fe10 selects the SalRenderDisableMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain stays constant. The scope identifies the module and the landed integral types are retained. |
| 00c6fc80 | `SalRenderDisableMMX::mmxMixFade` | `sdk:GameCODA 2.10 CODAApi.lib SalRenderDisableMMX.obj mmxMixFade` | Caller 00c6fe10 selects the SalRenderDisableMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample. The scope identifies the module and the landed integral types are retained. |
| 00c700d0 | `mmxMemclear128` | `style:GameCODA 2.10 CODAApi.lib mmxMemclear64 and mmxMemclear192` | Between the history copy and MMX HRTF constructor. Sixteen quadword zero stores clear 128 bytes, then emms. SDK variants have eight and twenty-four stores respectively. |
| 00c88930 | `F32vec4::F32vec4` | `sdk:GameCODA 2.10 CODAApi.lib ReverbFns_SSE.obj ??0F32vec4@@QAE@MMMM@Z` | Unique exact match of the entire SDK function section in retail. The 67-byte four-float constructor packs the arguments in reverse memory order. |
| 00c88990 | `operator+` | `sdk:GameCODA 2.10 CODAApi.lib ReverbFns_SSE.obj ??H@YA?AVF32vec4@@ABV0@0@Z` | Unique exact match of the entire SDK function section in retail. The 31-byte operator+ performs addps on two const references. |
| 00c889b0 | `operator*` | `sdk:GameCODA 2.10 CODAApi.lib ReverbFns_SSE.obj ??D@YA?AVF32vec4@@ABV0@0@Z` | Unique exact match of the entire SDK function section in retail. The 31-byte operator* performs mulps on two const references. |

## Local checks

- Checked 20 decisions against pending decisions and owner rows. No unresolved decision failures. Applied whole-token maps in scratch. Checked 40 replacement files against base and staged SHA-1 values. Placeholder, assembly, include and header regression checks passed.
- VC7.1 RTM 13.10.3077, catalog flags and retail SHA-1 39fd416ba23a91a89713ec80c789f57ddb22e2c8. Rechecked with includers and strict leaf, all with strict headers. 10 MATCH and 16 RELOCATION_MATCH. All 26 tests passed.
- Whole-object rename comparison passed on 26/26 owners. 6 unchanged-self owners also passed leafeq. Maps are owner-specific. Local labels were regenerated by lmap.
- Compared HEAD and staged objects with pk_all including vtable reachability. Zero gained NEQ copies. No object defines a vftable, so vtgate2 and VT_ACCEPT do not apply.
- Tracker dry run with staged files, self, binding and descriptive changes produced 20 moves via mv.py. 20 standin → agree_descriptive. No new split, loss of agreement, spelling gain or new multi-target binding.
- Header claims are empty, so no include-tree equivalence comparison is needed. All existing source includers are in OWNERS.tsv.
- Additional VC7.1 owner-only DLL link comparison with unresolved externals allowed and one object per translation unit on each side. Both links ended in LNK1169 with the same 1 LNK2005 diagnostics. No symbol or definer was gained. The following existing duplicates are unchanged.

- 00c6fe10.obj repeats `?MixQuadsMMX_00c6fc80@@YAXPBFKPAJFF@Z` from 00c6fc80.obj

These are local review results. Claude runs the shared landing gate.

## Landing

Queue subject: `land: Name GameCODA math, mixer and vector helpers (Codex kit CX_D9_GameCODAMath_1)`

Body: Name GameCODA math, mixer and vector helpers. The 20 primary decisions account for 20 expected tracker moves. All 26 owners pass retail grading, tests and object comparison. The kit changes no shared header and adds no duplicate definition.
