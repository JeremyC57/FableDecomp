# Header overlay for row 0x00914D80 (b1208 run 20, B12B)
Copy of the current rebuild/include/engine/CThingCompare_Nearest.h with one add-only section at the end (0 lines removed).

| Header | Opt-in macro | What it adds | Evidence |
|---|---|---|---|
| engine/CThingCompare_Nearest.h | `FABLE_RETAIL_CTHINGCOMPARE_NEAREST_AICREATURE_SIZE_BODY` | Fidelity: scaffolding, not retail (EXTRA_RULES 2026-11-20 size-pragma scaffolding). An explicit specialization `operator()<CThingAICreature>` with the template's own body, between `#pragma optimize("s", on)` / `("y", off)` and `#pragma optimize("", on)`; inactive under FABLE_RETAIL_CTHINGCOMPARE_NEAREST_OUTOFLINE. | Owner row 0x0065DA97 (landed, CThingCompareNearest_operator_0065da97.cpp) sets the same two pragmas itself; with the opt-in the row's COMDAT equals retail 0x0065DA97 (147 bytes, pk_all EQ); without it the /O2 copy is 177 bytes. The row's leaf grades RELOCATION_MATCH with and without it (c6 / c7). Needs CThingAICreature complete before the include. |
