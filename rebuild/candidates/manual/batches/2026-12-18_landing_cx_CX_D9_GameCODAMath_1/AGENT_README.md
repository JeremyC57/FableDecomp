# CX_D9_GameCODAMath_1

Base: d120534d9764b07adeed875296f7c6ebdc8af543

## Scope and repair

This kit names 20 GameCODA math and audio helpers. Six more callers use the updated mixer symbols. All 26 rows are reserved for Codex. The kit replaces 26 sources and 14 tests and changes 10 caller bindings.

The earlier submission stopped at step 6b. The F32vec4 constructor at 00c88930 and operators + and * at 00c88990 and 00c889b0 had strong definitions. The three homes now use inline definitions. A translation-unit-local reference in each source makes VC7.1 emit the inline copy. The six CMixKernelsSSE translation units already use these symbols. INLINE_COPIES.tsv records the comparisons of the three homes with their twelve outside copies.

Header claims: none. No source paths changed.

## Evidence

The 20 decisions use descriptive names. The GameCODA 2.10 SDK gives exact section matches for the three vector functions. For the logarithm and mixer helpers, the enclosing module distinguishes local copies. The mixer signatures keep their landed integral types. The MMX clear helper takes its name from the SDK's 64-byte and 192-byte variants. Each entry has a basis in DESCRIPTIVE.tsv.

