# Landing nfb31_src3 (2026-12-09, account A, agent NFB31)

Three self-only rows of the CSalOpenAL platform class (old `?X@CAudioContext` stand-ins), each the SDK 2.10 instruction sequence bounded to
the row, told apart from same-shape siblings by the pushed loader string and the slot offset; basis `one-source:gamecoda-sdk`:
0x00C57500 -> `?DeleteSources@CSalOpenAL@@QAEXIPAI@Z` ("alDeleteSources", +0x48), 0x00C72510 -> `?SourceF@CSalOpenAL@@QAEXIHM@Z` ("alSourcef", +0x50),
0x00C88050 -> `?SourceFv@CSalOpenAL@@QAEXIHPAM@Z` ("alSourcefv", +0x54).
No retail caller or absolute reference; no table change; no tracker move (descriptive_names lines replaced).
- Header: engine/CSalOpenAL.h (B's), add-only, new default-off macro `FABLE_RETAIL_CSALOPENAL_SOURCE_PARAMS` (laid out only where B's PLAYQUEUE_PASS31 is off; must not be defined with PLAYQUEUE_PASS31 / DIMENSION_PARAMS_PASS31); PPID.txt (cumulative header of runs src3 + lst3); 21 landed
  includers regraded in a sandbox root, PASS.
Inferred: the SDK parameter types.
