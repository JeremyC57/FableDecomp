# wfr1 landing, part 2 (2026-12-01): wfn3 naming batches N1 and N2, 20 rows

Part 1 (header units): `batches/2026-12-01_landing_wfh4_defs/README.md`. Porter and adversarial verifier per pool.

| Batch | Rows | What |
|---|---|---|
| n1 | 0042d9a0 | `??_GCDefPointeeBase` on `engine/CDefPointeeBase.h`; slot-0 pair of `??_7CDefPointeeBase@@6B@` tabled (HAND, witness 0x00453B15) |
| n1 | 0045264e 00453ba8 | implicit `CHitLocationsDef` constructor on the header (owner) and its Option S thin row `??_GCHitLocationsDef`; 0x00453BC4 closes |
| n1 | 004df9cc 004da5e2, 004df9ef 004da5fe | `~vector<CPrizeScoreDef>` / `~vector<CShoveHaPennyRegionDef>` and their `std::__destroy_aux` callees as header instantiations |
| n2 | 005db470 005e0010 | `CAnimComponentStrikeSpeedMultiplier::Clone` and its deleting destructor |
| n2 | 00880200 008e5480 007243c0 | `CTCPhysicsBase::GetGroundSizeZAt` (was the made-up GetGroundHeight) with both binders; header declaration respelled under its existing opt-in |
| n2 | 00a19b50 00a19b60, 00a63240 00a63140 | `CANavQuadTreeNode::GetNeighbours` (both), `CVertexBufferWin32::DoLock` / `DoSizeof`; their slot pairs tabled (HAND) |
| n2 | 0087b910, 0096aad0, 00b48e10, 00c3d7b0 | `NCameraModes::CTrack::UpdateDesiredPos`, binder of `GetValidJumpPosition`, `CDynamicObjectHeap<56,16>::Release`, `~CCodaListener` (last baked-address row of this pool; GameCODA SDK names, descriptive) |

- Gates: pre / land (7 + 13 landed, 0 held) / hand / relabel / tracker (exactly the 18 expected moves; agree_pdb 32,816 -> 32,831,
  agree_std 5,346), re-witness OK on both, pk OK on n1. pk n2: 35 `EQ_AMBIG` lines for the gained `??_GCIVCountedPointeeBase` of
  0x005E0010, every one EQ 31 / 31 (R-WFB1-AMBIG). Purity: all 20 genuine (0x00C3D7B0 was `baked_address`: 40 of 48 fixed).
- Coordinator changes to the hand-backs:
  - N2 TABLE_CHANGES deleted `?GetCombatTypeDef@CThing@@QAEPAVCCombatTypeDef@@XZ` -> 0x00666D10 although landed 0x008B8BC0 still
    emits it (verifier V2): turned into a HAND rewitness.
  - N1 rows 0x004DA5E2 / 0x004DA5FE: two addresses that are not callers dropped from the Identity comment (verifier V1).
  - `engine/CTCPhysicsBase.h` was applied between the pre and land stages: HEAD's 0x007243C0 does not compile against the respelled
    declaration, so the stock land_all order (header first) fails `pre` (GOTCHAS).
- New split, stated and ruled (RN-N2-1): vftable 0x012B5A80 standin -> split_unknown (1 -> 2 spellings) until F-N2-3 respells the
  three rows that still spell it `??_7CMorphAction_00c3dcd0@@6B@`.
- Debt: `??1CCodaObject@@UAE@XZ` -> 0x00C4CF40 and `?Dtor@CDefClassBase@@QAEXXZ` -> 0x009FC550 are emitted untabled (NF530-7; F-N2-4);
  0x00662160 defines a row-local `CVertexBufferWin32::DoSizeof()` while 0x00A63140 now carries the PDB `DoSizeof` (one name, one
  address: naming pool item C-DOSIZEOF); 0x0087B910 keeps a row-local CTrack with a `virtual` slot respell (D-N2-1, RN-N2-3);
  0x004DA5E2 / 0x004DA5FE stay split_unknown until five binders respell (F-WN3A-4); the emitter census of unit 0x0042D9A0 is a
  sample of 3,705 rows (RN-WN3A-5: debt, the unit only adds and rewitnesses); most HEAD tests do not link their row (R-WFB1-TEST).
- Not landed from the pools: nine addresses of pool 1 go to the header lane with ready drafts (HEADER_QUEUE F-WN3A-1, F-WN3A-2).
- T3: `naming/T3_CLOSED_WFR1.tsv` (6 more lines closed). Rulings: BRIEF_NF_BATCH.md, top entry. Hand-back:
  `pending/2026-12-01_wfr1_handback/wfn3/`.
