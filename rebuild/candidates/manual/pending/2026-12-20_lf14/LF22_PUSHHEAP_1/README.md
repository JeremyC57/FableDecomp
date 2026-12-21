# LF22_PUSHHEAP_1: Three STLport heap sift-up instances leave their stand-in spellings for the instances their __adjust_heap callers bind

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF22_PUSHHEAP_1.tsv`, `logs/edits.patch`). Built at b9a76521cf. Gated at b9a76521cf: `KIT_LF22_PUSHHEAP_1_GATES_PASS` (`logs/land_check.log`).

**Rows (3).** 0x006B9000 `??$__push_heap@PAU?$pair@KV?$CCountedPointer@VCFaction@@@@@std@@HU12@V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@std@@YIXPAU?$pair@KV?$CCountedPointer@VCFaction@@@@@0@HHU10@V?$CKeyPairCompareLess@KV?$CCountedPointer@VCFaction@@@@@@@Z` (was `??$PushHeap@U?$Pair_006b9000@IU?$CountedPointer_006b9000@UObject_006b9000@@@@@@UCompare_006b9000@@@@YIXPAU?$Pair_006b9000@IU?$CountedPointer_006b9000@UObject_006b9000@@@@@@HHU0@UCompare_006b9000@@@Z`), 0x00A801A0 `??$__push_heap@PAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCNavConnectorNode@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCNavConnectorNode@@@@@@@Z` (was `??$_Push_heap@U?$pair@HV?$CCountedPointer@UCFaction@FableHeap_00a801a0@@@FableHeap_00a801a0@@@FableHeap_00a801a0@@UCKeyPairCompareLess@2@@FableHeap_00a801a0@@YIXPAU?$pair@HV?$CCountedPointer@UCFaction@FableHeap_00a801a0@@@FableHeap_00a801a0@@@0@HHU10@UCKeyPairCompareLess@0@@Z`), 0x00AE9B00 `??$__push_heap@PAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@std@@HU12@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@std@@YIXPAU?$pair@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@0@HHU10@V?$CKeyPairCompareLess@JV?$CCountedPointer@VCParticleEmitter@NParticleEngine@@@@@@@Z` (was `??$_Push_heap@U?$pair@HV?$CCountedPointer@UCFaction@FableHeap_00ae9b00@@@FableHeap_00ae9b00@@@FableHeap_00ae9b00@@UCKeyPairCompareLess@2@@FableHeap_00ae9b00@@YIXPAU?$pair@HV?$CCountedPointer@UCFaction@FableHeap_00ae9b00@@@FableHeap_00ae9b00@@@0@HHU10@UCKeyPairCompareLess@0@@Z`).

**Headers.** none. Explicit instantiations of stlport/fable_containers.h __push_heap (FABLE_RETAIL_STLP_DECAL_HEAP, /Gr; the landed 0x00A403F0 form).

**Source.** main 2026-12-21 scope: STLport helper ports by container family, group-2 split_unknown rows with one clean STLport spelling (FEASIBILITY R8a); heap family (CKeyPairCompareLess / CKeyPairCompareGreater / less<float>).
**Binders.** Each row's only binder is the same instance's __adjust_heap, a landed shared-header explicit instantiation that already spells the target; no binder edit.
**Rows.** 3 RELOCATION_MATCH; fastcall TUs (/Gr) as the __adjust_heap rows.
**Home changes:** none. **Header changes:** none.

**Link items cleared (3).** group 2 split_unknown: each row's self spelling becomes the spelling its caller already uses.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 006b9000 split_unknown -> agree_descriptive; 00a801a0 split_unknown -> agree_descriptive; 00ae9b00 split_unknown -> agree_descriptive.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: Three STLport heap sift-up instances leave their stand-in spellings for the instances their __adjust_heap callers bind, 3 rows, 3 tracker moves (LF3 kit LF22_PUSHHEAP_1)`
- Body: `Three heap helpers take the STLport names their callers already use instead of stand-in names. Built at b9a76521cf: 3 tracker moves expected (EXPECTED_MOVES.tsv).`
