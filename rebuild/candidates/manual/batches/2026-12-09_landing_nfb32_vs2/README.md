# Landing nfb32_vs2 (2026-12-09, account A, agent NFB32)

Two self-only rows, the virtual 4-argument EAX overloads (slots 8 / 9 of vftable 0x012B8C18), basis `one-source:gamecoda-sdk` (SDK 2.10 COMDATs
127 / 127 bytes, 0 structural differences; discriminator the pushed string and slot: "EAXSet" +0xF0, "EAXGet" +0xF4):
- 0x00C564F0 `?SetEAXGlobalProperty@CAudioContext@@UAEJPBXKPAXK@Z` -> `?EAXSet@CSalOpenAL@@UAEHPBU_GUID@@HPAXH@Z`
- 0x00C55F60 `?GetEAXGlobalProperty@CAudioContext@@QAEJPBXKPAXK@Z` -> `?EAXGet@CSalOpenAL@@UAEHPBU_GUID@@HPAXH@Z`
- Header: engine/CSalOpenAL.h (B's), +20 lines, none removed or changed, one default-off macro `FABLE_RETAIL_CSALOPENAL_EAX_VIRTUALS` (the SDK
  inline EAXErrorToCRESULT(int) and, on one macro path, the inline body of EAXGetGlobal). Wraps nothing. PPID.txt.
- No table change, no tracker move.
- Ownership: B's batch acctB_b12b18 mentions 0x00C564F0 in notes only ("the 0x00C564F0 switch"); not a row B landed. Checked by the agent
  and by the coordinator.
- Finding F-NFB32-1: retail 0x00C55850 is an out-of-line `?EAXErrorToCRESULT@CSalOpenAL@@QAEHH@Z` (70 bytes, SDK-identical, no call site)
  that is missing from rebuild/manifest/functions.tsv. No row made here.
