# Plan 3 kit N1_E1M: the eight Maze RTTI deleting destructors become Option S thin rows of their Alloc units

Staged and gated; nothing is landed. PLAN3 family E1 (K02 / N1_E1A route), N1 round 11, work item 2. N1_MZB (067595242a) gave the callee
0x008FDF0F its PDB name `??1CAIStateGroup_MazeBase@@UAE@XZ`, which freed these eight rows. Gated on origin tip b54dd9b9f2 (after N4_TOOLS2,
the includer gate; `logs/GATED_AT.txt`, `logs/land_check.log`). The last line is `KIT_N1_E1M_GATES_PASS`.

**Tracker moves: 9** (EXPECTED_MOVES.tsv == tracker, `logs/tracker.txt`):
- the 8 rows go rtti_identified -> agree_pdb;
- 0x008FDF0F goes split_fixable -> agree_pdb. Its second spelling was the 8 derived stand-in lines
  `?CAIStateGroup_Maze*_Destruct@@YIXPAX@Z 008fdf0f <row>`, which only these rows bound. They are deleted here (the N1_E1A 0x00953470
  precedent).

| tracker moves | count |
|---|---:|
| per kit (N1_E1M) | 9 |

**Result: 8 picked, 8 passed, 0 failed, 0 unopened.**

## Rows (8 owners, landed rows rewritten in place; parents unchanged)
| address | was (old self) | now | parent unit (Alloc) | `??_G` in | `??_E` in |
|---|---|---|---|---|---|
| 0x00900776 | `?CAIStateGroup_MazeRangedCombat_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MazeRangedCombat@@UAEPAXI@Z` | 0x009026E7 | Ego_d | FableWin |
| 0x009007AB | `?CAIStateGroup_MazeDefensiveMeleeCombat_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MazeDefensiveMeleeCombat@@UAEPAXI@Z` | 0x0090270B | FableWin | Ego_d |
| 0x009007DD | `?CAIStateGroup_MazeShieldedChase_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MazeShieldedChase@@UAEPAXI@Z` | 0x0090272F | Ego_d | FableWin |
| 0x0090080F | `?CAIStateGroup_MazeTutorialBattle_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MazeTutorialBattle@@UAEPAXI@Z` | 0x00902753 | FableWin | Ego_d |
| 0x00900841 | `?CAIStateGroup_MazeTutorialBattleTeleport_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MazeTutorialBattleTeleport@@UAEPAXI@Z` | 0x00902777 | FableWin | Ego_d |
| 0x00900873 | `?CAIStateGroup_MazeTutorialBattleRespondToLightning_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MazeTutorialBattleRespondToLightning@@UAEPAXI@Z` | 0x0090279B | Ego_d | FableWin |
| 0x009008A5 | `?CAIStateGroup_MazeTutorialBattleUseShield_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MazeTutorialBattleUseShield@@UAEPAXI@Z` | 0x009027BF | Ego_d | FableWin |
| 0x009026CB | `?CAIStateGroup_MazeTeleport_ScalarDeletingDestructor@@YIPAXPAXHI@Z` | `??_GCAIStateGroup_MazeTeleport@@UAEPAXI@Z` | 0x00902E01 | Ego_d | FableWin |

Evidence per row (two sources each):
- **Retail RTTI:** `rebuild/manifest/rtti-vtables.tsv` puts the address in slot 0 of the class's own vftable; the body is scalar
  (`test byte ptr [esp+4],1`), so the leaf is `??_G` (GOTCHAS NF424). As in N1_E1A, the PDB publics split `??_G` / `??_E` (column above);
  the tracker reads every new leaf as agree_pdb.
- **PDB placement:** Ego_r and FableWin both list `<Class>::`scalar deleting destructor'` in `ai_brain_tables.obj`, the object that also
  holds the parent's `?Alloc@<Class>@@SIPAVCAIStateGroupBase@@XZ` (`logs/MEMBERSHIP.tsv`, re-run at this tip: identical to round 9's).
- **The unit, measured at the tip** (`logs/SCREEN.tsv`): each parent's `??_G` equals the HEAD leaf in size, characteristics and bytes
  (28 B). Its one map pair, `?CAIStateGroup_Maze<X>_Destruct@@YIXPAX@Z` -> `??1CAIStateGroup_MazeBase@@UAE@XZ`, binds the same retail
  target, 0x008FDF0F, on both sides (old: census pair; new: `self_symbols.tsv` since N1_MZB). pk_all grades it EQ at the E1 address.
- **Reach:** pk_all with `--reach-vtables`, row = the E1 address and leaf = `??_G<Class>`. Only `??1CAIStateGroup_MazeBase` (EQ 0x008FDF0F)
  and `??1CAIStateGroupBase` (EQ 0x008FD288) are reached. The 28 B `??_G?$CIntelligentPointer@VCThing@@`, the 5 B
  `??1?$CIntelligentPointer@VCThing@@`, and `??_GCAIStateGroup_MazeBase` read unreached. So none of these rows meets the optimisation-mode
  shape (T3 n1_e1fix 0x009000F2).

## Sources: replaced in place, never renamed
- Round 9's `e1_build.py` wrote `<Class>_ScalarDeletingDestructor_<a>.cpp` as an add plus a delete. For these rows that is a case-only
  rename of the landed `..._scalardeletingdestructor_...` file, the N1_E1C defect.
- This kit's copy (`tools_used/e1_build.py`, `e1_stage.py`) replaces each row source at its catalog path (FILES.tsv kind `replace` with the
  HEAD sha1). It keeps the landed test and makes no Source / TestSource catalog edit. CATALOG_EDITS.tsv is empty.
