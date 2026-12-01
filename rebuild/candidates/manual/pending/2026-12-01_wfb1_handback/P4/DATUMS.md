# DATUMS (WFB1P4)
Baked addresses of pool 4 and what each is (rebuild/oracles/data_vas.tsv kind; symbol the new source binds; PDB sets, exact greps):
- 0x0123634C .rdata vftable, RTTI CEngineLocalDetailObjectDef: `??_7CEngineLocalDetailObjectDef@@6B@` (Ego_d carved: one PDB); tabled (witness 00477cd2). B4 0x0047756C.
- 0x0129BA20 .rdata vftable, RTTI CVertexBufferWin32: `??_7CVertexBufferWin32@@6B@` (Ego_d carved: one PDB); tabled (00bb63a0). B4 0x00B564C0.
- 0x0129F644 / 0x0129F650 .rdata vftables, RTTI CDynamicObjectHeap<156,2100> / <116,529>: the template spellings (no PDB set: RN-B4-3); both tabled
  (00af87c0 / 00af8ca0). 0x0129F650 also carries two landed stand-in spellings from rows outside the pool. B4 0x00AF89F0 (0x0129F644); the header-lane thunk drafts 0x0122AC90 / 0x0122ACB0.
- 0x012B90EC .rdata vftable, no RTTI (GameCODA): `??_7CSalThread@@6B@` (SDK name, agree_std record; tabled, witness 00c5ed90). B4 0x00C5E480.
- 0x013BAE00 .data: the anonymous-namespace CCharString STrapCycle (Ego_r / FableWin name its dynamic initializer and atexit destructor;
  registered descriptive, style). B4 0x00788198 adds its per-TU ?A0x spelling (merged by the tracker).
- 0x014401B8 .idata: MSVCR71.dll!_strrev (import directory; data_vas agrees). `__imp___strrev`, a new table pair (agree_std record). B4 0x00C0C950.
- 0x013D7E50 / 0x01427E20 .bss: the static heaps LOCAL_HEAP_CParticle / (LOCAL_HEAP_CDecal, tabled ?DecalHeap: RN-B4-2), bound by the two header-lane thunk drafts (no table change).
- 0x013B8A1C .data: `?PCurrentThingManager@CThing@@0PAVCThingManager@@A` (Ego_d carved; the pool file's `g_theMgr@BlendMgr` label is another row's
  stand-in). Header-lane row 0x004C7AC0 binds it through engine/CThing.h in the draft.
- 0x0129A7CC / 0x01231710 .rdata vftables CInitBaseClass / CBaseClass (Ego_d carved). Header-lane row 0x0099A410. 0x01231710 has three tabled spellings
  (??_7CBaseClass, ??_7CBaseClassNative, ??_7CEventBase: stand-ins of other rows); the draft emits ??_7CBaseClass@@6B@.
- 0x012B3820 .rdata vftable, no RTTI, stand-in ??_7CEventSubscription_00c23c10@@6B@. Held row 0x00C22A00 (RN-B4-1).
No folded datum (NF520) is touched by a ported row.
