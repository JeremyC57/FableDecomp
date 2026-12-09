# Landing nfb25_salvoice (2026-12-09): the CSalVoice constructor, destructor, deleting destructor and IsCreated

Agent NFB25 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB25.md`, SalSw wave), coordinator account A. Agent README: AGENT_README.md.

- 0x00C596A0 `??0C3DAnimationUtil@@QAE@XZ` (a propagated label, T3 nf370) -> `??0CSalVoice@@QAE@XZ`; its base call is `??0CCodaObject@@QAE@XZ`.
- 0x00C3E4B0 `_Forward` stand-in -> `??1CSalVoice@@UAE@XZ` and 0x00C596C0 stand-in -> `??_GCSalVoice@@UAEPAXI@Z`: thin rows of the 0x00C596A0
  unit (the TU that emits `??_7CSalVoice` also emits both; retail has both, vftable 0x012B8F78 slot 0).
- 0x00C3F450 `?IsCreated@CSalBaseVoice@@UBE_NXZ` -> `?IsCreated@CSalVoice@@UBE_NXZ` (ruling R-NFB25-1: slot 6 of the CSalVoice table
  0x012B8F78 is this function; member name and slot-position basis unchanged from R-NFB18-1).
- Names: GameCODA SDK 2.10 SalBaseVoice.obj COMDATs (one source), five descriptive lines (the 0x00C3F450 line replaced).
- Header `engine/CSalVoice.h`: add-only opt-ins FABLE_RETAIL_CSALVOICE_PURE_SLOTS / _IMPLICIT_DTOR / _OUTOFLINE_CTOR / _RETAIL_SLOT_ORDER.
  Coordinator ppid: see PPID.txt (differ_raw=0); agent ppid 118 includers same. _OUTOFLINE_CTOR is retired when 0x00C59BA0 is respelt
  (R-NFB25-3).
- Tables: 2 adds (`??_7CSalVoice@@6B@` 012b8f78; `??1CSalVoice@@UAE@XZ` 00c3e4b0). Catalog: three rows gain `/O2 /Oy /W3 /EHsc` (without
  /EHsc VC7.1 inlines the implicit destructor into `??_G`, which is not retail's form).
- T3: the nf370 line is narrowed to 0x00C3F600 (R-NFB24-5).
- Gates: in GATES.txt (copied from the landing log).
- Not clean, accepted: relsym lists the vftable slots `?IsSoftware@CSalVoice` / `?Is3D@CSalVoice` as not in bindings (landed selves with no
  code reference, so no table line).
