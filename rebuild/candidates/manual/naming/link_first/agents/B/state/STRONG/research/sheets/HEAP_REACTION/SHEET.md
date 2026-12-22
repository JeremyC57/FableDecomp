# HEAP_REACTION: std::__push_heap over pair<EReactionSpeechType,long>

## Names
- 00680460 ??$__push_heap@PAU?$pair@W4EReactionSpeechType@@J@std@@HU12@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@std@@YIXPAU?$pair@W4EReactionSpeechType@@J@0@HHU10@V?$CKeyPairCompareLess@W4EReactionSpeechType@@J@@@Z. STLport header form; its only caller, landed 00680750 (__adjust_heap over the same types), binds and emits exactly this name.

## Rows to edit (1; symbols and opt-ins: rows.tsv)
- 00680460 (draft, NOT compiled: /opt/fable_lane/sr/sheets/HEAP_REACTION/src/00680460.cpp): explicit instantiation of the shared template, as landed 00af2f10 for another element; namespace N00680460 goes. strong -> pick-any (library template, outside rule 3).

## Settled: do not decide again
- VECOVF_REACTION and the other HEAP_* sheets hold no row of this one.

## Read or inferred
- Not compiled. Retail home: 79 bytes, ret 10h, long key compared signed: the header body with an enum key.

STATUS: READY TO TRY (one draft). Claimed.
