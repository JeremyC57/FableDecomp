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
1. **Q50-1, ruled (advisor decision on the owner's instruction, 2026-12-07): yes, with an opt-out that is debt, not retail form.**
   - Both PDBs mark `~CSubDefClassBase` compiler-generated, so retail had one class shape. The owner's R1 words are "do them the way retail
     does if possible". The README line "a row whose bytes need the declaration keeps it" is a coordinator gloss, so the opt-out is an exception
     to R1, not an application of it.
   - The rows that only match with the declaration (DEF50's trial: 0x00682810, 0x00603000, 0x00680050, 0x007CCF50) are matching on a wrong model.
     Each gets a queue line to re-port under the implicit dtor, and the header comment does not call the opt-out retail's shape.
   - The run lands only on an object-level regrade of every includer, because the default flip changes every includer's preprocessed text.
     DEF49 counted 4,224 includers and DEF50 regraded 4,368, so the census is reconciled first.
   - Expect a land_check pk flag on the opt-out rows (the landing beh55 baseline artefact). Verify it with a one-path compile.
   - No newly-NEQ object anywhere.
2. **Q50-2, ruled (advisor decision): approved as a defined exception, not as debt. R41-1 is unchanged for everything else.**
   - Why it holds: an /O2 file that inlines the constructor must emit its own `??_G` copy, and retail's linker kept the /Os one. So those copies
     can never equal the bound address. DEF50's q3 evidence shows the /O2 body is retail's own (0x0054A480) and no `.text` reference reaches an
     /O2 body.
   - A copy is exempt only if all three hold:
     - the row's matched leaf references that class's vftable (pk_all: leaf-referenced);
     - per symbol, every exempt copy is symeq-identical, relocations included (one shape; a second shape holds that symbol's binding);
     - at least one landed object emits the copy EQ at the bound address.
   - The 4 out-of-line copies and 0x0047E196's 2 frame-pointer copies are fixed before the binding lands, or come back for their own ruling;
     they are not "held by name". After the binding, pk would pass them as "also NEQ in HEAD's object", so the binding run is the last gate
     that catches them.
   - The exempt copies are listed in their own `RETAIL_DISCARDED.tsv` (object, symbol, evidence), separate from DEBT.tsv. Nothing in it is
     fixable, and nothing off it may cite this exception.
   - The 0x0054A480 / 0x0047CEF3 respells land first.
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
