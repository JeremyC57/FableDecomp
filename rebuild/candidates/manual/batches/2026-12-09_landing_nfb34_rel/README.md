# Landing nfb34_rel (2026-12-09, account A, agent NFB34)

One caller port, self unchanged: 0x00C72620 `?Release@CSalOpenALVoice@@UAEXXZ` drops its 115-line row-local CAudioContext model for g_OpenAL
through engine/CSalOpenAL.h. No table change, no tracker move.
- Header: engine/CSalOpenAL.h (B's), +11 lines, none removed or changed, one default-off macro `FABLE_RETAIL_CSALOPENAL_SOURCESTOP_INLINE` (the
  SDK inline body of SourceStop; needs SOURCE_STOP). Wraps no line B wrote. PPID.txt; 61 of 61 row includers regraded PASS.
- Remaining binders of the stand-in `?GetProcAddress@CAudioContext` outside the create unit after this run: 0x00C72AF0 and 0x00C880A0.
