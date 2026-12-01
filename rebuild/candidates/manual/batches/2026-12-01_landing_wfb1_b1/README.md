# wfb1 landing (2026-12-01): 21 baked-address rows fixed (batches b1-b4)

Owner order (2026-12-01): fix the 48 `baked_address` rows. Workflow wfb1: four pools, a porter and an adversarial verifier each.
Each landed row no longer types a retail address as a number: the address now comes from the real class, global or import, and the
compiler emits the relocation. All 21 grade `genuine` on `crawl/purity.py` (before: `baked_address`).

| Batch | Rows | What |
|---|---|---|
| b1 | 00453b15 00453bc4 004563c9 004e0545 004e0deb 004e0fce 004e30c8 004e3e89 | implicit `~C<X>Def` on the engine headers; the vftable store is a DIR32 to `??_7CDefPointeeBase@@6B@` |
| b2 | 005df8e0 00864600 | virtual `CAnimComponentStrikeSpeedMultiplier::Alloc`; `NCreatureAI::IsAwareOfThingMoreGenerous` |
| b3 | 00aeaad0 00af89a0 00b49640 00c0c930 00c5e420 0122aad0 | `NParticleEngine::RandomSeed`, two `~CDynamicObjectHeap<>`, dllimport `_strlwr`, `~CSalEvent`, `CNavQuadTree::BlockedNode` |
| b4 | 0047756c 00af89f0 00b564c0 00c0c950 00c5e480 | implicit copy ctor, `~CDynamicObjectHeap<156,2100>`, `~CVertexBufferWin32`, dllimport `_strrev`, `~CSalThread` |

- Gates: land_all pre / land / hand / relabel / tracker (exactly the 24 expected moves; agree_pdb 32,802 -> 32,809, agree_std 5,346),
  re-witness OK on all four runs, pk OK on b1 and b4. The pk stage of b2 and b3 reports `EQ_AMBIG` copies (equal lengths at several
  identical retail bodies) as findings: ruled EQ (R-WFB1-AMBIG).
- The first tracker run failed because three descriptive names (0x00C5E420, 0x00C5E480, 0x00AF89F0) were not yet in
  `rebuild/oracles/descriptive_names.tsv`; added, rerun clean.
- Hand line (R495-2): `?Alloc@CAnimComponentStrikeSpeedMultiplier@@UBEPAVCAnimComponentBase@@XZ` -> 0x005DF8E0, witness 0x005DD670.
- Pulled before landing: 0x0088E340 and 0x00788198 (verifier blocks). Not landed: 27 rows (19 header lane with matching drafts,
  8 held). Routes: HOLDS.tsv, HEADER_QUEUE `F-WB1-*`. Hand-back: `pending/2026-12-01_wfb1_handback/`.
- Debt: the 8 b1 rows are split_fixable until their scalar-deleting-destructor binders are respelled (F-B1-4); tests of most rows are
  the unchanged HEAD tests and do not link the row (R-WFB1-TEST); 0x004563C9's header has no size assert; 7 landed rows carry a NEQ
  pick-any `??1CVertexBufferWin32` (HEAD debt, verifier V4); RN-B3-4 rows move to the header opt-in later.
- Rulings: BRIEF_NF_BATCH.md, top entry. T3: `naming/T3_CLOSED_WFB1.tsv` (7 lines closed, 3 restored narrower).
