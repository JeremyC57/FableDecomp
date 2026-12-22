# Merged headers of the strong-copy research
- `merged_headers.patch`: the header changes of all twelve research folders in one patch (163 files, 26 of them new). Base: 9bea913cbc.
- `MERGED_CHECK.tsv`: all 557 caller recipes regraded on the merged tree; every one grades as it did in its own folder, with no differing copy gained.
- `inert_check.py`: with the new opt-ins undefined, 134 of the 137 changed existing headers are the same code as before. The other three: a forward declaration (CCreatureAction_ShowItemToThing.h), an include guard
  (CSoundMap.h), and the opt-in FABLE_RETAIL_NPLAYERGUI_CDRAWBASE_GETPLAYER_CALLED, which landed rows 0x0064D7A6 and 0x00657580 already define: both grade the same before and after. `__LINE__` in assert names is not covered; the gate is.
- `recipes/`: recipes changed for the merged headers (0x00C17940). Three opt-ins had two names; the kept ones are in `../BUILD_NOTES.md`.
- Trial compiles only: each kit still takes just the headers it needs and runs its own gate.
