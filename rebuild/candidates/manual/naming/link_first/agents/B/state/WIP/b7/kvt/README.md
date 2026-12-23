# B_VTCURES_1: the class tables of CPSCRenderMesh, CPSCDecalRenderer, CTCStockItem and CPSCRenderSprite are right in every slot

Account B link-first kit (B7), from sheet VT_CURES. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_VTCURES_1.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__, on one throwaway commit that held only the new header (the builder takes no new header; the commit was never pushed and is dropped; pre-checks and gate run on plain FullDecomp, `FILES.tsv` adds the header). Gated at __GATED__.

**Problem.** The objects of four landed constructors hold a class table with slots that point at stand-in names or at the wrong function. A link that takes such a table calls the wrong function, or does not resolve. The constructors' own bytes were right.

**Tables** (checked with `coordinator/vtgate2.py`)

| Row | Table | Slots | HEAD | Kit |
|---|---|---|---|---|
| 0x00B012E0 | CPSCRenderMesh 0x0129F96C | 32 | BAD | OK |
| 0x00B1DFD0 | CPSCDecalRenderer 0x012A09BC | 32 | BAD | OK |
| 0x004DC737 | CTCStockItem 0x01240C1C | 28 | BAD | OK |
| 0x00AFB7C0 | CPSCRenderSprite 0x0129F67C | 32 (one at HEAD) | BAD | OK |

The table 0x0122F598 of CEnginePrimitiveHandle in the same objects was BAD in all four and is OK.

**Cure.** The four constructors take their class from a shared header that declares every override of the table. Eleven landed slot functions get their PDB names, the four in slot 0 as thin rows (Option S) of the constructor that emits them:

| Row | Name now | Slot of | Source |
|---|---|---|---|
| 0x00AF29C0 | `NParticleEngine::CPSCBase::StartUpdate` | 8 | FableWin.pdb (one PDB); Ego_r.pdb gives the overrides the same signature |
| 0x00AF29D0 | `NParticleEngine::CPSCBase::Update` | 9 | FableWin.pdb (one PDB); the same |
| 0x00B1DB00 | `NParticleEngine::CPSCDecalRenderer::Update` | 9 | Ego_r.pdb and FableWin.pdb |
| 0x00B1BA10 | `NParticleEngine::CPSCDecalRenderer::WriteBinary` | 16 | Ego_r.pdb and FableWin.pdb |
| 0x00B1B810 | `NParticleEngine::CPSCDecalRenderer::DatabaseCopy` | 18 | Ego_r.pdb and FableWin.pdb |
| 0x00AFE480 | `NParticleEngine::CPSCRenderSprite::GetGUIName` | 6 | Ego_r.pdb and FableWin.pdb |
| 0x007F5070 | `CTCStockItem::FrameUpdate` | 9 | Ego_r.pdb and FableWin.pdb |
| 0x00B05AD0 | deleting destructor of `NParticleEngine::CPSCRenderMesh`, in 0x00B012E0 | 0 | Ego_d.pdb (one PDB) |
| 0x00B1FFA0 | deleting destructor of `NParticleEngine::CPSCDecalRenderer`, in 0x00B1DFD0 | 0 | Ego_r.pdb (one PDB) |
| 0x00AFE5A0 | deleting destructor of `NParticleEngine::CPSCRenderSprite`, in 0x00AFB7C0 | 0 | Ego_d.pdb (one PDB) |
| 0x004DE431 | deleting destructor of `CTCStockItem`, in 0x004DC737 | 0 | Ego_d.pdb (one PDB) |

Only tables refer to these eleven. For the four deleting destructors the other PDBs list the vector form (`??_E`) of the same class; the destructors they call are landed under their PDB names. 0x00B1DB00 is also ported from local models of four classes to the shared headers (FableWin.pdb's debug body 0x02F57730, statement for statement); its callees PoolDecal 0x00B1D790 and DeleteDecal 0x00AF5690 are bound by their own names, as is GetShopTC 0x007F4FC0 in 0x007F5070. All fifteen rows match as before.

**The handle copies before -> after** (bytes; "= home": same bytes and callees as 0x0041C4A0 / 0x0041C500)

| Row | ~CEnginePrimitiveHandle | its `??_G` | its class table |
|---|---|---|---|
| 0x004DC737 | 5 -> 93 = home | 28 -> 114 = home | 1 slot |
| 0x00AFB7C0 | 5 -> 93 = home | 30 -> 114 = home | 1 slot |
| 0x00B012E0 | 60 -> 93 = home | 81 -> 114 = home | 1 slot |
| 0x00B1DFD0 | 60 -> 93 = home | 81 -> 114 = home | 1 slot |

The four thin rows hold what their constructor holds; the other seven rows hold no copy of the handle. ~CEnginePrimitiveHandle of 5 bytes released nothing.

**Headers.** All add-only, off by default, declarations unless noted.
- engine/CPSCRenderMesh.h: NEW. The class had no shared header (19 landed rows model it locally); members from Ego_r.pdb. Only 0x00B012E0 includes it.
- engine/CPSCDecalRenderer.h `FABLE_RETAIL_CPSCDECALRENDERER_OVERRIDES`: destructor, slots 9, 23, 28.
- engine/CPSCRenderSprite.h `FABLE_RETAIL_CPSCRENDERSPRITE_OVERRIDES`: destructor, slots 17, 28.
- engine/CTCStockItem.h `FABLE_RETAIL_CTCSTOCKITEM_OVERRIDES`: constructor, destructor, slots 8, 9, 21, 22, 23; `FABLE_RETAIL_CTCSTOCKITEM_PRIMHANDLE`: the price tag member with its class instead of 8 bytes.
- engine/CDecal.h `FABLE_RETAIL_CDECAL_AGE`: GetLifetimer, IncrementLifetimer, Update (FableWin.pdb inlines; bodies read in FableWin.exe). For 0x00B1DB00.

**Home changes, strong -> pick-any.** The four deleting destructors. Homes: 0x00B05AD0, 0x00B1FFA0, 0x00AFE5A0, 0x004DE431 (4).

**Copies.** `logs/ALLCOPIES.txt`. Lines "selection 1 2 DIFF" alone are copies with the same bytes whose home is strong. 0x004DC737 expands a constructor copy of CEnginePrimitiveHandle that equals 0x0041BE50; 0x005BB9E4 is a second landed function of the same name with other bytes. No PK_DEBT line. __OUTSIDE__

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** The rows' landed tests, unchanged. None includes its row.

## Landing

- Queue subject: land: B_VTCURES_1, four particle and stock item constructors emit retail's class tables in every slot, and eleven slot functions take their PDB names
- Body: 15 rows, one new header, add-only opt-ins in four headers. After B_PRIMHANDLE_1 (landed).
