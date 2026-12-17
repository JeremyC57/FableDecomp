# PLAN4 kit P4A_R11B2: R11b base-anchored signature rows, 17 selves respelt onto their two-PDB virtual signatures (18 tracker moves)

Staged and gated; nothing is landed. PLAN4 agent A, round 14: the third kit of the R11b family. Each self is a C7 / F1 tier-C PDB-hint row
and the sole owner of an RTTI vftable slot whose meaning comes from the agree_pdb body of an RTTI BASE at the same slot (R11b test 3, base anchor).
Unlike P4A_R11B1 / R11B3 (letters only), these respells change parameter or return types (pointer -> reference, long -> bool / unsigned long,
struct -> class, QAE -> UAE / MAE / UBE). Rulings: R11b, R11c (not needed: base anchors), R11d items b and c.

- Gated on origin tip 3ceb0f613b (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_R11B2_GATES_PASS` (run 4).
- **Queue subject:** `land: R11b base-anchored signature corrections, 17 PDB-hint selves onto their two-PDB virtual signatures, 3 stand-in callee bindings dropped, 18 tracker moves (PLAN4 kit P4A_R11B2)`
- **Body:** `17 selves respelt in place onto their Ego_r + FableWin virtual signatures (row-local models only; one row moves onto the existing CTCBase.h retail-branch opt-in). Placement: R11b with a base anchor (an RTTI base's agree_pdb body at the same slot), proof table R11B_PROOF.tsv. Three binders now call their target's other landed spelling, and the stand-in lines leave reloc_bindings (0x005BC4D8 CViewport stand-in, 0x0072E4C0 CTCMessage* stand-in, 0x004BE4E0 PrepareForDraw pointer stand-in). 18 tracker moves: 17 agree_unverified -> agree_pdb, 0x0072E4C0 split_unknown -> agree_unverified. 4 T3 lines (0x0054E4F0, 0x0077C160, 0x007E1990, 0x008ED2B0).`

**Tracker moves: 18.** EXPECTED_MOVES.tsv equals the tracker dry run (`logs/TRACKER_DRY.txt`); step 8 checks it. No address gains a spelling.

| kind | rows | moves |
|---|---:|---:|
| R11b base-anchored signature respell (self only) | 14 | 14 |
| R11b base-anchored signature respell + binder callee onto the target's other landed spelling | 3 (0x0072DAC0, 0x0072E560, 0x0082D080) | 3 |
| callee target whose last stand-in spelling leaves (0x0072E4C0 split_unknown -> agree_unverified) | 0 rows | 1 |
| per kit (P4A_R11B2) | 17 selves | 18 |

Also in the dry run (no move): 0x005BC4D8 split_unknown 3 -> 2 spellings, 0x004BE4E0 split_fixable 4 -> 3 spellings.

## Placement evidence (`R11B_PROOF.tsv`, `proof.py` logic: $S/p4a/r11b2/proof.py)
Columns: address, class, vftable, slot, anchor kind, anchor address and symbol, the base whose slot anchors it and that base's slot body, every
RTTI base's slot body, the function-start check of every address used, both PDBs' virtual / access flags for the hint and the anchor, note.
- R11b test 1: each address sits in exactly one slot, of its own class's vftable, col 0.
- R11b test 2: every RTTI base has a different body in that slot, or no slot.
- R11b test 3: the anchor is an RTTI base's own body at the same slot, agree_pdb before the kit, outside the kit; the hint's mangled tail
  (parameters, return, this-qualifier) equals the anchor's (`[exact]` in r12/pass_kinds.tsv), access letter aside.
- R11b test 4: every row is tier C in the r11 proof tables (no contradicts line).
- R11d item b: the hint and the anchor are virtual in both Ego_r and FableWin (TPI method records, `pdb_virtual` column).
- R11d item c: every row, base and anchor address is a landed row or `_purecall` 0x00BFEA08.

## Rows (17 in place; no source renamed, no shared header changed)
The lane probe (`cmpall`, each row's own catalog flags) gives BYTES EQ 17 / 17 against HEAD; every other COMDAT the row objects share with HEAD is
byte-identical (non-leaf check, debug sections aside). The symbol diff is the respelt self only, plus the three callee relocations below.

| row | new self (Ego_r + FableWin) | was | class, vftable, slot | anchor (agree_pdb, RTTI base, same slot) | model change |
|---|---|---|---|---|---|
| 0x0054C270 | `?ChangeState@CListArrow@NUISystem@@UAEXK@Z` | `?ChangeState@CListArrow@NUISystem@@QAEXJ@Z` | NUISystem::CListArrow 0x01248F94 slot 48 | base 0x0052E710 `?ChangeState@CComponent@NUISystem@@UAEXK@Z` | local base CChangingStateComponent_0054c270 polymorphic (`virtual ~`, pad 0x18c -> 0x188); `unsigned long` parameter |
| 0x0056BE00 | `?GlobalUpdate@CTCBoastUI@@UAEX_N@Z` | `?GlobalUpdate@CTCBoastUI@@QAEXJ@Z` | CTCBoastUI 0x0124DCFC slot 26 | base 0x006869A0 `?GlobalUpdate@CTCBase@@UAEX_N@Z` | local CTCBase polymorphic in place of the `void* __vftable` word; `bool` parameter |
| 0x00657D90 | `?DrawExpressionList@CDrawAbilityButtonsPC@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@M@Z` | `?DrawExpressionList@CDrawAbilityButtonsPC@NPlayerGui@@QAEXPAVCEnginePrimitivePrepareInfo@@M@Z` | NPlayerGui::CDrawAbilityButtonsPC 0x0125A7D8 slot 7 | base 0x006571B4 `?DrawExpressionList@CDrawAbilityButtons@NPlayerGui@@MAEXABVCEnginePrimitivePrepareInfo@@M@Z` | placeholder slot v07 becomes the protected declaration; const reference; slot-9 call passes the reference |
| 0x006A98C0 | `?DrawGetEditDrawInfo@CThingPlayerCreature@@UBE_NMPAVCEditEngineDrawInfo@@@Z` | `?DrawGetEditDrawInfo@CThingPlayerCreature@@QAE_NHH@Z` | CThingPlayerCreature 0x012457FC slot 25 | base 0x006A4E90 `?DrawGetEditDrawInfo@CThingPhysical@@UBE_NMPAVCEditEngineDrawInfo@@@Z` | rewritten as the const virtual (float, CEditEngineDrawInfo*) |
| 0x0071B040 | `?HandleMessage@CTCEmoteIcon@@UAEXABVCMessageBase@NTCMessages@@@Z` | `?HandleMessage@CTCEmoteIcon@@QAEXPBVCTCMessage@@@Z` | CTCEmoteIcon 0x01265ABC slot 27 | base 0x006869B0 `?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z` | CTCBase from the header retail branch (`FABLE_RETAIL_CTCBASE`, existing opt-in); local NTCMessages::CMessageBase (no shared header) |
| 0x0072AB40 | `?OnSerialise@CTCSpecialAbilities@@UAEXAAVCPersistContext@@_N@Z` | `?OnSerialise@CTCSpecialAbilities@@UAEXPAVCPersistContext@@J@Z` | CTCSpecialAbilities 0x0126683C slot 1 | base 0x00686960 `?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z` | reference + `bool` parameters |
| 0x0072DAC0 | `?DrawPreparePrimitivesForRendering@CTCInventoryMagic@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | `?DrawPreparePrimitivesForRendering@CTCInventoryMagic@@QAEXPAUCViewport@@@Z` | CTCInventoryMagic 0x012668EC slot 11 | base 0x006868C0 `?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | const reference; the helper 0x005BC4D8 is called through its other landed binding DrawInventoryFrame (table delete of the CViewport stand-in) |
| 0x0072E560 | `?HandleMessage@CTCMeshAutomaticEntityCreator@@UAEXABVCMessageBase@NTCMessages@@@Z` | `?HandleMessage@CTCMeshAutomaticEntityCreator@@QAEXPAUCTCMessage@@@Z` | CTCMeshAutomaticEntityCreator 0x0123A54C slot 27 | base 0x006869B0 `?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z` | local NTCMessages::CMessageBase; CatchMessage called through 0x0072E4C0's own self spelling (table delete of the CTCMessage* stand-in) |
| 0x0072EE30 | `?GlobalUpdate@CTCActionUseBuyHouse@@UAEX_N@Z` | `?GlobalUpdate@CTCActionUseBuyHouse@@QAEXJ@Z` | CTCActionUseBuyHouse 0x01266A7C slot 26 | base 0x006869A0 `?GlobalUpdate@CTCBase@@UAEX_N@Z` | local CTCBase polymorphic in place of the `void* __vftable` word; `bool` parameter |
| 0x00761B10 | `?DrawPreparePrimitivesForRendering@CTCShapeManager@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | `?DrawPreparePrimitivesForRendering@CTCShapeManager@@QAEXPAVCEnginePrimitivePrepareInfo@@@Z` | CTCShapeManager 0x0126A2A4 slot 11 | base 0x006868C0 `?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | local CTCBase polymorphic; const reference |
| 0x007B7DE0 | `?DrawPreparePrimitivesForRendering@CTCOverheadDisplay@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | `?DrawPreparePrimitivesForRendering@CTCOverheadDisplay@@UAEXJ@Z` | CTCOverheadDisplay 0x0126DA94 slot 11 | base 0x006868C0 `?DrawPreparePrimitivesForRendering@CTCBase@@UAEXABVCEnginePrimitivePrepareInfo@@@Z` | const reference parameter (unused) |
| 0x007F8B60 | `?HandleMessage@CTCParticleAttacher@@UAEXABVCMessageBase@NTCMessages@@@Z` | `?HandleMessage@CTCParticleAttacher@@UAEXPAUCTCMessage@@@Z` | CTCParticleAttacher 0x0124176C slot 27 | base 0x006869B0 `?HandleMessage@CTCBase@@UAEXABVCMessageBase@NTCMessages@@@Z` | local NTCMessages::CMessageBase; const reference |
| 0x00812370 | `?OnSerialise@CTCSearchableContainer@@MAEXAAVCPersistContext@@_N@Z` | `?OnSerialise@CTCSearchableContainer@@UAEXPAVCPersistContext@@_N@Z` | CTCSearchableContainer 0x012431F4 slot 1 | base 0x00686960 `?OnSerialise@CTCBase@@MAEXAAVCPersistContext@@_N@Z` | protected; reference; the base call keeps its landed binding (0x0074E240 is still split) |
| 0x0082D080 | `?DrawPreparePrimitivesForRendering@CThingBuilding@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z` | `?DrawPreparePrimitivesForRendering@CThingBuilding@@QAE_NPAVCEnginePrimitivePrepareInfo@@@Z` | CThingBuilding 0x0124509C slot 36 | base 0x006A64D0 `?DrawPreparePrimitivesForRendering@CThingPhysical@@UAE_NABVCEnginePrimitivePrepareInfo@@@Z` | const reference; the appearance call binds 0x004BE4E0's PDB self `Draw` (table delete of the PrepareForDraw pointer stand-in) |
| 0x009FDCB0 | `?GetDebugMemoryInUse@CFrameData@CGraphicInfoFrame@@UBEKXZ` | `?GetDebugMemoryInUse@CFrameData@CGraphicInfoFrame@@QBEJXZ` | CGraphicInfoFrame::CFrameData 0x0129C89C slot 8 | base 0x009FBF00 `?GetDebugMemoryInUse@CResource@@UBEKXZ` | 0x1C-byte head becomes a polymorphic local base; `unsigned long` return |
| 0x00AF9310 | `?Initialise@CPSCRenderSprite@NParticleEngine@@UAE_NPAVCIEngine@@AAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AAVCEnginePrimitiveHandle@@@Z` | `?Initialise@CPSCRenderSprite@NParticleEngine@@QAE_NPAVCIEngine@@PAVCParticleSystem@2@PAV?$CParticleUpdateParameters@KK@2@PAVCEnginePrimitiveHandle@@@Z` | NParticleEngine::CPSCRenderSprite 0x0129F67C slot 28 | base 0x00AF2AB0 `?Initialise@CPSCBase@NParticleEngine@@UAE_NPAVCIEngine@@AAVCParticleSystem@2@ABV?$CParticleUpdateParameters@KK@2@AAVCEnginePrimitiveHandle@@@Z` | system / parameters / parent handle are references |
| 0x00BFA8A0 | `?RelocateData@CLocalDetailPrimitiveMeshZSpriteBatch@@UAEXJPAX0J@Z` | `?RelocateData@CLocalDetailPrimitiveMeshZSpriteBatch@@UAEXPAXPAD1K@Z` | CLocalDetailPrimitiveMeshZSpriteBatch 0x012A82D8 slot 1 | base 0x00BDF700 `?RelocateData@CLocalDetailPrimitiveBase@@UAEXJPAX0J@Z` | (long, void*, void*, long); the two bases read as char* |

### The three binder callee changes (TABLE_CHANGES: 3 deletes)
| row | callee | was (stand-in, only witness this row) | now (already in the tables) | target status (dry run) |
|---|---|---|---|---|
| 0x0072DAC0 | 0x005BC4D8 | `?DrawPreparePrimitives@CTCInventoryBase@@QAEXPAUCViewport@@J@Z` | `?DrawInventoryFrame@CTCInventoryBase@@QAEXABVCEnginePrimitivePrepareInfo@@_N@Z` (binding, witness 0x0061B3C0) | split_unknown, 3 -> 2 spellings |
| 0x0072E560 | 0x0072E4C0 | `?CatchMessage@CTCMeshAutomaticEntityCreator@@QAEXPAUCTCMessage@@@Z` | `?CatchMessage@CTCMeshAutomaticEntityCreator@@QAEXABUCMessageOnMeshReplaced@@@Z` (the target's self) | split_unknown -> agree_unverified |
| 0x0082D080 | 0x004BE4E0 | `?PrepareForDraw@CTCGraphicAppearance@@QAEXPAVCEnginePrimitivePrepareInfo@@@Z` | `?Draw@CTCGraphicAppearance@NGraphicAppearance@@QAEXABVCEnginePrimitivePrepareInfo@@@Z` (the target's self and PDB spelling) | split_fixable, 4 -> 3 spellings |

- `DrawInventoryFrame` is a made-up name (0x005BC4D8's self is the placeholder `?Hook@T@@QAEXHH@Z`; the PDBs' CTCInventoryBase declares only
  Draw / Draw2DText / DrawInventory*Text). It is chosen because its parameter types are this override's; the address stays split_unknown
  and its naming is open (not this kit's).
- `CMessageOnMeshReplaced` (0x0072E4C0's self) is not checked against the PDB here; the row only stops using a second, invented spelling.
- RESIDUAL_OK (2 lines): the old CatchMessage spelling's text hits are the target row itself and its standalone test; the old PrepareForDraw
  pointer spelling's text hit 0x00835AC0 binds the const-reference spelling. Step 3d's compiled census finds 0 objects for each.

## Not built or dropped (T3_ADD.tsv, 4 lines)
- **0x0054E4F0** (built, dropped after gate run 3): moving `engine/CCountedPointer.h` to file scope (the PDB's CCountedPointer is global)
  renames the row's inline CCountedPointer<NUISystem::CAction> copies onto the global instance, and ReleaseData / ShareData grade NEQ
  against their landed homes 0x00429160 / 0x0053CEAE. Needs the counted-pointer unit (agent B, D5) first.
- **0x0077C160, 0x007E1990** (not built): the parameter becomes the STLport `std::vector<CMeshInfo>`, so the push_back callee
  `_M_insert_overflow` 0x007091A0 (4 table spellings) or the TU's same-TU stand-in moves onto the STLport instance: agent B's unit
  (also in `$S/p4a/for_B.tsv`). Their slot is in the CAGraphicAppearanceComponent sub-vftable (col 12), so the R11b proof here does not
  show placement for them; they need a placement re-check when reopened.
- **0x008ED2B0** with binder 0x0074E240 (not built): the split stays unless 0x0074E240 calls the new spelling, which needs a class named
  CTCContainer in that row; `engine/CTCContainer.h` exists (4 includers), so a new local model is a step-1e stop. Route: a guarded
  override-only opt-in on CTCContainer.h (protected `virtual void OnSerialise(CPersistContext&, bool)`, CTCBase slot 1, F1-H1 test),
  then 0x0074E240 includes it. A question to the coordinator.

## Tables
- self_symbols: 17 replaced in place. Step 3c 1,019 -> 1,019, widened or new 0.
- reloc_bindings: 3 deletes (above). descriptive_names: none. RESIDUAL_OK: 2 lines.

## Tests
All 17 behaviour tests are standalone models with their own local classes and bodies (none links the row object), so none is staged.

## Gates (`logs/land_check.log`, run 4)
- **1:** include_gate 17 changed paths, 0 includer lines, 0 not carried. **1e:** 0 gained warnings, 8 notes (new local classes with no shared
  header: NTCMessages::CMessageBase, CMessageOnMeshReplaced, CFrameDataBase_009fdcb0; members added to headered local models). HDR_AS_HEAD lists the 17 owners.
- **3:** 3 table lines (3 deletes, 0 misses); multi-target 44 -> 44. **3c:** 1,019 -> 1,019, widened or new 0.
- **3d:** 20 symbols leave the tables (17 old selves, 3 stand-in callees); 0 are still a live self; 0 landed objects define or reference any.
  **3b:** residual binders 0 (with the 2 RESIDUAL_OK lines).
- **4:** 17 / 17 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf).
- **5:** pk_all EQ 5, NOADDR 40, **NEQ 0**; debt copies changed 0; 5 owner NEQ copies that their HEAD objects also have, unchanged.
  No-home copies gained: 0 stopping, 0 listed.
- **6:** vtgate2: 1 object with a vftable (0x009FDCB0's `??_7CSurface@@6B@`), OK.
- **6b:** strong-definition 0 clashes, 1 HEAD debt (judged by the link). New-self definers: 0 outside objects define any of the 17 new selves.
  S2_CST-2: 272 candidate objects read, 0 define a new self, outside copies listed 0.
- **7 / 7b:** in-place kit; owner link of 17 objects: LNK2005 / LNK1169 0 (HEAD 0), gained 0. **7d:** LEAFEQ PASS 17 / 17.
- **8:** moves 18 == expected 18; 0 addresses gain a spelling. **8b:** 4 T3 lines added.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0, listed 0; outside copies listed 0; 3d uncleared 0.
- LNK2005: 0 gained, 0 removed. LNK1169: 0 in both links.
- Runs: 1 stopped at 3b (two RESIDUAL_OK lines added); 2 stopped at step 1 (a staging slip: head sha1 read from an applied tree); 3 stopped at
  step 5 (0x0054E4F0's renamed counted-pointer copies, NEQ 2: the row was dropped to T3); 4 PASS.

## Passed / failed / unopened per kind
| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| R11b base-anchored signature (task list of 20 + 0x008ED2B0) | 21 | 17 | 1 (0x0054E4F0, step 5 NEQ of renamed counted-pointer copies) | 3 (0x0077C160, 0x007E1990 STLport; 0x008ED2B0 header claim) |
