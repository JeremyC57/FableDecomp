# 00775350 header overlays (B12B run 5) -- add-only opt-ins, copied from the CURRENT repo headers
1. stlport/fable_algorithm.h -- FABLE_RETAIL_STLP_BINARY_SEARCH (guarded also on STLP_PASS22_LOWER_BOUND_COMPARE + _BODY): STLport 4.6
   _algo.h binary_search(first, last, val) + __less(T*). Evidence: FableWin ?UpdateStock@CTCShop@@QAEXXZ calls ??$binary_search@..J..;
   retail expands the chain (no call between 0x007757xx..0x00775880 to the out-of-line front (its call at 0x00777716) / __lower_bound 0x007771E0).
   pin_asserts: 0 pinned. `diff` shows no removed lines.
2. stlport/fable_containers.h (B12B run 6; copied from the CURRENT repo file, two add-only sections after the RANDOM_SHUFFLE_2ARG
   declaration; pin_asserts: 0 pinned; `diff` shows no removed lines):
   - FABLE_RETAIL_STLP_SORT2_FASTCALL: `template<class I> void __fastcall sort(I, I);` (declaration). Evidence: retail calls 0x00778540
     at 0x0077570D with first in ecx / last in edx; the landed owner std_sort_00778540.cpp is ??$sort@PAJ@std@@YIXPAJ0@Z (STLport
     two-argument sort; Ego_r/FableWin are Dinkumware and hold no STLport sort name). The existing FABLE_RETAIL_STLP_SORT2 is the
     same declaration without __fastcall (a /Gr TU); the CTCShop TU is not /Gr (landed rows: "Flags: none").
   - FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG_BODY (needs RANDOM_SHUFFLE_2ARG): the STLport 4.6 body of the declared two-argument
     random_shuffle (+ __random_number = rand() % n, _algobase.h __iter_swap / iter_swap; iter_swap skipped under STLP_SORT_INTERNALS,
     which defines its own) = the text of the landed out-of-line random_shuffle 0x00777080. Evidence: retail expands it in
     UpdateStock (rand at 0x00775A40, no call to 0x00777080) while the same TU's GetSaleItemsToPlace 0x00773EE0 calls 0x00777080.
