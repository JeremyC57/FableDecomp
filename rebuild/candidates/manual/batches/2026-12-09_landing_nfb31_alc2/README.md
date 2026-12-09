# Landing nfb31_alc2 (2026-12-09, account A, agent NFB31)

Two self-only rows of the CSalOpenAL platform class, the SDK-private alc queries; each is the SDK 2.10 instruction sequence bounded to the row
and the only SDK member of its shape; basis `one-source:gamecoda-sdk`; no tracker move:
0x00C55A10 `?IsDeviceExtensionPresent@CAudioContext@@QAE_NPBD@Z` -> `?IsALCExtensionPresent@CSalOpenAL@@AAE_NPBD@Z` ("alcIsExtensionPresent", +0x24),
0x00C55A60 `?GetDeviceString@CAudioContext@@QAEPBDJ@Z` -> `?GetALCString@CSalOpenAL@@AAEPAEH@Z` ("alcGetString", +0x28). Both become private (SDK access).
- Header: engine/CSalOpenAL.h (B's), +18 lines, none removed or changed, new default-off macro `FABLE_RETAIL_CSALOPENAL_ALC_QUERIES`: wraps two
  opaque-byte lines B wrote (the two slots; the last 4 bytes of Opaque0f4 become m_pDevice +0xFC, a descriptive member name). Must not be
  defined with DIMENSION_PARAMS_PASS31 or FABLE_RETAIL_CSALOPENAL_EAXGET. PPID.txt; 21 includers regraded in a sandbox root, PASS.
- No table change.
