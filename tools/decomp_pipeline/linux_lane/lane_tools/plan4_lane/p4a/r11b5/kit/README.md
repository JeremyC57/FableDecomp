# PLAN4 kit P4A_R11B5: R11b + R11c sibling-anchored signature rows, 19 selves respelt onto their two-PDB virtual signatures (19 tracker moves)

Staged and gated; nothing is landed. PLAN4 agent A, round 14: the fourth kit of the R11b family. Each self is a C7 / F1 tier-C PDB-hint row and
the sole owner of an RTTI vftable slot. The slot's meaning comes from an agree_pdb override in a SIBLING class at the same slot of a common base
(R11c). As in P4A_R11B2, the respells change parameter or return types (pointer -> reference, struct -> class return, long -> bool / float,
non-const -> const). Rulings: R11b, R11c, R11d items b and c.

- Gated on origin tip 37d014f1a6 (`logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_P4A_R11B5_GATES_PASS` (run 2).
- **Queue subject:** `land: R11b sibling-anchored signature corrections, 19 PDB-hint selves onto their two-PDB virtual signatures, 19 tracker moves (PLAN4 kit P4A_R11B5)`
- **Body:** `19 selves respelt in place onto their Ego_r + FableWin virtual signatures (row-local models only; one row moves onto the existing CTCBase.h retail-branch opt-in). Placement: R11b + R11c (a sibling class's agree_pdb override at the same slot of a common base at offset 0, col 0; calibration clean), proof table R11B_PROOF.tsv. No table line besides the 19 self_symbols replacements. 19 tracker moves agree_unverified -> agree_pdb. 1 T3 line (0x00B06060).`

**Tracker moves: 19**, all `agree_unverified -> agree_pdb`. EXPECTED_MOVES.tsv equals the tracker dry run (`logs/TRACKER_DRY.txt`). No address
gains a spelling.

| kind | screened | passed | failed | unopened |
|---|---:|---:|---:|---:|
| R11b + R11c sibling-anchored signature (pass_kinds `signature`, anchor `sibling/...`) | 20 | 19 | 0 | 1 (0x00B06060: base call through the split 0x00B21630) |

## Placement evidence (`R11B_PROOF.tsv`; logic $S/p4a/r11b5/proof.py)
- R11b tests 1, 2 and 4 as in P4A_R11B2 (one slot, own class, col 0; every RTTI base differs at the slot; tier C, no contradicts).
- R11c 1: slot N exists in the common base's own vftable (`_purecall` 0x00BFEA08 in 16 rows; CTCBase bodies 0x006868D0 / 0x00686910;
  NUISystem::CUIInterface's 0x00530260).
- R11c 2: the common base is at offset 0 in the hint's class and in the anchor's class (`rtti_bases.tsv` @0), and the anchor sits at the same
  slot at col 0.
- R11c 3: the R11d calibration (r12/CALIB.tsv) shows `agree` for every family these rows touch that has two or more agree_pdb bodies
  (CActionEventBase 1 and 3, CTCBase 12 and 16, CPSCBase 15 / 18 / 20, NShape::CShape 4, CLocalDetailPrimitiveBase 8, CUIInterface 2); the 7
  WriteBinary rows' family (CPSCBase slot 16) has one agree_pdb body, the anchor 0x00AFEE00, so nothing can disagree.
- R11c 4: no anchor was placed by R11b, and every anchor is outside the kit.
- R11d item b: hint and anchor names are virtual in both PDBs. R11d item c: every row, base, common-base and anchor address is a landed row
  or `_purecall`.

## Rows (19 in place; no source renamed, no shared header changed)
The lane probe (`cmpall`, each row's catalog flags) gives BYTES EQ 19 / 19 against HEAD; every COMDAT shared with HEAD is identical; the symbol
diff is the respelt self only (no callee relocation changes).

| row | new self (Ego_r + FableWin) | was | class, vftable, slot | common base / its slot body | anchor | model change |
|---|---|---|---|---|---|---|
| 0x00543EE0 | `?Draw@CParticleEffect@NUISystem@@UAEXAAVCIEngine@@PAVCEnginePrimitiveHandle@@JPAJPAVCComponent@2@@Z` | `?Draw@CParticleEffect@NUISystem@@UAEXJJJJJ@Z` | NUISystem::CParticleEffect 0x0124735C slot 2 | NUISystem::CChangingStateComponent / 0x00530260 | sibling 0x005502E0 `?Draw@CMesh@NUISystem@@UAEXAAVCIEngine@@PAVCEnginePrimitiveHandle@@JPAJPAVCComponent@2@@Z` | both Draw declarations take the PDB parameters (CIEngine&, CEnginePrimitiveHandle*, long, long*, CComponent*) |
| 0x00695480 | `?Alloc@CActionEventCameraShake@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | `?Alloc@CActionEventCameraShake@NCreatureAction@@UBEPAUCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | NCreatureAction::CActionEventCameraShake 0x0125C0FC slot 3 | NCreatureAction::CActionEventBase / 0x00BFEA08 | sibling 0x006955D0 `?Alloc@CActionEventExplosion@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | CActionEventBase is a class (PAV return), was a struct |
| 0x006954F0 | `?Alloc@CActionEventSound@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | `?Alloc@CActionEventSound@NCreatureAction@@UBEPAUCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | NCreatureAction::CActionEventSound 0x0125C11C slot 3 | NCreatureAction::CActionEventBase / 0x00BFEA08 | sibling 0x006955D0 `?Alloc@CActionEventExplosion@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | same |
| 0x00695560 | `?Alloc@CActionEventShot@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | `?Alloc@CActionEventShot@NCreatureAction@@UBEPAUCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | NCreatureAction::CActionEventShot 0x0125C13C slot 3 | NCreatureAction::CActionEventBase / 0x00BFEA08 | sibling 0x006955D0 `?Alloc@CActionEventExplosion@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | same |
| 0x00695710 | `?Alloc@CActionEventRemoveObject@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | `?Alloc@CActionEventRemoveObject@NCreatureAction@@UBEPAUCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | NCreatureAction::CActionEventRemoveObject 0x0125C1A0 slot 3 | NCreatureAction::CActionEventBase / 0x00BFEA08 | sibling 0x006955D0 `?Alloc@CActionEventExplosion@NCreatureAction@@UBEPAVCActionEventBase@2@JAAVCThingCreatureBase@@AAVCGameCameraManager@@@Z` | same |
| 0x00728400 | `?Copy@CTCRandomAppearanceMorph@@UAEXABVCTCBase@@@Z` | `?Copy@CTCRandomAppearanceMorph@@QAEXABV1@@Z` | CTCRandomAppearanceMorph 0x0126653C slot 12 | CTCAppearanceMorphBase / 0x006868D0 | sibling 0x0071CD90 `?Copy@CTCHeroMorph@@UAEXABVCTCBase@@@Z` | CTCBase from the header retail branch (existing opt-in); Copy(const CTCBase&) with a static_cast to the same class |
| 0x007611C0 | `?IsPosInShape@CBasicShape@NShape@@UBE_NABVC3DVector@@@Z` | `?IsPosInShape@CBasicShape@NShape@@UAEEABVC3DVector@@@Z` | NShape::CBasicShape 0x0126A31C slot 4 | NShape::CClosedShapeBase / 0x00BFEA08 | sibling 0x007610D0 `?IsPosInShape@CSubdivisionTriangle@NShape@@UBE_NABVC3DVector@@@Z` | const, bool return (same `xor al,al` / `mov al,1`) |
| 0x007803F0 | `?OnSetInLimbo@CTCFlammable@@UAEX_N@Z` | `?OnSetInLimbo@CTCFlammable@@QAEXH@Z` | CTCFlammable 0x0126B1A4 slot 16 | CTCBase / 0x00686910 | sibling 0x0077CDD0 `?OnSetInLimbo@CTCHighlightItem@@UAEX_N@Z` | rewritten as the bool virtual |
| 0x00870C50 | `?Dispatch@CActionEventSound@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z` | `?Dispatch@CActionEventSound@NCreatureAction@@QAEXABUCActionEventContext@2@@Z` | NCreatureAction::CActionEventSound 0x0125C11C slot 1 | NCreatureAction::CActionEventBase / 0x00BFEA08 | sibling 0x00871A10 `?Dispatch@CActionEventRemoveObject@NCreatureAction@@UAEXAAVCCreatureActionBase@@@Z` | virtual, (CCreatureActionBase&) |
| 0x00AF9620 | `?WriteBinary@CPSCRenderSprite@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | `?WriteBinary@CPSCRenderSprite@NParticleEngine@@QAEXPAVCDataOutputStream@@@Z` | NParticleEngine::CPSCRenderSprite 0x0129F67C slot 16 | NParticleEngine::CPSCBase / 0x00BFEA08 | sibling 0x00AFEE00 `?WriteBinary@CPSCRenderMesh@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | polymorphic local CPSCBase block (pad 0xc -> vptr + 8); const, reference |
| 0x00B0B370 | `?DatabaseCopy@CPSCUpdateNormal@NParticleEngine@@UAEXABVCPSCBase@2@@Z` | `?DatabaseCopy@CPSCUpdateNormal@NParticleEngine@@QAEXPBVCPSCBase@2@@Z` | NParticleEngine::CPSCUpdateNormal 0x0129FC1C slot 18 | NParticleEngine::CPSCBase / 0x00BFEA08 | sibling 0x00B163A0 `?DatabaseCopy@CPSCOrbit@NParticleEngine@@UAEXABVCPSCBase@2@@Z` | virtual, const reference |
| 0x00B0B5C0 | `?WriteBinary@CPSCUpdateNormal@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | `?WriteBinary@CPSCUpdateNormal@NParticleEngine@@QAEXPAVCDataOutputStream@@@Z` | NParticleEngine::CPSCUpdateNormal 0x0129FC1C slot 16 | NParticleEngine::CPSCBase / 0x00BFEA08 | sibling 0x00AFEE00 `?WriteBinary@CPSCRenderMesh@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | polymorphic local CPSCBase block; const, reference |
| 0x00B0C7B0 | `?GetComponentCost@CPSCUpdateNormal@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z` | `?GetComponentCost@CPSCUpdateNormal@NParticleEngine@@QAEXAAVCParticleSystemCost@2@JJJ@Z` | NParticleEngine::CPSCUpdateNormal 0x0129FC1C slot 20 | NParticleEngine::CPSCBase / 0x00BFEA08 | sibling 0x00AF90C0 `?GetComponentCost@CPSCRenderSprite@NParticleEngine@@UAEXAAVCParticleSystemCost@2@ABVCParticleSystem@2@MM@Z` | 0x9C-byte head becomes a polymorphic local base; (cost&, const CParticleSystem&, float, float) |
| 0x00B12EF0 | `?WriteBinary@CPSCEmitterGeneric@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | `?WriteBinary@CPSCEmitterGeneric@NParticleEngine@@QAEXPAVCDataOutputStream@@@Z` | NParticleEngine::CPSCEmitterGeneric 0x012A002C slot 16 | NParticleEngine::CPSCBase / 0x00BFEA08 | sibling 0x00AFEE00 `?WriteBinary@CPSCRenderMesh@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | polymorphic local CPSCBase block; const, reference |
| 0x00B163E0 | `?WriteBinary@CPSCOrbit@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | `?WriteBinary@CPSCOrbit@NParticleEngine@@QAEXPAVCDataOutputStream@@@Z` | NParticleEngine::CPSCOrbit 0x012A0374 slot 16 | NParticleEngine::CPSCBase / 0x00BFEA08 | sibling 0x00AFEE00 `?WriteBinary@CPSCRenderMesh@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | const, reference |
| 0x00B16F60 | `?ReadBinary@CPSCOrbit@NParticleEngine@@UAEXAAVCDataInputStream@@@Z` | `?ReadBinary@CPSCOrbit@NParticleEngine@@QAEXPAVCDataInputStream@@@Z` | NParticleEngine::CPSCOrbit 0x012A0374 slot 15 | NParticleEngine::CPSCBase / 0x00BFEA08 | sibling 0x00B149D0 `?ReadBinary@CPSCEmitterGeneric@NParticleEngine@@UAEXAAVCDataInputStream@@@Z` | polymorphic local CPSCBase block; reference |
| 0x00B17F70 | `?WriteBinary@CPSCAttractor@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | `?WriteBinary@CPSCAttractor@NParticleEngine@@QAEXPAVCDataOutputStream@@@Z` | NParticleEngine::CPSCAttractor 0x012A04AC slot 16 | NParticleEngine::CPSCBase / 0x00BFEA08 | sibling 0x00AFEE00 `?WriteBinary@CPSCRenderMesh@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | polymorphic local CPSCBase block; const, reference |
| 0x00B18950 | `?WriteBinary@CPSCLight@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | `?WriteBinary@CPSCLight@NParticleEngine@@QAEXPAVCDataOutputStream@@@Z` | NParticleEngine::CPSCLight 0x012A0624 slot 16 | NParticleEngine::CPSCBase / 0x00BFEA08 | sibling 0x00AFEE00 `?WriteBinary@CPSCRenderMesh@NParticleEngine@@UBEXAAVCDataOutputStream@@@Z` | polymorphic local CPSCBase block; const, reference |
| 0x00BFA0F0 | `?Load@CLocalDetailPrimitiveMesh@@UAE_NAAVCDataInputStream@@@Z` | `?Load@CLocalDetailPrimitiveMesh@@QAE_NPAVCDataInputStream@@@Z` | CLocalDetailPrimitiveMesh 0x012A7E04 slot 8 | CLocalDetailPrimitiveBase / 0x00BFEA08 | sibling 0x00BFB210 `?Load@CLocalDetailPrimitiveMeshZSpriteBatch@@UAE_NAAVCDataInputStream@@@Z` | the `void* __vftable` word becomes the class vptr; reference |

- The four Alloc rows' objects emit their class vftable (an inline constructor). The vtgate2 change is improvement-only, so it takes 4 VT_ACCEPT
  lines. Read against the kit's tables, the HEAD object has slot 3 BAD (the old PAU spelling) and the respelt object has slot 3 OK. Every other line
  equals the HEAD verdict: slots 1 and 2 are the HEAD placeholders v01 / v02, unchanged. Both verdicts are in `logs/vt_<addr>.expected` /
  `logs/vt_<addr>.head.txt`. Gate run 1 stopped there on 0x00695480 before the lines existed.
- Tests: all 19 behaviour tests are standalone models (own classes and bodies), so none is staged.

## Not built (T3_ADD.tsv, 1 line)
- **0x00B06060** CPSCSingleSprite::WriteBinary: the row ends with the qualified base call CPSCSplineBase::WriteBinary 0x00B21630 through the
  stand-in `?WriteBinary@CPSCSplineBase@NParticleEngine@@QAEXPAVCDataOutputStream@@@Z`. A const override cannot make that non-const pointer
  call, and 0x00B21630 is itself split (self UAEXAAV, PDB UBEXAAV; binder 0x00B1AFF0). Fix 0x00B21630 and its binders first.

## Tables
- self_symbols: 19 replaced in place. Step 3c unchanged. reloc_bindings: none. descriptive_names: none.

## Gates (`logs/land_check.log`, run 2)
- **1:** include_gate 19 changed paths, 0 includer lines, 0 not carried. **1e:** 0 gained warnings, 7 notes (new suffixed local bases with no
  shared header, members added to headered local models). HDR_AS_HEAD lists the 19 owners.
- **3:** 0 table lines; self_symbols 19 replaced in place. **3c:** 1,019 -> 1,019, widened or new 0.
- **3d:** 19 symbols (the old selves) leave the tables; 0 are still a live self; 0 landed objects define or reference any. **3b:** residual binders 0.
- **4:** 19 / 19 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf).
- **5:** pk_all EQ 2, NOADDR 39, **NEQ 0**; debt copies changed 0; 1 owner NEQ copy that its HEAD object also has, unchanged. No-home copies
  gained: 0 stopping, 0 listed.
- **6:** vtgate2: 4 objects with a vftable (the Alloc rows), all 4 as recorded in VT_ACCEPT.tsv (improvement only, above).
- **6b:** strong-definition 0 clashes, 2 HEAD debt (judged by the link). New-self definers: 0 outside objects define any of the 19 new selves.
  S2_CST-2: 342 candidate objects read, 0 define a new self, outside copies listed 0.
- **7 / 7b:** in-place kit; owner link of 19 objects: LNK2005 / LNK1169 0 (HEAD 0), gained 0. **7d:** LEAFEQ PASS 19 / 19.
- **8:** moves 19 == expected 19; 0 addresses gain a spelling. **8b:** 1 T3 line added.
- **N1_TOOLS3 lines:** NEQ 0; bookings 0; reached no-home copies stopping 0, listed 0; outside copies listed 0; 3d uncleared 0.
- LNK2005: 0 gained, 0 removed. LNK1169: 0 in both links.
- Runs: 1 stopped at step 6 (the Alloc improvement before VT_ACCEPT existed); 2 PASS.
