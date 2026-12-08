# B12B run-18 landing, 2026-12-08 (Account B): three rows plus the R-NFB12-2 port of 0x0069A2A0

The three new rows are RELOCATION_MATCH + test PASS under strict headers. All 129 includers of the four changed headers regrade PASS
(23 MATCH, 106 RELOCATION_MATCH). Nine are HEADER_POLICY under strict only (pre-existing local models) and PASS non-strict.

- **0x00C71E10 CSalOpenALVoice::EAXSet** (vtable 0x012BEE40 slot 15), 2 grades. The GameCODA SDK form: `GetOpenAL().EAXSet(...)` and then the
  0x00C564F0 switch.
  - Opt-ins (A-area headers): engine/CSalOpenALVoice.h FABLE_RETAIL_CSALOPENALVOICE_EAX_OVERRIDES (declarations only, so no voice ctor, dtor or
    vftable is emitted) and engine/CSalOpenAL.h FABLE_RETAIL_CSALOPENAL_EAX_ERRORS (AL error codes, plus C_ERR_INVALIDPARAM = -3, named by
    retail's CodaGetErrorString 0x00C3CBD0).
  - One RELOC_NAME warning: 0x0143BDB0 is bound as g_AudioContext, while the SDK names it g_OpenAL. Queued.
- **0x00C71E90 CSalOpenALVoice::EAXGet** (slot 16), 2 grades. The twin of EAXSet.
  - Adds FABLE_RETAIL_CSALOPENAL_EAXGET: the inline EAXGet, with m_pEAXGet at +0xF4 split out of the opaque bytes in all three layout branches.
  - The same warning as EAXSet.
- **0x00A57030 C2DLineF::Intersects2D**, 4 grades. FableWin 0x0324CC70 form with FableWin's local names.
  - Opt-in: engine/C2DLineF.h FABLE_RETAIL_C2DLINEF_INTERSECTS2D (declarations).
  - OnLeft's body is a strong copy, EQ to landed 0x00A56FF0. It carries a `// Debt (R3 ...)` line, since the declaration-only control measured
    DIFFER(307v265).
  - Name fix queued: 0x00A56FF0 is bound under a stand-in spelling.
- **0x0069A2A0 port (R-NFB12-2).** The new add-only opt-in engine/CTCCameraPointGeneralCase.h
  FABLE_RETAIL_CTCCAMERAPOINTGENERALCASE_GETTERS_INLINE holds GetFOV and the five general-case getters as inline bodies (FableWin S_FRAMEPROC
  `marked inline`).
  - The row drops its strong copies. It stays RELOCATION_MATCH (`--recheck-landed`), with pick-any 11 EQ, 0 NEQ.
  - The unary plus `return +(member);` is the landed rows' text; plain returns give DIFFER(1484v1452).
  - A probe of A's 0x0069E2E0 on the opt-in (its lines 44-50 dropped, plus the define) gives RELOCATION_MATCH. A ports that row.

Descriptive names: 0x00C71E10 / 0x00C71E90 (one source, the GameCODA SDK).
