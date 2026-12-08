# 00775350 CTCShop::UpdateStock -- RUN 6 (B12B): working, best DIFFER(1959v1988) h110 (v/r11.cpp), 12 grades (count_grades)
- r10 = r7 + CDEFCLASSBASE_GETSUBDEF_NOINLINE + #include "engine/CDefClassBase_GetSubDef.h" (the landed same-TU GetSaleItemsToPlace
  0x00773EE0 form): DIFFER(1971) h131. r11 = r10 + CDEFINITIONMANAGER_GETDEF_GLOBAL_BODY + CDEFPOINTER_SETDYNAMICCAST_REREAD (visible
  noinline GetDef, the 0x00410890 recipe): DIFFER(1959) h110 = BEST. The three CDefPointer releases are now retail's in-place form (the
  visible callees tell c2 the defs are only written through the out pointer). Call sequence still = retail.
- r11 residue (net instr per hunk): the two-Drift arm (0x007754E9..0x00775510, block/register order inside the arm), 0x007756A4..0x007756C2
  (+13/-9/-5: the listed/push_back loop region), 0x00775719/0x00775727 (+5/+7), small register swaps (0x007753F5, 0x00775818, 0x007759F4).
- PICK-ANY TODO before any match: r11 emits out-of-line copies of GetSubDef<CShopDef> (0x005130A0) and GetDef<CThingBaseDef> (0x0042AF3C),
  both landed owners: compare them with retail (pickany_vs_retail.py + a hand list like ../006b97e0/pk/pk2.py).
- Next: r11 + the r8/r9 loop-top local (start_day), then the listed-loop region.
Lessons that apply (playbook "Inline decisions", regime 0): a site expands iff c1*(1/f+6)/7 < 74; the Lionhead for macro
(`if(false){} else for`, FableWin `xor ; je ; jmp`) changes site frequencies; check the call list (od.py) before the full diff.
Run 6 steps (ATTEMPTS.log):
- r2 = r1 + hdr opt-ins SORT2_FASTCALL + RANDOM_SHUFFLE_2ARG_BODY (hdr/README.md item 2): compiles; DIFFER(2012) h128; Drift expanded
  at all five sites (retail: sites 1 and 5 expanded, 2-4 called). r3 extern Drift / r4 inline Drift: no change.
- Diag /d2inlT70 (1820): Drift split = retail exactly; /d2inlT64 (1761). So sites 2-4 score 70..74 in ours (>= 74 in retail).
- r5 = r2 + FableWin's for macro on all six loops, iterators declared in each for (FableWin): Drift split = retail, call list = retail
  except erase(const K&) called (retail expands equal_range's two walks and calls erase(first,last) 0x007775B0).
- r6 = r5 + STLP_TREE_ERASE_KEY_DISTANCE + STLP_LIST_SIZE_DISTANCE (existing): erase(key) expanded, erase(first,last) called = retail.
  Call sequence now identical to retail. DIFFER(2028) h136.
- r7 = r6 with the lastRestock test inverted (`if (lastRestock <= DayLastChecked) {one Drift} else {two}`: retail `jg` and FableWin `jg`
  put the single-Drift arm first). DIFFER(2028) h135 = BEST (v/r7.cpp, differ/00775350.cpp).
- r8/r9 = r7 + FableWin loop-top local `start_day = DayLastChecked` (FableWin [ebp-0x54]; retail loads [this+0x48] into ecx at the
  loop head, 0x00775408, used by both arms), r9 also FableWin's dead `start_day = day - 100000`: DIFFER(2065) h139 (loop head now has
  retail's shape; only ebx/edi renamed there; net size grows elsewhere -- not analysed). Keep in mind: likely right, needs the rest.
Residue of r7 (size +40): (1) the three CDefPointer releases (early return 0x007753A1/0x007753B3 and the end 0x00775AEE/0x00775B02):
  retail `dec dword ptr [ecx+4] ; jne ; mov eax,[ecx] ; call [eax+4]` in place, ours `mov esi,[eax+4] ; mov ecx,eax ; add eax,4 ; dec esi ;
  mov edx,esi ; cmp edx,edi ; mov [eax],esi` (~6 extra instructions each) -- same default Release body; find what makes c2 split the
  decrement (retail's own GetDef copies show the split form only for the address-escaped temporary). (2) register allocation:
  retail keeps 0 in ebx, shopDef in edi early, the node in edi in the map loop; ours 0 in edi, node in ebx, this in ebp.
Next: start from r9 (loop head right) and work the release form + register assignment; FableWin daily loop differs from the draft
  (it computes `sales = item[0x18] * item.SalesPerDay` etc.) -- FableWin is a later source, check each statement against retail bytes.
Drift: `static` in the draft (R3: the landed owner global_MoveTowards_007720d0 is __stdcall MoveTowards -- NAME_FIXES queued);
  extern / inline make no difference to the grade; settle the linkage with the coordinator at landing (name fix first).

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
