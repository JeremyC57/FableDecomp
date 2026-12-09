# Landing nfb31_ool3 (2026-12-09, account A, agent NFB31)

Three self-only rows of the CSalOpenAL platform class; ends debt D-NFB30-3 for them:
0x00C575A0 `?GetSourcei@CAudioContext@@QAEXKJPAJ@Z` -> `?GetSourceI@CSalOpenAL@@QAEXIHPAH@Z` ("alGetSourcei", slot +0x68),
0x00C725B0 `?SourceRewind@CAudioContext@@QAEXK@Z` -> `?SourceRewind@CSalOpenAL@@QAEXI@Z` ("alSourceRewind", +0x84),
0x00C576E0 `?SourceUnqueueBuffers@CAudioContext@@QAEXKJPAK@Z` -> `?SourceUnqueueBuffers@CSalOpenAL@@QAEXIIPAI@Z` ("alSourceUnqueueBuffers", +0x90).
Each body is the SDK 2.10 instruction sequence bounded to the row; siblings of the same shape are told apart by the pushed loader string and the
slot offset. Basis `one-source:gamecoda-sdk` (descriptive_names lines replaced). No retail caller or absolute reference to any of the three,
no table line names the stand-ins: no table change, no tracker move.
- Header: engine/CSalOpenAL.h (B's), add-only (+10 lines), new default-off macro `FABLE_RETAIL_CSALOPENAL_SOURCE_OUTOFLINE` (needs
  SOURCE_INLINES; turns the three inline bodies into declarations); PPID.txt; 21 landed includers regraded in a sandbox root, PASS.
Inferred: the SDK parameter types (unsigned int / int against the old unsigned long / long; the bytes do not tell).
Coordinator note: the agent found that the inherited ownership check grepped `batches/*acctB*/rows.txt`, which most of B's batches do not have.
A retro-check of all 127 rows landed by A's naming landings today against every address in B's batch folders found 15 mentions, all in B's
notes or name-fix files about A rows; none is a row B landed.
