# LF21_POPHEAP_1: The two ?__pop_heap@@YIXPAUSKeyedLong stand-ins become the STLport __pop_heap instances over pair<long, EHeroAbility> and pair<long, long> that their __pop_heap_aux / __partial_sort callers bind, and call their landed __adjust_heap instances by name

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF21_POPHEAP_1.tsv`, `logs/edits.patch`). Built at e026d13e70. Gated at e026d13e70: `KIT_LF21_POPHEAP_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x005F8D4D `??$__pop_heap@PAU?$pair@JW4EHeroAbility@@@std@@U12@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@H@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@00U10@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@PAH@Z` (was `?__pop_heap@@YIXPAUSKeyedLong@@00U1@UCKeyPairCompareLess@@PAJ@Z`), 0x005F8D82 `??$__pop_heap@PAU?$pair@JJ@std@@U12@V?$CKeyPairCompareLess@JJ@@H@std@@YIXPAU?$pair@JJ@0@00U10@V?$CKeyPairCompareLess@JJ@@PAH@Z` (was `?__pop_heap@@YIXPAUSKeyedLong@@00U1@UCKeyPairCompareLess@@PAJ@Z`).

**Headers.** none. Explicit instantiations of the stlport/fable_containers.h __pop_heap body (FABLE_RETAIL_STLP_HEAP) with CKeyPairCompareLess from engine/CVectorMap.h.

**Basis: STLport library spellings, each fixed by its callers and callee.** The two bodies differ only in their __adjust_heap target, a landed instance of one pair type; each row's two landed callers (the __pop_heap_aux and __partial_sort of the same pair type, the LF20_MAKEHEAP_1 sort) bind the exact spelling here (curbind, current sha). The symbol map has both OPEN.
**Callee respells.** The rows' calls move from the made-up ?__adjust_heap@@YIXPAUSKeyedLong@@JJU1@UCKeyPairCompareLess@@@Z to the exact landed spellings of 0x005F8648 / 0x005F86AA (HAND lines); the made-up spelling keeps no reference.
**Copies.** The four callers emit no __pop_heap copy.
**Rows.** Both grade RELOCATION_MATCH (try at HEAD). Size-TU pragma after the includes (GOTCHAS F519-3). Row-local SKeyedLong / CKeyPairCompareLess models leave.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (5).** group 1 collision cleared: ?__pop_heap@@YIXPAUSKeyedLong@@00U1@UCKeyPairCompareLess@@PAJ@Z (0x005F8D4D, 0x005F8D82; no definer left); unresolved bindings resolved: 0x005F8E6D / 0x005F9D4E -> 0x005F8D4D, 0x005F8E8F / 0x005F9DA3 -> 0x005F8D82.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (3).** 005f8648 split_unknown -> agree_std; 005f8d4d split_unknown -> agree_std; 005f8d82 split_unknown -> agree_std.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two ?__pop_heap@@YIXPAUSKeyedLong stand-ins become the STLport __pop_heap instances over pair<long, EHeroAbility> and pair<long, long> that their __pop_heap_aux / __partial_sort callers bind, and call their landed __adjust_heap instances by name, 2 rows, 3 tracker moves (LF3 kit LF21_POPHEAP_1)`
- Body: `Two heap pop helpers of the hero-ability sorts take their real STLport name, __pop_heap, and call the heap routines by their real names. Built at e026d13e70: 3 tracker moves expected (EXPECTED_MOVES.tsv).`
