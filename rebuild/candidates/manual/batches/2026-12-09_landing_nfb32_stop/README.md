# Landing nfb32_stop (2026-12-09, account A, agent NFB32)

Two rows of the CSalOpenAL platform class cut:
- 0x00C57640 `?SourceStop@CAudioContext@@QAEXK@Z` -> `?SourceStop@CSalOpenAL@@QAEXI@Z` (basis `one-source:gamecoda-sdk`: the SDK 2.10 COMDAT,
  75 / 75 bytes, 0 structural differences; discriminator the pushed string "alSourceStop" and slot +0x7C).
- 0x00C579C0 `?ReleaseBuffer@CVtable_012b8ed4@@UAEXXZ`, self unchanged: its only caller, ported onto engine/CSalOpenAL.h (g_OpenAL, the
  out-of-line SourceStop, header inlines SourceI / DeleteSources / DeleteBuffers); its row-local CAudioContext models are gone.
- Header: engine/CSalOpenAL.h (B's), +24 lines, none removed or changed, two default-off macros: `FABLE_RETAIL_CSALOPENAL_SOURCE_STOP`
  (declaration + slot m_pSourceStop) and `FABLE_RETAIL_CSALOPENAL_DELETESOURCES_INLINE` (the SDK inline body). Neither wraps a line B wrote.
  Two macros in one run because the caller moves whole and expands DeleteSources in line. PPID.txt.
- Table: the stand-in line is deleted and the SDK spelling added (witness 0x00C579C0); the address has one name. No tracker move.
- Inherited: the row keeps the stand-in class CVtable_012b8ed4 and the free spelling _CodaFree; tests still spell CAudioContext (D-NFB31-2).
