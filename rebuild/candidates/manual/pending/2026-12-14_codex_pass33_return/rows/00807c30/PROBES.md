# Three-filter search

The old link used a different anonymous namespace token. The test now includes the subject exactly once. The filtered search is std::__find_if over NPlayerTargeting::CTargetPoint pointers, as instantiated by the existing 00804020 caller. The older catalog remove_if label does not describe this overload. See CALLERS.tsv and REBOUND.tsv. FableWin module 262 provides the anonymous predicates. Keep this source and the 00805920 port together with the caller for integration.

The 749-byte function has 15 checked fields. The only other mapped function is the 73-byte distance predicate. The first pass against the old registry marks offset 0x16a as a split. Apply respell/00805920 and its registry change in the same unit. That eliminates the global-struct spelling. The direct predicate test passes 14,641 comparisons and the search passes 8,064 ranges with 28,392 predicate probes.

## Fixture review

FableWin module 262. All 15 fields and one 73-byte copy match with mandatory 00805920 predicate port. The old binding must be replaced at integration. No shared strong fixture definitions remain in the current full-source catalog scan. See FIXTURE_OWNERS.tsv.
