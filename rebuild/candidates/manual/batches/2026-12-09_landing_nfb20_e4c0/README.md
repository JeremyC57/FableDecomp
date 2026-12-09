# Landing nfb20_e4c0 (2026-12-09): 0x00C3E4C0 takes the GameCODA SDK inline dtor ??1CSalSwBuffer@@UAE@XZ (R-NFB19-2)

Agent NFB20 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB20.md`, SalSw wave `pending/2026-12-08_nfb2_salsw_wave/`), coordinator account A. Agent README: AGENT_README.md.

- 0x00C3E4C0: the stand-in self -> `??1CSalSwBuffer@@UAE@XZ`, best-evidence (descriptive basis `one-source:gamecoda-sdk (inline pick-any dtor)`).
  The row uses the existing NF404 opt-in FABLE_RETAIL_CCODAOBJECTBASE_INLINE_DTOR. No header change.
- Binder ports: 0x00C5D0C0 and the atexit thunks 0x0122AE40 / 0x0122AE50 now spell the call. The unwind funclets 0x01215208 / 0x01216168 /
  0x012161F8 / 0x012162F8 are regraded but unchanged. Their parents' member classes are step-03 work (ICF rule: one self, with binders).
- Table: one add, `??1CSalSwBuffer@@UAE@XZ 00c3e4c0 00c5d0c0`.
  - The witness stage derived 2 more adds: the pre-existing g_AutoTinyThunkObject static pairs. They are not applied (F-NFB20-3, agent).
- Pick-any copies gained: `??1CCodaObjectBase` and `??_GCCodaObjectBase`, both symeq EQ against 0x00C3C830 / 0x00C3C840. They are accepted
  under R-NFB19-2 and recorded by the agent as D-NFB20-1.
- Gates: pre PASS; lander 8 landed, 0 held; multi-target 21 -> 21; tracker exactly the 1 expected move (00c3e4c0 standin -> agree_descriptive);
  pk --leaf OK, 0 NEQ debt; re-witness control 1 of 1; post PASS.
