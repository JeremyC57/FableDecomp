# 00775350 CTCShop::UpdateStock — run 3 (B12B)

State: open, 0 grades this run (recorded residue: inline-budget split, retail inlines the
MaxStock revert helper 0x007720D0 at 2 of its 5 sites).

v/b0.cpp = recorded draft. SRC_FAIL on today's headers:
- two-arg random_shuffle: opt-in renamed, now FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG
  (rebuild/include/stlport/fable_containers.h ~2647); draft still uses FABLE_RETAIL_STLP_RANDOM_SHUFFLE.
- std::binary_search: no header provides it any more (grep of rebuild/include finds none; the draft's
  FABLE_RETAIL_STLP_BINARY_SEARCH guard is gone). Landed sibling std_lowerbound_007771e0.cpp names
  0x00777716 as the binary_search front; it has to be spelled in-TU or a new add-only opt-in added.

Next lever: FableWin ?UpdateStock@CTCShop@@QAEXXZ at 0x0261c9d0 for the assert map (draft has 1 ASSERT);
dead-arm ASSERTs change the inline budget and may move the 2-of-5 inlining split.