- The tests are self-contained (they define their own stand-in model) and are unchanged; all 8 PASS at step 4.
- Each new source is the K02 thin row: header comment, complete `// Leaf:` / `// Retail:` lines, and one
  `#include "../src/compiled/00/90/<parent>.cpp"` in exact case.

## Parents unchanged, copies identical to HEAD
- No parent source changes. Each parent object compiled at this tip has the same function COMDATs as the item-1 HEAD compile
  (`objdiff`: no section only on one side and no changed COMDAT). The item-1 comparison is kept as `logs/PARENTS_ITEM1.txt`.
- vtgate2 on each parent object: GATE2 OK (`logs/vt_<parent>.txt`). Slot 0 of `??_7CAIStateGroup_MazeBase` is 0x00900744 (bytes EQ). The
  `??_7?$CIntelligentPointer@VCThing@@` slot 0 is a NOTE (the 28 v 30 B template copy, unreached). VT_ACCEPT.tsv is empty.
- 6b lists 13 HEAD debt lines. They are the parents' existing pick-any copies of the strong homes `??0CAIStateGroup_MazeBase@@QAE@XZ`
  (0x00900720) and the derived `??0` ctors, which the landed parent units already carry. The kit does not change them.

## Includers (EXTRA_RULES "a row made thin carries its includers"; N4_TOOLS2 step 1)
- A case-insensitive grep for `#include` of any of the 8 row files over `rebuild/src` and `rebuild/tests` finds none.
- It finds three includers of the parents: 0x0090088F, 0x009007C7 and 0x0090082B (the derived `??0` thin rows). The parents are unchanged,
  so nothing is carried.
- include_gate: 8 changed paths, 0 includer lines (`logs/INCLUDE_GATE.txt`).
- The 16 old stand-in names (`*_ScalarDeletingDestructor`, `*_Destruct`) appear only in the 8 row sources and their own tests. Step 3d:
  16 symbols lose their last address, and 0 landed objects define or reference them.

## 0x00900744 left out
0x00900744 (`??_GCAIStateGroup_MazeBase`) is not in this kit: its self is still the stand-in `?CAIStateGroup_MazeBase_ScalarDeletingDestructor@@YIPAXPAXHI@Z`,
and 0x008FDF0F's source includes its file. When it gets its own E1 row, that kit must carry 0x008FDF0F as an owner (LEAFEQ on its `??1`).
It must also cover the fact that these 8 parents already define `??_GCAIStateGroup_MazeBase@@UAEPAXI@Z` pick-any (unreached from their leaves).

## Tables
- **reloc_bindings.tsv:** 8 deletes (the `_Destruct` lines at 0x008FDF0F, each bound only by its row) and 8 adds (`??_G<Class>` at the
  row, witness = the parent's vftable store). Multi-target: 44 -> 44.
- **self_symbols.tsv:** 8 lines replaced in place. **Step 3c: 1,027 -> 1,027.**
- auto-re-candidates names: 8 (`scalar_deleting_destructor` -> `scalar deleting destructor`). Manifest relabels: 8.
- No descriptive names, no bookings (NOHOME_BOOK.tsv empty), no new rows, no labels, RENAME.tsv empty.

## Gates (`logs/land_check.log`)
- 0e / 1e header policy: 8 staged sources, 0 gained warnings. 1 include_gate: 0 includer lines.
- 3: 16 lines, misses 0; 3c 1,027 -> 1,027; 3d 16 symbols, 0 objects; 3b residual binders 0.
- 4: 8 / 8 MATCH or RELOCATION_MATCH with PASS (strict headers + strict leaf).
- 5: pk_all EQ 56, NOADDR 25, NEQ 0 (NEQ_AMBIG included); no-home gained 0 stopping, 25 listed (unbooked, unreached).
- 6: vtgate2 8 / 8 OK. 6b: 0 clashes, 13 HEAD debt; new-self check 8 selves, 56 candidates read, 0 define the self.
- 7d: LEAFEQ PASS 8 / 8 (28 B, 2 relocations). 7b owner link: rc=0 new and HEAD; **LNK2005 0, LNK1169 0** (counted apart); gained 0.
- 8: moves 9 == 9; 0 addresses gain a spelling outside EXPECTED_MOVES.
- **N1_TOOLS3:** step 5 NEQ 0, debt changed 0, 0 stopping; step 3d 0 uncleared.
- **Rows at or above 0x00840000:** 8 / 8 (and 0x008FDF0F's move).
- **T3 added:** none.
- **T3 fixed:** the `N1_E1A ... thin-row callee self first: stand-in self` line (T3_PORT_QUEUE line 3192) loses its 8 Maze addresses. It
  stays open for 0x00456CFF, 0x00456D43, 0x007ACAA0 and 0x00A87120, so the coordinator rewords it. No other T3 line names a row address.

## Landing block
Queue subject: `land: the eight Maze RTTI deleting destructors become Option S thin rows of their Alloc units, now that 0x008FDF0F carries ~CAIStateGroup_MazeBase (PLAN3 kit N1_E1M)`

Body:
> 0x00900776, 0x009007AB, 0x009007DD, 0x0090080F, 0x00900841, 0x00900873, 0x009008A5 and 0x009026CB take their RTTI names
> ??_GCAIStateGroup_Maze<X>@@UAEPAXI@Z as thin rows of the eight Alloc units (ai_brain_tables.obj in both PDBs), each EQ at its slot-0
> address and calling ~CAIStateGroup_MazeBase 0x008FDF0F. Sources are replaced in place (no rename), parents are unchanged, and the
> eight stand-in _Destruct lines at 0x008FDF0F are deleted. Tracker: 8 rows rtti_identified -> agree_pdb, 0x008FDF0F split_fixable -> agree_pdb.
