# tools02e: vtgate2 finds struct vftables; the retro mode of 6b knows Option S units and anonymous namespaces

Two small patches against origin 0d263e1f57, in different files, each `git apply --check` clean. Nothing changes until the coordinator
applies them.

| file | what |
|---|---|
| `patches/01_vtgate2_struct_typedesc.patch` | `coordinator/vtgate2.py`: `retail_vft` reads `.?AU` type descriptors as well as `.?AV` (S2_SPS-5) |
| `patches/02_strongdef_units_anon.patch` | `coordinator/kit/strongdef_check.py`: units from the tree, and anonymous-namespace selves (the G02 retro screen's two false readings) |
| `test_tools02e.sh WT [OUT]` | each patch against replayed cases, with and without it; prints `TEST_TOOLS02E_OK` (`logs/test_tools02e.log`) |
| `logs/` | the test log; `VT_ACCEPT_remeasure.tsv`; the four S2_SPS verdicts the patch turns OK; `land_check_G02_patched.log` |

## 1. vtgate2 reads `.?AU` (patch 01, finding S2_SPS-5)
`retail_vft()` searched only `.?AV<mangled>`, so a struct-keyed class always read "retail vftable not found". VC7.1 gives a `struct` the
`.?AU` prefix; CStackEntry, CRadialBlurEntry and CScreenFilterEntry are such types. Both prefixes are now searched, and the tables found
are merged.

**Re-measure of every VT_ACCEPT line** in `rebuild/candidates/manual/pending/*/*/VT_ACCEPT.tsv` (`logs/VT_ACCEPT_remeasure.tsv`): 59 rows.
Each row's current HEAD object was compiled and run through the unpatched and the patched vtgate2:

| result | rows |
|---|---|
| verdict changes: GATE2 BAD -> **GATE2 OK** (all `not found` lines gone) | 4, all S2_SPS: 0x008808E0, 0x00880900, 0x00882D00, 0x00884BC0 |
| verdict and output unchanged | 55 |

Only those 4 rows' expected files change. Each now gates OK, so S2_SPS's VT_ACCEPT lines and `logs/vt_<addr>.expected` files for them are
no longer needed. They do no harm: the gate reads VT_ACCEPT only for a verdict other than OK. S2_SPS's fifth line, 0x00880920, stays BAD
for another reason.

The other `not found` lines are classes whose `.?AV` descriptor is genuinely absent from the retail RTTI, and they stay. Examples:
CPredicateBase, CSoundSystem, CSteeringTree.

Unrelated drift: 7 rows already differ from their kits' expected files at HEAD, with or without the patch. These are g44 0x00447A40 and n13
0x00A00920 / 0x00A3A360 / 0x00A5EE70 / 0x00A61F70 / 0x00A63320 / 0x00B43B30. Their rows changed after those kits (n13 is retired).

The session_kit copies (`session_kit/vtmi.py`, `vtnortti.py`) have the same `.?AV`-only search. They are not gates and are left alone.

## 2. strongdef_check's retro mode: Option S units and anonymous namespaces (patch 02)
The G02 retro screen gave two false readings.

**One unit, one object.** 0x00C645D0's self read as a CLASH against 0x00C67AE0, which is an Option S thin row of 0x00C645D0's own unit,
so the build links one object for both. A kit gate knew such pairs only from its own OPTION_S.tsv.
- The fix: the script now reads units from the tree. A catalog row whose source is only `#include "../src/compiled/<X>"` belongs to the
  row whose Source is X; the kit's OPTION_S.tsv adds its own pairs.
- Both passes skip candidates in the home's unit: pass 1 (row object v other selves) and the new-self pass.

**Anonymous namespaces.** A self such as `??RCThingFilter_CombatCanCollideOrInteractWithThing@?A0xad05d24c@@QBE_N...` read NOCOPY,
because the `?A0x` hash follows the compile path. Such a name is unique to its unit, so no other unit can define it. The home lookup now
normalises the hash, and the self is reported `ANON` with no candidates. In the G02 screen, 6 of the 8 NOCOPY lines were this case.

**Tests (part B, at 0d263e1f57):** B1 0x00C645D0 reads CLASH unpatched and no clash patched; B2 0x00857250 reads NOCOPY unpatched and
ANON patched.

**Gate check.** The patched gate (01 + 02) on G02 at 0d263e1f57 still gives `KIT_G02_GATES_PASS` (`logs/land_check_G02_patched.log`). Its
one HEAD debt, G02-1 (0x0074B2B0's unit v 0x0074A190 `HasHitCreationLimit`), is a real separate unit and stays listed.

## Landing
Apply either patch, in any order, then run `test_tools02e.sh` on a scratch worktree. A patch that is already applied skips its
unpatched control, and the test notes it.
