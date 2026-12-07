# Landing DEF33 (2026-12-07): he (CTCHeroExperience ctor / implicit dtor / ~_List_base, R32-2 settled) and hs (two slot owners); hs2 held

| record | rows | kind |
|---|---|---|
| this (he) | 0x006D7170 CTCHeroExperience::CTCHeroExperience, 0x006DB7E0 ~CTCHeroExperience (the implicit dtor the ctor's TU emits; both PDBs mark it compiler-generated; leaf fixed from the truncated `??1CTCHeroExperience`), 0x006DA9A0 STLport `~_List_base<pair<EDamageAttribute,long> >` (relabel); add-only CTCHeroExperience.h `FABLE_RETAIL_CTCHEROEXPERIENCE_MEMBER_TYPES` / `_CTOR_IMPLICIT_DTOR`; vector members by STLport's fill ctor `(n, 0L)`; 1 add, 2 deletes, 1 HAND re-witness | port x3 |
| `..._def33_hs` | 0x006D6330 `?DrawPreparePrimitivesForRendering@CTCHeroExperience@@UAEXABVCEnginePrimitivePrepareInfo@@@Z`, 0x006D8CA0 `?Copy@CTCHeroExperience@@UAEXABVCTCBase@@@Z` on he's header, no new opt-in | port x2 |

## Rulings
- **R32-2 settled for he** (DEBT.tsv, evidence/LINK.txt, SYMEQ_CENSUS.txt, BSEARCH.txt):
  - the three gained `list<pair<long,long> >` copies (`clear` 47 v 39 at 0x0053C8A9, the ctor 32 v 27 at 0x0053C94A, the dtor 62 v 23 at
    0x0053C965, the last leaf-referenced from 0x006DB7E0) are **R-LINKORDER-1 DEBT**: their /Os owners are landed (0x0053C8A9 / 0x0053C94A /
    0x0053C965, landing def30_nf and earlier), a VC7.1 3077 link in retail order keeps the owners' 39 / 27 / 23-byte bodies and the reversed
    order keeps ours, and no landed object carries our /O2 copies (census of 4,251 rows);
  - **R33-3:** the `_Vector_base<long>(n, alloc)` copy is byte-identical to 20 landed objects' copies and 22 retail bodies of its shape
    (NF532-4 identity waiver); pk calls it NEQ only because 0x005D85DE's row-local model binds that name to 0x005D82F3, which holds
    `_Vector_base<CComponent*>` (`PRIORITY def34`).
- **R33-1 accepted:** the fill-form initialisers; the copy they emit matches retail 0x00512630, and its caller 0x005F3C33 builds a
  `vector<long>` member per Ego_r's layout (one PDB set).
- **R33-2:** the made-up `??1CPickupList@@QAE@XZ` -> 0x0053C965 line is kept, re-witnessed by 0x0056FC5D, which still emits it (HAND line,
  applied after he's delete); 0x0056FC5D's port is `PRIORITY def34`.
- **R32-3:** he's vftable slot conflicts are accepted as listed; hs fixed slots 11 / 12; slot 6 waits for hs2.
- **hs2 (0x006D8B00 OnInitialActivate) held:** it needs a list `resize` declaration in stlport/fable_containers.h. Granted to DEF34 only
  behind a new opt-in macro that no other source defines (the whole diff inside an unused `#ifdef`, so no includer changes); T3 nf378 names
  the row and closes with that port.

## Coordinator checks
Header base unchanged since the agent's worktree (c23e2b0cd2); hdrcheck2 vacuous for this header, preprocess compare 93 includers + 11
tests identical (agent). land_check pre PASS x2; land 3 + 2, 0 held. pk: hs 0 NEQ; he's eight findings are the four copies above in both
objects. Witness OK; 11 derived slot lines, slotscreen kept 9, all applied (no `??_E`), no status change. Tracker exactly the 3 expected moves
(0x006DA9A0 to agree_std, 0x006D6330 / 0x006D8CA0 to agree_pdb); agree_pdb 33,713.

## Open (`PRIORITY def34`)
hs2 / 0x006D8B00 (T3 nf378); the `_Vector_base` / `vector` selves 0x005D85DE / 0x005D82F3 / 0x00512630 / 0x00D38F30; 0x0056FC5D and 0x006D8AD0
made-up member calls; campaign runs 4-5; the CWorld rows (BEH lane's CWorld.h).
