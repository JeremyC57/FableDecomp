# Landing nfb31_eaxb (2026-12-09, account A, agent NFB31)

Three self-only EAX members of the CSalOpenAL platform class (old `?X@CAudioContext` stand-ins), each the SDK 2.10 instruction sequence bounded
to the row; basis `one-source:gamecoda-sdk` (descriptive_names lines replaced); no tracker move:
0x00C55940 -> `?EAXGetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z`, 0x00C56250 -> `?EAXSetGlobal@CSalOpenAL@@QAEHPBU_GUID@@IPAXI@Z`,
0x00C56590 `?EAXSetListener@CAudioContext@@...` -> `?EAX3SetGlobal@CSalOpenAL@@QAEHIPAXI@Z` (property set 0x012BEE90).
- Header: engine/CSalOpenAL.h (B's), add-only by lines, three new default-off macros: `FABLE_RETAIL_CSALOPENAL_EAXGETGLOBAL_OUTOFLINE`, `_EAXSETGLOBAL_OUTOFLINE`, `_EAX3SETGLOBAL_OUTOFLINE`. Where B's header defines the member inline, B's
  lines are wrapped in #ifdef / #else / #endif and stay byte-unchanged in the default (#else) branch, so the one row that defines the member
  sees a declaration. PPID.txt (cumulative header of eaxa + eaxb): every landed includer preprocesses the same; 21 includers regraded in a
  sandbox root, PASS (B's five read-only).
- No table change (0x00C56590 stays the witness of `?SAL_EAX30_ListenerProperties`).
Inferred: the SDK parameter types.
