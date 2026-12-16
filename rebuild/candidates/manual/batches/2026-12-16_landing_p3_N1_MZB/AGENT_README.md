# Plan 3 kit N1_MZB: 0x008FDF0F takes its PDB name ~CAIStateGroup_MazeBase, which frees 8 held E1 rows

Staged and gated; nothing is landed. PLAN3 N1 round 10, work item 2. The callee row is the top of `callee_rank.md`.
- **The callee and its parents.** The callee row 0x008FDF0F had the self `@FableDestVal_008fdf0f@4`. The held E1 parents of 8 rows bind
  `??1CAIStateGroup_MazeBase@@UAE@XZ` there: 0x00900776, 0x009007AB, 0x009007DD, 0x0090080F, 0x00900841, 0x00900873, 0x009008A5 and 0x009026CB
  (N1_E1A MAP_NO_HOME).
- **The 8 E1 thin rows themselves are a follow-on kit.** This kit only gives the callee its name.

## Rows (2 owners, in place)
| row | change | evidence |
|---|---|---|
| 0x008FDF0F | self `@FableDestVal_008fdf0f@4` -> `??1CAIStateGroup_MazeBase@@UAE@XZ`. It becomes an Option S thin row of 0x00900744, included by its exact-case name. | Ego_r.pdb `ai_brain_tables.obj` proc 33 `CAIStateGroup_MazeBase::~CAIStateGroup_MazeBase` (27 B). FableWin.pdb Debug `ai_brain_tables.obj` proc 644 `??1CAIStateGroup_MazeBase@@UAE@XZ`. Retail 19 B: PTargetThing +0x14 through ~CBaseIntelligentPointer 0x00A01C10, then `jmp` ~CAIStateGroupBase 0x008FD288, with no vtable store, so the destructor is implicit. engine/CAIStateGroup_MazeBase.h declares no destructor. |
| 0x00900744 | callee-only respell. The +3 call now binds `??1CAIStateGroup_MazeBase@@UAE@XZ` on the shared header (FABLE_RETAIL_CAISTATEGROUP_MAZEBASE_VIRTUAL_MODEL plus PASS29's `CIntelligentPointer<CThing>` member), not the free stand-in `?CAIStateGroup_MazeBase_Destruct@@YIXPAX@Z`. The self stays the stand-in `?CAIStateGroup_MazeBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` until its own E1 row. | the pre-N1_E1C 0x009000F2 shape (NF471 / r470a). VC7.1 emits the implicit destructor here pick-any, and it grades EQ at 0x008FDF0F. The row's bare source gains complete `// Leaf:` / `// Retail:` lines. |

- **Leaf equality.**
  - 0x00900744: LEAFEQ PASS against HEAD with the callee map line, 28 B.
  - 0x008FDF0F: regrade only, RELOCATION_MATCH.
    - Its bytes and both relocations equal HEAD's. The section characteristics differ only in COMDAT alignment: HEAD's is 0x60501020, the
      new one 0x60101020. That is the parent TU's `#pragma optimize("s", on)`, the same as N1_DIS's 0x00993B20.
    - So it carries no LEAFEQ line. The first gate run stopped at 7d on exactly that, after every build step had passed.
- **No catalog edit.** Neither row has catalog flags, and the pragma lives in the parent source.
- **Tests:** both are unchanged and self-contained, and both PASS.
- **Includer grep:** nothing includes either file.
- **Not affected by the opt-mode copy shape** (T3 n1_e1fix 0x009000F2). The unit stores no vftable: vtgate2 reads 0 objects. The one gained
  copy, `??1?$CIntelligentPointer@VCThing@@@@UAE@XZ`, is unreached and listed.

## Tables
- **reloc_bindings.tsv: 1 delete.** `?CAIStateGroup_MazeBase_Destruct@@YIXPAX@Z 008fdf0f 00900744`. Its only binder was 0x00900744.
  - The 8 derived stand-in lines (`?CAIStateGroup_Maze*_Destruct@@YIXPAX@Z 008fdf0f <derived ??_G>`) stay until their E1 thin rows land.
  - Multi-target: 44 -> 44.
- **self_symbols.tsv:** 2 lines replaced in place. Step 3c: 1,027 -> 1,027.
- **Step 3d:** `@FableDestVal_008fdf0f@4` and `?CAIStateGroup_MazeBase_Destruct@@YIXPAX@Z` lose their last address, and 0 landed objects
  define or reference them.

## Tracker: 1 move == EXPECTED_MOVES
| address | from | to |
|---|---|---|
| 0x008FDF0F | split_unknown | split_fixable |

- The self gains the PDB spelling.
- It stays split because the 8 derived stand-in table lines remain. The follow-on E1 kit retires them.

| tracker moves | count |
|---|---|
| per kit (N1_MZB) | 1 |

## Gates (`logs/land_check.log`, tip in `logs/GATED_AT.txt`)
- Header policy: 2 staged sources, 0 gained warnings.
- 3: 1 delete, misses 0. 3c: 1,027 -> 1,027. 3d: 2 symbols, 0 objects. 3b: 0.
- 4: 2 / 2 MATCH or RELOCATION_MATCH with PASS.
- 5: pk_all EQ 4, NOADDR 2, NEQ 0 (NEQ_AMBIG included); 0 stopping, 2 listed.
- 6: vtgate2, 0 objects. 6b: 0 clashes; 1 new self, 0 defined elsewhere.
- 7d: 0x00900744 PASS. 7b owner link: rc=0 new and HEAD; LNK2005 0, LNK1169 0; gained 0.
- 8: moves 1 == 1; 0 addresses gain a spelling outside EXPECTED_MOVES.
- **N1_TOOLS3:** step 5 NEQ 0, debt changed 0, 0 stopping; step 3d 0 uncleared.
- **Rows at or above 0x00840000:** 2 / 2.
- **T3:** none added.
  - Fixed: the `N1_E1A ... thin-row callee self first: stand-in self` line is satisfied for its 8 maze rows. It stays open for its other 4
    addresses, 0x00456CFF, 0x00456D43, 0x007ACAA0 and 0x00A87120, so the coordinator rewords it.

## Copy check of the 8 Maze parents (round 11, `logs/MAZE_PARENTS.txt`)
Step 6b read 0 candidate objects, but the symbol cache shows the 8 Maze Alloc parents already define `??1CAIStateGroup_MazeBase@@UAE@XZ`
pick-any at HEAD: 0x009026E7, 0x0090270B, 0x0090272F, 0x00902753, 0x00902777, 0x0090279B, 0x009027BF and 0x00902E01.
- **Compared** at tip 511d3d241f (after N1_E1FIX). Each parent was compiled with its own catalog flags (none; each source has
  `#pragma optimize("s",on)`), and its copy was compared with comdat_cmp against the N1_MZB stage's 0x00900744 copy: **8 / 8 IDENTICAL**
  (selection 2, 19 B, same bytes, relocations `??1CBaseIntelligentPointer@@UAE@XZ` +7 and `??1CAIStateGroupBase@@UAE@XZ` +f). The stage's
  0x008FDF0F object's copy is IDENTICAL to the 0x00900744 copy too.
- **Retail:** pk_all on each parent object, with the address override `??1CAIStateGroup_MazeBase@@UAE@XZ` -> 0x008FDF0F, grades the copy
  **EQ at 0x008FDF0F** in all 8 (reach=n from each Alloc leaf).
- **So N1_MZB lands unchanged.** The 8 parents need no change, and no copy differs. The kit's sources, tables and moves are as gated; only this
  section and the log are new. The two staged files' HEAD sha1s still match the tip, and the three headers they use are unchanged since the kit.
- **Why 6b missed them.** Its new-self check reads only the self's binders: the census callers of 0x008FDF0F, the reloc_bindings rows at that
  address, and the kit's own objects (plus rows the census never read). The Alloc parents are none of those. They emit the copy because each one
  inlines its derived class's implicit constructor, which emits the class's vftable; slot 0 is the derived deleting destructor, and that calls
  ~CAIStateGroup_MazeBase. Retail does not call 0x008FDF0F from them.
  `strongdef_check.py --wide` would have added every row that names the class, but land_check does not pass it. A patch could add the objects
  that the symbol cache (`$S/orphan_cache`, `D` lines) lists as defining the new self.

## Landing block
Queue subject: `land: 0x008FDF0F takes its PDB name ~CAIStateGroup_MazeBase as the implicit destructor 0x00900744's unit emits, freeing eight held E1 rows (PLAN3 kit N1_MZB)`

Body:
> 0x008FDF0F is CAIStateGroup_MazeBase's implicit destructor: Ego_r ai_brain_tables.obj proc 33 and FableWin proc 644, with no vtable store.
> 0x00900744 now calls it by that name on engine/CAIStateGroup_MazeBase.h, which emits it pick-any, EQ at 0x008FDF0F, and 0x008FDF0F becomes
> its thin row. The stand-in table line CAIStateGroup_MazeBase_Destruct is deleted. Tracker: 0x008FDF0F split_unknown -> split_fixable.
> The eight maze E1 deleting destructors held on this callee can now take their thin rows.
