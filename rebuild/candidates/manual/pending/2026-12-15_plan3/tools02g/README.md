# tools02g: 6b compares the landed pick-any copies when an owner's COMDAT goes from NODUPLICATES to pick-any

One patch against origin ac983252a6 (tools02f applied); `git apply --check` is clean. Nothing changes until the coordinator applies it.

| file | what |
|---|---|
| `patches/01_strongdef_selection_change.patch` | `coordinator/kit/strongdef_check.py` (step 6b): the selection-change check |
| `test_tools02g.sh WT [OUT]` | replays the S2_SELFIX homes with and without the patch; prints `TEST_TOOLS02G_OK` (`logs/test_tools02g.log`) |
| `logs/STRONGDEF_*.txt` | the test's 6b output, unpatched and patched |

## The gap (S2_SELFIX, advisor ruling)
S2_SELFIX gave 17 GetSubDef template homes pick-any selection and passed with "pk_all 0 NEQ gained; 6b 0 clashes", while 10 landed caller
copies of those instances were comdat_cmp DIFFERENT. Before the change each was a loud LNK2005 against the NODUPLICATES home. After it,
the linker folds them silently, and an address-ordered link may keep a caller's non-retail copy. 6b compared copies only for a kit's
NEW selves (S2_CST-2), and a selection change on an existing self is not one.

## The patch
For each owner with a HEAD object (`own_head/<a>.obj`), every symbol that the HEAD object defines NODUPLICATES (selection 1, or a plain
section) and the new object defines pick-any is read exactly as a new self:
- the candidates are the census callers of the address, its reloc_bindings rows, uncached rows and the kit's own objects, filtered by the
  names the translation unit must spell;
- a landed strong definer is CLASH;
- a pick-any copy comdat_cmp IDENTICAL passes (SAME);
- a DIFFERENT copy stops unless the caller-copy rule's debt applies: unreferenced, booked as T3 `pick-any debt (copy)`, home first in
  link order.

Lines read `0x<home> selection 1 -> 2 (pickany) v 0x<caller> ...`, and the summary prints the number of selection changes read.

## Test (`logs/test_tools02g.log`)
The S2_SELFIX homes 0x008C33E0 (GetSubDef<CJackOfBladesBattleDef>), 0x008CBFF0 (<CSummonerDef>) and 0x008E3240 (<CThunderBattleDef>).
Each HEAD object is their pre-S2_SELFIX text (91e8ee42be^) and each new object their S2_SELFIX text, both compiled in the 91e8ee42be
tree, where the callers still emit their own copies. The tip's tools are copied out so they run in that tree.

| run | result |
|---|---|
| unpatched | exit 0, no line names a caller |
| patched | exit 1: 3 selection changes read; 7 CLASH (comdat_cmp DIFFERENT and referenced) against exactly the seven callers N2's cause table `$S/rows9/sub/DIFF_CAUSES.tsv` lists for these homes (0x008C12D0, 0x008C1600, 0x008C2550, 0x00973DC0, 0x008CB250, 0x008DD7E0, 0x00909070); 6 SAME |

## Note
A kit that only changes a selection, like the coming S2_SELFIX2, now needs its DIFFERENT callers fixed in the same kit, or booked as
debt if they are unreferenced. N2's restricted S2_SELFIX2 carries its own copy census, so it is not blocked; the coordinator decides
when to apply this.