| Address | Name | Evidence |
| --- | --- | --- |
| 00c40e60 | `Coda3DSource::sal_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from CCoda3DSource::Create at 00c41060 and distinguishes the local copies. This SDK has the helper in CodaSource.obj, with no separately named Coda3DSource copy. |
| 00c42c30 | `CodaSource::sal_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from the source methods at 00c42dd0 and 00c42f50 and distinguishes the local copies. |
| 00c54a80 | `SalSw3DVoice::sal_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from CSalSw3DVoice::StartRunOut at 00c54c00 and distinguishes the local copies. |
| 00c5c0b0 | `SalSw2DVoice::sal_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from CSalSw2DVoice::Create at 00c5c1b0 and distinguishes the local copies. |
| 00c6bf60 | `SalIIRFilter::sal_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from CSalIIRFilter::CSalIIRFilter at 00c6bff0 and distinguishes the local copies. |
| 00c77690 | `FloatReverbParameterTranslator::ds_alog` | All 75 bytes match the SDK base-10 antilog, also identical across seven retail copies. The module qualifier is inferred from mBToLinear at 00c77700 and the reverb parameter update at 00c77800 and distinguishes the local copies. |
| 00c5bef0 | `SalMixerMMX::mmxMixFade` | Caller 00c5c090 selects the SalMixerMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample. The scope identifies the module and the landed integral types are retained. |
| 00c6e1f0 | `SalRenderPanSSE2::sse2Mix` | Caller 00c6e410 selects the SalRenderPanSSE2 copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain stays constant. The scope identifies the module and the landed integral types are retained. |
| 00c6e290 | `SalRenderPanSSE2::sse2MixFade` | Caller 00c6e410 selects the SalRenderPanSSE2 copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample. The scope identifies the module and the landed integral types are retained. |
| 00c6ecd0 | `SalRenderDisableSSE2::sse2Mix` | Caller 00c6eef0 selects the SalRenderDisableSSE2 copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain stays constant. The scope identifies the module and the landed integral types are retained. |
| 00c6ed70 | `SalRenderDisableSSE2::sse2MixFade` | Caller 00c6eef0 selects the SalRenderDisableSSE2 copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample. The scope identifies the module and the landed integral types are retained. |
| 00c6f1a0 | `SalRenderPanDelayMMX::mmxMixFadeUnaligned` | Caller 00c6f3e0 selects the SalRenderPanDelayMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample, and the caller subtracts a per-ear sample delay from the source address. The scope identifies the module and the landed integral types are retained. |
| 00c6f730 | `SalRenderPanMMX::mmxMix` | Caller 00c6f990 selects the SalRenderPanMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain stays constant. The scope identifies the module and the landed integral types are retained. |
| 00c6f800 | `SalRenderPanMMX::mmxMixFade` | Caller 00c6f990 selects the SalRenderPanMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample. The scope identifies the module and the landed integral types are retained. |
| 00c6fbb0 | `SalRenderDisableMMX::mmxMix` | Caller 00c6fe10 selects the SalRenderDisableMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain stays constant. The scope identifies the module and the landed integral types are retained. |
| 00c6fc80 | `SalRenderDisableMMX::mmxMixFade` | Caller 00c6fe10 selects the SalRenderDisableMMX copy. Eight signed PCM samples per block are scaled and accumulated into 32-bit outputs, the gain advances by the signed step on every sample. The scope identifies the module and the landed integral types are retained. |
| 00c700d0 | `mmxMemclear128` | Between the history copy and MMX HRTF constructor. Sixteen quadword zero stores clear 128 bytes, then emms. SDK variants have eight and twenty-four stores respectively. |
| 00c88930 | `F32vec4::F32vec4` | Unique exact match of the entire SDK function section in retail. The 67-byte four-float constructor packs the arguments in reverse memory order. |
| 00c88990 | `operator+` | Unique exact match of the entire SDK function section in retail. The 31-byte operator+ performs addps on two const references. |
| 00c889b0 | `operator*` | Unique exact match of the entire SDK function section in retail. The 31-byte operator* performs mulps on two const references. |

## Preflight

- All 20 names were open in the tracker. The pending-decision check passed on FullDecomp with 40 ledger entries. The scratch tracker matched the full checkout's NAMES.tsv.
- The token pass covered sources and tests. The kit stages 40 replacements. The placeholder check found no new placeholder identifiers.
- VC7.1 RTM compiled the 26 owners with catalog flags. The retail executable had SHA-1 `39fd416ba23a91a89713ec80c789f57ddb22e2c8`. Strict leaf and header grading gave 10 MATCH and 16 RELOCATION_MATCH. All 26 behavior tests passed. Recheck found no additional includers. The preflight name warnings refer to the original catalog labels. LABELS.tsv supplies the new labels.
- Whole-object comparison passed on 23 owners. The three F32vec4 homes passed leaf comparison after the switch to inline emission. All six unchanged callers also passed leaf comparison with their renamed callees. PROOF.tsv records each result.
- No gained differing pick-any copies. All 12 outside copies matched with COMDAT selection 2 and no relocations. No owner object defines a vftable. Header equivalence does not apply because no header changed.
- The batch predictor ran before the descriptive records and saw 20 unverified names. With all 20 descriptive records applied, the tracker produced 20 moves from `standin` to `agree_descriptive`, no split or loss of agreement, and no spelling-count changes elsewhere. The kit uses mv.py's output directly.
- TABLE_CHANGES.tsv replaces the ten old names with the corresponding new symbols at their proven caller witnesses. The other names have only a self entry. All ten replacements applied with zero misses. The number of symbols with multiple relocation targets remained 43. The definer check found no surviving uses of the ten removed names.
- LEFT.tsv has no entries.

## Local gate and resubmission

`KIT_CX_D9_GAMECODAMATH_1_GATES_PASS`

This replaces the Package 01 submission. The coordinator still lists that submission as held. The stock gate on the stated base validated all 26 owners, 20 moves from standin to agree_descriptive and zero new spellings elsewhere. Step 6b identified all 12 matching outside copies of the three previously conflicting functions. All 12 were identical pick-any definitions. No pick-any debt was added.

The gate reports 14 outside translation units it could not compile. None is a kit owner. The per-address list is in logs/STRONGDEF.txt. Nine specify the VS2003 standard library and the other five request /Zi. The owner link reports the same MixQuadsMMX duplicate on the base and the proposed objects. No duplicate symbol or definer was gained. See the two logs/LINK_owners files for that comparison. Recheck on the coordinator machine before landing.

## Landing

Queue subject: `land: Name GameCODA math, mixer and vector helpers (Codex kit CX_D9_GameCODAMath_1)`

Body: Name 20 GameCODA helpers, update the six callers and emit the F32vec4 constructor and two operators as inline copies identical to the copies in CMixKernelsSSE.
