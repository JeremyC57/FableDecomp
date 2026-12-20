# LF6_STLPUSH_1: Seven STLport push_back rows become explicit instantiations of the shared container header under their PDB spellings

LF6 link-first hand kit (group 2, wrong bindings). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF6_STLPUSH_1.tsv`, `logs/edits.patch`). Built at d1aebb273d. Gated at d1aebb273d: `KIT_LF6_STLPUSH_1_GATES_PASS` (`logs/land_check.log`).

**Rows (7).** 0x0075F660 `?push_back@?$list@VCCharString@@V?$allocator@VCCharString@@@std@@@std@@QAEXABVCCharString@@@Z` (was `?push_back@?$list@VCCharString@@@std@@QAEXABVCCharString@@@Z`), 0x0067BCC0 `?push_back@?$list@PAVCReactionMatch@@V?$allocator@PAVCReactionMatch@@@std@@@std@@QAEXABQAVCReactionMatch@@@Z` (was `?push_back@?$list@PAVCReactionMatch@@@std@@QAEXABQAVCReactionMatch@@@Z`), 0x004CC820 `?push_back@?$list@PAVCTCBase@@V?$allocator@PAVCTCBase@@@std@@@std@@QAEXABQAVCTCBase@@@Z` (was `?push_back@?$list@PAVCTCBase@@@std@@QAEXABQAVCTCBase@@@Z`), 0x00617230 `?push_back@?$list@U?$pair@PBVCRegion@@PBV1@@std@@V?$allocator@U?$pair@PBVCRegion@@PBV1@@std@@@2@@std@@QAEXABU?$pair@PBVCRegion@@PBV1@@2@@Z` (was `?push_back@?$list@U?$pair@PBVCRegion@@PBV1@@std@@@std@@QAEXABU?$pair@PBVCRegion@@PBV1@@2@@Z`), 0x004BA550 `?push_back@?$list@VCBoast@CQuestManager@@V?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEXABVCBoast@CQuestManager@@@Z` (was `?push_back@?$list@VCBoast@CQuestManager@@U?$allocator@VCBoast@CQuestManager@@@std@@@std@@QAEXABVCBoast@CQuestManager@@@Z`), 0x00711A10 `?push_back@?$list@VCAnimSet@@V?$allocator@VCAnimSet@@@std@@@std@@QAEXABVCAnimSet@@@Z` (was `?push_back@?$list@VCAnimSet@@U?$allocator@VCAnimSet@@@std@@@std@@QAEXABVCAnimSet@@@Z`), 0x006181A0 `?push_back@?$vector@_KV?$allocator@_K@std@@@std@@QAEXAB_K@Z` (was `?_M_insert_overflow@?$vector@_K@std@@QAEXPA_KAB_KABU__true_type@2@I_N@Z`).

**Headers.** None changed. Each row explicitly instantiates the push_back member of stlport/fable_containers.h's list / vector (via engine/CQuestManager.h, engine/CAnimSet.h for the element types). The vector row defines FABLE_RETAIL_STLP_VECTOR_OVERFLOW_DECL_ONLY, so _M_insert_overflow (row 0x00617370) stays a call, as retail.

**Route A** (coordinator ruling 2026-12-19: an explicit instantiation from the shared header; not rule 3), as the landed list<CVertexGroupBlock>::push_back 0x00ADCE10.
**Was.** Each row modelled STLport locally (its own std::list / std::vector), so it defined a made-up template spelling (one template argument, U-keyed allocator, or a plain class) while the retail callers bind the two-argument PDB spelling.
**Callee spelling (HAND pair, LEAFEQ).** The vector row now calls the overflow row under the shared header's spelling: 0x006181A0 -> 0x00617370 `?_M_insert_overflow@?$vector@_KV?$allocator@_K@std@@@std@@IAEX...` (already bound there, witness 0x00617FD0), replacing the stand-in's `?_M_insert_overflow@?$vector@_K@std@@...`.
**Pick-any copies.** The TUs also emit the inline insert / end / _M_create_node / allocate members as pick-any COMDATs (unreached by the leaf, no retail address of their own; listed by step 5 as notes); operator new(size_t, void*) 0x00405C10, _List_iterator_base 0x0041C780 grade EQ.
**Held out: 0x00778210** (vector<CTCShop::GoodsPlace>::push_back). The first gate stopped at step 6b: its explicit instantiation emits the implicit, identical pick-any ??0CRightHandedSet@@QAE@ABV0@@Z, but the home 0x0049CF80 defines it NODUPLICATES (a strong out-of-line user constructor), so the pick-any copy would be an LNK2005. Retail's push_back copies GoodsPlace inline, member by member. The fix is the home's form (group 1); 0x00778210 stays at HEAD until that lands.
**Tests.** The rows keep their HEAD tests (standalone behaviour models).
**Gate numbers.** step 5 pk_all NEQ 0 gained (EQ 13, NOADDR 33); step 6b 7 row objects, 0 clashes, 0 HEAD debt, 7 new selves, 17 objects outside the kit define them, 17 of those copies identical; step 7c OBJEQ_RENAME PASS; step 7d LEAFEQ PASS on 0x004BA550, 0x004CC820, 0x00617230, 0x0067BCC0, 0x00711A10, 0x0075F660; step 7b owner link 0 LNK2005 gained; step 8 moves 7 expected 7.

**Link items cleared (7).** group 2 wrong bindings: each of the seven rows now defines the spelling its retail caller binds (they bound pick-any copies in the callers' own rows).

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (7).** 004ba550 split_fixable -> agree_pdb; 004cc820 split_fixable -> agree_pdb; 00617230 split_fixable -> agree_pdb; 006181a0 split_fixable -> agree_pdb; 0067bcc0 split_fixable -> agree_pdb; 00711a10 split_fixable -> agree_pdb; 0075f660 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Seven STLport push_back rows become explicit instantiations of the shared container header under their PDB spellings, 7 rows, 7 tracker moves (LF6 kit LF6_STLPUSH_1)`
- Body: `Link-first group 2: seven STLport push_back rows (list<CCharString>, list<CReactionMatch*>, list<CTCBase*>, list<pair<const CRegion*, const CRegion*> >, list<CQuestManager::CBoast>, list<CAnimSet>, vector<unsigned __int64>) modelled the container locally under made-up spellings, so their callers bound pick-any copies elsewhere. Each is now an explicit instantiation of the shared stlport/fable_containers.h member under its Ego_r/FableWin spelling. Built at d1aebb273d: 7 moves expected (split_fixable -> agree_pdb).`
