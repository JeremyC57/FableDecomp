# Landing fix1_r1 (2026-12-10, account A, agent FIX1): 0x009E15E0 is std::vector<CQuickDrawTriInfo>::erase, now byte-exact

The row was in the landed catalog but never byte-matched (DIFFER(99v99), TCC_FAIL; full scan 2026-12-09). It is re-authored as the STLport
`vector::erase` of the shared stlport/fable_containers.h (opt-in `FABLE_RETAIL_STLP_COPY_NOINLINE`) over engine/CQuickDrawTriInfo.h (opt-in
`FABLE_RETAIL_CQUICKDRAWTRIINFO_COPY`); both opt-ins already exist, so no header changes. New behaviour test. RELOCATION_MATCH PASS, non-strict
and strict.
- Name: the self becomes `?erase@?$vector@VCQuickDrawTriInfo@@V?$allocator@VCQuickDrawTriInfo@@@std@@@std@@QAEPAVCQuickDrawTriInfo@@PAV3@0@Z`,
  the symbol its caller 0x009DA9F0 already binds (Ego_r 0x00B342B0 and FableWin 0x030E6E90 name vector<CQuickDrawTriInfo>::erase). Catalog
  relabel: TextureCache_MoveAndCleanup -> std::vector<CQuickDrawTriInfo>::erase.
- Table: 3 adds on witness 009e15e0 (`__copy` 009de940, pk EQ there; `CTexture::Uninitialise` 009f9f70; `CWideString::~CWideString` 0099b510).
- Tracker: no move (0x009E15E0 already agree_std from its caller's binding). Purity genuine.
- T3 nf401 0x009E15E0 is resolved by this re-author and closed (`T3_CLOSED.tsv`).
- Table: three adds, witness 009e15e0. Two were already bound (`?Uninitialise@CTexture@@QAEXXZ` 009f9f70, `??1CWideString@@QAE@XZ` 0099b510; kept as TABLE_CHANGES.dup.tsv in the agent run) and are not re-added; the STLport `__copy` instance at 009de940 is added.
