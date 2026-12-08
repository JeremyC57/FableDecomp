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

# RUN 5 (B12B) -- FableWin map (fw.txt = FableWin 0x0261C9D0, calls resolved with ../006b97e0/fwres.py)
- 0x007720D0 is ?Drift@@YIMMMM@Z (FableWin 0x0261C950 and Ego_r set 0x0077F0D0: __fastcall float Drift(float,float,float); floats on the
  stack so callee-cleaned). Landed as global_MoveTowards_007720d0.cpp (made-up name, __stdcall spelling) -> NAME_FIXES.tsv.
- Order in FableWin: ASSERT on the parent thing (error arm) -> CDefPointer<CThingBaseDef>(ENullDef) + SUCCESS_ASSERT(GetDef) (message
  CCharString + "...") -> CDefPointer<CShopDef>(ENullDef) + GetSubDef + error arm -> GetWorld().GetGameTimeManager().GetDayCount()
  + an error arm -> map loop: max<float>, FindDefaultStockItem + Drift x5, GetPWorldSeed + GFFloatRandom, max -> vector<long> x2 ctor,
  push_back over DefaultStock, sort, binary_search (template), push_back, erase x2 (tree erase), GFPower(float,float) (?GFPower@@YIMMM@Z,
  not pow), GFFloatRandom, vector<long> candidates, fabs(float) (?fabs@@YAMM@Z), size, random_shuffle, front(), FindDefaultStockItem,
  an error arm, map::operator[] x2, 3 vector dtors.
- Shared headers exist for every local model in v/b0.cpp: engine/CShopDef.h, engine/CGameTimeManager.h, engine/GFFloatRandom.h,
  engine/GFROR13.h, engine/CShopItem.h -- the draft's local CShopDef / CGameTimeManager / GFFloatRandom must go.
## Run 5 rebase state (v/r1.cpp, SRC_FAIL, 0 grades)
- r1 = b0 on shared headers: engine/CShopDef.h, engine/CGameTimeManager.h (FABLE_RETAIL_CGAMETIMEMANAGER), engine/GFFloatRandom.h
  (FABLE_RETAIL_GFFLOATRANDOM_INLINE), engine/GFPower.h (GFPower replaces (float)pow, FableWin), fabs(float) (FableWin ?fabs@@YAMM@Z),
  helper renamed `static float FABLE_FASTCALL Drift(current, target, step)` (landed body; `static` keeps it TU-local -- R3 question).
- New add-only overlay hdr/stlport/fable_algorithm.h: FABLE_RETAIL_STLP_BINARY_SEARCH (__less + binary_search over the PASS22
  __lower_bound body; needs STLP_PASS22_LOWER_BOUND_COMPARE + _BODY). pin_asserts 0. README not yet written.
- Still missing (next step): (1) two-argument std::sort declaration -- retail calls 0x00778540 out of line (bindings label it
  __insertion_sort / __unguarded_insertion_sort_aux: check which symbol the sort call should relocate to) -- the shared header only
  has the 3-arg fastcall sort; (2) RANDOM_SHUFFLE_2ARG is DECLARATION-only (fastcall) but retail expands random_shuffle (call rand at
  0x00775A40): needs a visible-body opt-in (hand839 overlay text: __random_number `rand()%n`, __iter_swap_aux, iter_swap,
  random_shuffle(first,last) with `if (first == last) return; for (i = first + 1; ...)`). Both as add-only sections in
  hdr/stlport/fable_containers.h (copy the CURRENT repo file). Then the first grade (baseline) and the 2-of-5 Drift split.
