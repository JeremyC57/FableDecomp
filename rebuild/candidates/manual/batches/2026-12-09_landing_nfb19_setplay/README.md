# Landing nfb19_setplay (2026-12-09): 0x00C59880 takes the GameCODA SDK self CSalBaseVoice::SetPlayBuffer

Agent NFB19 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB19.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md.

- 0x00C59880: `?AddExclusiveObserver@CObservable@@QAEXJJ@Z` (propagated tiny-body label, in no PDB set) ->
  `?SetPlayBuffer@CSalBaseVoice@@MAEXABVCSalBuffer@@_N@Z`, best-evidence (one-source:gamecoda-sdk; R-NFB4-3, R-NFB18-1).
  Descriptive line added (it was staged in `pending/.../nfb18/stage/DESCRIPTIVE_NAMES_STAGED.tsv`; removed from there).
- 0x00C5A2E0 (binder, self unchanged): its direct base call now spells the new self; same .text bytes.
- Table: delete `?SetBuffer@CCodaVoice@@UAEXPAVCSoundBuffer@@_N@Z 00c59880`, add the SetPlayBuffer line (witness 0x00C5A2E0).
- Gates: pre PASS; lander 2 landed, 0 held; multi-target 21 -> 21; tracker exactly 1 expected move
  (00c59880 split_unknown -> agree_descriptive); pk --leaf OK, 0 NEQ debt; re-witness OK; post PASS. No header change.
