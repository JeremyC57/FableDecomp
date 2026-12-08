# B12B run-7 landing, 2026-12-08 (Account B): 0x00775350 CTCShop::UpdateStock

RELOCATION_MATCH + test PASS (a mutant fails), strict headers; 21 grades over runs 5-7. One warning, RELOC_NAME on 0x007720D0: the landed
row there carries the made-up name MoveTowards; FableWin.pdb 0x0261C950 and the Ego_r name set call it `?Drift@@YIMMMM@Z`
(NAME_FIXES_QUEUE acctB_b12b7).

What matched (each form has FableWin evidence; no Inferred / Bracket / Revisit lines): FableWin's for-scope macro on all six loops (gives
retail's Drift split: sites 1 and 5 expanded, 2-4 called), the loop-top local start_day, both vectors constructed before the push_back loop
(unlisted before listed), `max(0.0f, Quantity - SalesPerDay)` in FableWin's argument order, a visible but out-of-line `_M_insert_overflow`
(FABLE_RETAIL_STLP_VECTOR_OVERFLOW_OUTOFLINE, the CMap::LoadFromFile recipe) and a category-dispatched `distance`.

Pick-any (2026-11-21 rule for new rows): every copy the leaf references equals retail (GetDef<CThingBaseDef>, GetSubDef<CShopDef>,
_M_insert_overflow 0x00440990, erase 0x007775B0, operator[] 0x00778280, equal_range, __distance, random_shuffle, __lower_bound 0x007771E0).
Unreferenced copies that differ, on the `// Pick-any:` line: ??0CShopItem@@QAE@XZ (33 B v retail 0x004D4033; new with the INLINE_CTOR
opt-in, not leaf-bound and bound at HEAD, so debt under the 2026-11-21 rule), _M_increment 0x004292C0 and push_back<long> 0x00485FF3 (debt,
already emitted at HEAD), binary_search<long*,long> (48 B v retail 0x00777700, which has no binding line, so not in the check).
Same-source helper: Drift is a `static` copy of the landed 0x007720D0 (retail expands it at 2 of 5 sites, so the body must be visible;
internal linkage, no LNK2005). Fold the two into an Option S unit after the Drift respell (`// Debt` line in the source).

Headers (add-only, pin_asserts run): stlport/fable_containers.h FABLE_RETAIL_STLP_DISTANCE_CATEGORY_DISPATCH, FABLE_RETAIL_STLP_SORT2_FASTCALL,
FABLE_RETAIL_STLP_RANDOM_SHUFFLE_2ARG_BODY; stlport/fable_algorithm.h FABLE_RETAIL_STLP_BINARY_SEARCH; engine/CShopItem.h
FABLE_RETAIL_CSHOPITEM_INLINE_CTOR; engine/CShopDef.h FABLE_RETAIL_CSHOPDEF_STATGETTYPENAME_INLINE (evidence in HEADERS_00775350.md).
