# Landing nfb31_eaxa (2026-12-09, account A, agent NFB31)

Three self-only EAX members of the CSalOpenAL platform class (old `?X@CAudioContext` stand-ins), each the SDK 2.10 instruction sequence bounded
to the row; basis `one-source:gamecoda-sdk` (descriptive_names lines replaced); no tracker move:
0x00C558A0 -> `?EAXSet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z` ("EAXSet", slot +0xF0), 0x00C558F0 -> `?EAXGet@CSalOpenAL@@QAEHPBU_GUID@@IIPAXI@Z` ("EAXGet", +0xF4),
0x00C73380 `?EAXSetSource@CAudioContext@@...` -> `?EAX3SetSource@CSalOpenAL@@QAEHIIPAXI@Z` (property set 0x012BEEA0).
- Header: engine/CSalOpenAL.h (B's), add-only by lines, three new default-off macros: `FABLE_RETAIL_CSALOPENAL_EAXSET_OUTOFLINE`, `_EAXGET_OUTOFLINE`, `_EAX3SETSOURCE_OUTOFLINE` (the last not with B's DIMENSION_PARAMS_PASS31). Where B's header defines the member inline, B's
  lines are wrapped in #ifdef / #else / #endif and stay byte-unchanged in the default (#else) branch, so the one row that defines the member
  sees a declaration. PPID.txt (cumulative header of eaxa + eaxb): every landed includer preprocesses the same; 21 includers regraded in a
  sandbox root, PASS (B's five read-only).
- Table: 2 rewitness lines (hand): the stand-in `?GetProcAddress@CAudioContext@@QAEPAXPBD@Z` -> 00c4d740 moves its witness 00c558a0 -> 00c4d960, and
  `?g_eaxSourcePropertySetGuid_012beea0@@3QBEB` -> 012beea0 moves 00c73380 -> 00c56d70 (both new witnesses are unported A rows that still bind
  the stand-ins). rebuild/oracles/data_vas.tsv regenerated (the 0x012BEEA0 line named the old witness).
- Debt D-NFB31-1: 0x012BEEA0 keeps two spellings until 0x00C56D70 is ported. Flag F-NFB31-1 for B: its inline EAX3SetSource names its
  parameters (property, source); retail and the SDK pass the source first (same mangled name, nothing breaks).
Inferred: the SDK parameter types.
