# Landing nfb12_vlong (2026-12-08): account B's acctB_b12b13 line 4, the vector<long>::operator= binders

Agent NFB12 (brief `pending/2026-12-06_alloc_factories/BRIEF_NFB12.md`), coordinator account A. Agent README: AGENT_README.md.

## Rows
- **0x00517200:** identified as STLport `__copy<CStaticMapGenerationVisibiilityInfo::CSeaBodyDesc*, ..., int>` (was the made-up
  `Copy_SNamedArray10_00517200`).
  - The element is Ego_r's {CCharString Identifier; CArray<long> Maps}.
  - The callers erase SeaBodies in CWorldMap::BuildStaticMapGenerationVisibilityInfo 0x00507070, next to the landed
    __destroy_aux<CSeaBodyDesc*> 0x00519EB0.
  - Ported onto fable_containers.h / CArray.h / fable_string.h.
- **0x004EC174 CObjectAugmentationsDef::operator=:** the self is unchanged and its leaf_given is widened. Ported onto
  engine/CObjectAugmentationsDef.h's full model (FABLE_RETAIL_AUGMENTATION_PARTICLES) + FABLE_RETAIL_STLP_VECTOR_ASSIGN.

Both rows now call vector<long>::operator= by 0x00454886's self.

## Bindings and queues
- **reloc_bindings:** 2 deletes (`??4SArray0C_00454886@@...` and `??4CLongVector@@...`). 0x00454886 now has one spelling.
- **T3:** nf303 0x00454886 is pulled (T3_PULL.tsv).
- **Still open:** the acctB_b12b13 pick-any debt line on 0x00454886. It needs that row itself ported.

## Gates
- pre PASS; lander 2 landed / 0 held.
- Tracker: exactly the 2 expected moves. 0x00454886 split_fixable -> agree_pdb; 0x00517200 standin -> agree_std.
- pk_all OK; re-witness 2 / 2; post PASS.

## Note for B
B's reserved 0x00507070 calls 0x00517200, so it will bind the new STLport spelling.
