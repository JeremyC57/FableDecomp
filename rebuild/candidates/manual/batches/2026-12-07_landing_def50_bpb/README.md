# Landing DEF50 (2026-12-07): 17 CActionParam emitter ports, 0x0045C91D and 0x00578A8D respelt, three g_vtbl rows freed

Five runs land (23 rows), with 2 tracker moves.

| record | rows | kind |
|---|---|---|
| this (bpb) | 11 R48-3 category-B rows, the ones that carried NF364's YOFF_TU. Each gets the `optimize("y", off)` pragma scoped to its own function, plus the CActionParam inline-dtor opt-ins and a new add-only `FABLE_RETAIL_CCOUNTEDPOINTER_CCOMPONENT_RESET_SIZE_BODY_SON_TU` in CCountedPointer.h (hdrcheck2 `=same`; includer compare 14,812 / 14,812) | port |
| `..._bpa` | 6 category-B rows, same recipe, no header change | port |
| `..._nfa` | 0x0045C91D respelt from the made-up `?WriteState_0045c91d@@` to FableWin's `??$GFSerialiseMapBinaryOut@JKU?$less@K@std@@@@YI..@Z` (one PDB, already bound there) on the shared template. T3 nf303 retired | respell + port |
| `..._nfb` | 0x00578A8D is `?ReleaseData@?$CCountedPointer@VCComponentContainer@NUISystem@@@@QAEXXZ` (FableWin, one PDB); retail 0x00578E4A is `jmp 0x00578A8D`, the dtor stub. Its descriptive `??1` line and table line give way to the ReleaseData line. 0x00570332 rides along | respell |
| `..._f5` | F49-5: 0x004E3210 / 0x004E32F9 / 0x004E4552 store the vftable through the inline ~CDefPointeeBase (bound `??_7CDefPointeeBase@@6B@`) instead of the made-up `?g_vtbl@@3HB` | port |

## Rulings
1. **Q50-1, ruled: yes, with a keep-declared opt-out (README R1: "a row whose bytes need the declaration keeps it").**
   - DEF50's trial of the implicit ~CSubDefClassBase as the header default regraded 4,368 includers. Four row leaves (0x00682810, 0x00603000,
     0x00680050, 0x007CCF50) became newly NEQ, and none newly EQ.
   - DEF51 builds the default with an opt-out macro defined only in the rows that need the declaration, after proving the includer census
     complete. It lands only with no newly-NEQ object.
2. **Q50-2, ruled: accepted in principle, bound last.**
   - DEF50's q3 evidence:
     - In each row's own TU, 29 of the 33 category-C copies are the /O2 inline body. That body is byte-identical (relocations masked) to retail's
       own /O2 copy of the family at 0x0054A480.
     - All four retail spelling addresses hold the /Os body, and none of the 13 `.text` references to the CActionParam vftable is an /O2 body.
     - So the retail linker discarded those copies, and they are retail-faithful bytes in their own objects.
   - The four `??_G` spellings may be bound with those copies listed as retail-discarded debt.
   - Bind only after the 4 out-of-line copies and 0x0047E196's 2 frame-pointer copies are fixed or held by name, and after the 0x0054A480 /
     0x0047CEF3 respells.
3. **R50-3 (coordinator), waived and listed: the post pk FAILs on bpb (5 rows), bpa (2) and nfb (1).**
   - Compiled at one path with compiler-local labels normalised (`evidence/pk_one_path_compare.txt`):
     - nfb's 0x00570332 differs from HEAD only in the intended `??_GCActionParamSLONG` copy. Its `bitset::test` is label renumbering
       (landing def49 R49-4).
     - In bpb / bpa, scoping the pragma recompiles the pick-any helpers with frame-pointer omission, as retail did. That is the point of
       category B: 4 to 9 NEQ→EQ per object.
   - The flagged `CVectorMap<ETCInterfaceType,CTCBase*>::LowerBound` copies were NEQ at HEAD (64 bytes v retail 60) and are still NEQ (61), never
     EQ→NEQ. They are R42-2 listed debt (`DEBT.tsv`).
   - The witness stage then ran alone: bpb 4 / 4, bpa 3 / 3, nfb 5 / 5.

## Coordinator checks
- CCountedPointer.h is unchanged since the agent's worktree; the change is add-only.
- T3 nf303 (0x0045C91D) retired by exact content.
- land: 11 / 6 / 1 / 2 / 3, 0 held.
- pk OK on nfa and f5; the rest per ruling 3.
- Witness OK on all five.
- The descriptive_names line for 0x00578A8D was removed after the land.
- Derived lines: 9, all `??_E` CActionParam lines. None applied (Q50-2).
- Tracker: exactly 2 moves.
  - 0x0045C91D split_fixable → agree_pdb.
  - 0x00578A8D agree_descriptive → agree_pdb.
- agree_pdb is now 34,074.

## Held, and open (`PRIORITY def51`)
- Q50-1 (the opt-out run).
- Q50-2 (the binding, last).
- 0x0047E196.
- 0x005A3E47 / 0x005A79E6: they need engine/CThingPlayerCreature.h, a BEH-lane header (HEADER_REQUESTS).
- The 4 C-pragma objects.
- 0x004EBA84 / 0x004E281F / 0x004E5EEC (their member-dtor selves first).
- 0x0054A480 / 0x0047CEF3.
- 0x004292C0.
- DEF49's open list.
