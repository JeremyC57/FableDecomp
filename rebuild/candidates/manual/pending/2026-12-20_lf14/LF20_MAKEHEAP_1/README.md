# LF20_MAKEHEAP_1: The two ?operator_delete@@YGXPAX@Z stand-ins become STLport make_heap front ends over pair<long, EHeroAbility> and pair<long, long> (PDB spellings) and call their landed __make_heap instances by name (group-1 collision cleared, two unresolved bindings resolved)

LF3 link-first hand kit (group 1, collisions). Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/LF20_MAKEHEAP_1.tsv`, `logs/edits.patch`). Built at ce1559d4db. Gated at ce1559d4db: `KIT_LF20_MAKEHEAP_1_GATES_PASS` (`logs/land_check.log`).

**Rows (2).** 0x005F93C1 `??$make_heap@PAU?$pair@JW4EHeroAbility@@@std@@V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@std@@YIXPAU?$pair@JW4EHeroAbility@@@0@0V?$CKeyPairCompareLess@JW4EHeroAbility@@@@@Z` (was `?operator_delete@@YGXPAX@Z`), 0x005F93E6 `??$make_heap@PAU?$pair@JJ@std@@V?$CKeyPairCompareLess@JJ@@@std@@YIXPAU?$pair@JJ@0@0V?$CKeyPairCompareLess@JJ@@@Z` (was `?operator_delete@@YGXPAX@Z`).

**Headers.** none. Explicit instantiations of the shared stlport/fable_containers.h front end (FABLE_RETAIL_STLP_MAKE_HEAP_FRONT_BODY, the landed 0x004E36C3 form) with CKeyPairCompareLess from engine/CVectorMap.h.

**Basis: PDB spellings, each fixed by its own caller and callee.** The two front ends differ only in their call target, and each target is a landed __make_heap instance of one element type; each front end's only caller is the landed __partial_sort of the same element type, which binds the PDB spelling at this address (curbind, current-sha). The symbol map has both OPEN.
**Callee respells.** The rows' calls move from the made-up ?del_helper@@YGXPAXHH@Z / ?del_helper_005f8e12@@YGXPAXHH@Z to the exact landed spellings of 0x005F8DB7 / 0x005F8E12 (HAND lines); neither made-up spelling keeps a reference.
**Rows.** Both grade RELOCATION_MATCH; .text alignment 1 as at HEAD (size TU, pragma first as in the landed 0x004E36C3; no copy with a home differs). Row-local free-function models leave.
**Exact binders.** ?operator_delete@@YGXPAX@Z is defined by exactly these two rows (link_probe2) and bound by nothing else; no definer left. Nothing LEFT.
**Tests unchanged.** The behaviour tests carry self-contained copies of the HEAD text.
**Home changes:** none. **Header changes:** none.

**Link items cleared (3).** group 1 collision cleared: ?operator_delete@@YGXPAX@Z (0x005F93C1, 0x005F93E6), no definer left; unresolved bindings resolved: 0x005F9D4E -> 0x005F93C1 and 0x005F9DA3 -> 0x005F93E6 (make_heap PDB spellings); made-up callee spellings ?del_helper@@ / ?del_helper_005f8e12@@ replaced by the landed __make_heap spellings.

**Reservation check.** `reserved.py --kit` (stock): RESERVED_OK.

**Moves (4).** 005f8db7 split_unknown -> agree_std; 005f8e12 split_unknown -> agree_std; 005f93c1 split_fixable -> agree_pdb; 005f93e6 split_fixable -> agree_pdb.

**Left.** 0 lines (LEFT.tsv).

## Landing
- Queue subject: `land: The two ?operator_delete@@YGXPAX@Z stand-ins become STLport make_heap front ends over pair<long, EHeroAbility> and pair<long, long> (PDB spellings) and call their landed __make_heap instances by name (group-1 collision cleared, two unresolved bindings resolved), 2 rows, 4 tracker moves (LF3 kit LF20_MAKEHEAP_1)`
- Body: `Two heap-building helpers of the hero-ability sorts take their real STLport name, make_heap, and call the heap routines by their real names. Built at ce1559d4db: 4 tracker moves expected (EXPECTED_MOVES.tsv).`
