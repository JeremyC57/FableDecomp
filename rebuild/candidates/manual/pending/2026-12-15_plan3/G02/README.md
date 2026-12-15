# PLAN3 kit G02: 0x0074DBB0 CCreatureAction_OnGenerate's constructor becomes an Option S thin row of CTCCreatureGenerator::CreateCreatures' unit (a live LNK2005 found by the tools02d retro screen)

Staged and gated; nothing landed.

## The clash
The coordinator asked for a retro screen with the widened 6b, using `strongdef_check.py --selves`, of every self landed or respelt today:
245 selves, from the diff of `self_symbols.tsv` between 71ef9df9a1^ and 0dc1183538. The input and output are in `logs/RETRO_*`.

| result | count |
|---|---|
| pick-any copies identical to the home (SAME) | 38 |
| home defines no external copy (NOCOPY) | 8: anonymous-namespace selves, whose `?A0x` hash differs per unit so they cannot meet another unit; file-static functions; one `_$E2` |
| CLASH | 4 lines, 2 cases |

**Case 1, a live clash** (this kit). S1_SW1 respelt 0x0074DBB0's self from the pointer to the reference constructor
`??0CCreatureAction_OnGenerate@@QAE@AAVCThingCreatureBase@@@Z` (both PDBs). The row defined it out of line on local models, so it was a
strong copy. Three landed callers emit the same symbol pick-any from `engine/CCreatureAction_OnGenerate.h`'s in-class constructor:
0x0074B2B0 CTCCreatureGenerator::CreateCreatures, 0x007FE040 CTCAISummon::SummonCreatures and 0x008A9100
CGameScriptInterface::CreateCreature. A real link of the home with any one of them gives LNK2005 + LNK1169.

**Case 2, a false clash** (no kit; fixed in tools02e). 0x00C645D0 v 0x00C67AE0 `?SetEAX4ContextDistanceFactor@CEAXListener@@AAEHM@Z`.
0x00C67AE0 is an Option S thin row of 0x00C645D0's unit, so the build links one object. The retro mode has no OPTION_S.tsv, so it did not
know the two rows share a unit. tools02e will find thin rows from their source text.

## The change
The three callers' copies are pick-any, 79 bytes, with 5 relocations, and comdat_cmp finds them IDENTICAL to each other. They also equal
the home's bytes and relocations; only the selection differs, 2 against the home's 1.

Both PDBs list the constructor in `tc_creature_generator.obj` with CreateCreatures:
- Ego_r 0x0075FED0 / 0x0075E740;
- FableWin 0x02518C20 / 0x02517A20;
- source: `ghidra_out/egor_obj_functions.tsv`, `fablewin_obj_functions.tsv`.

So 0x0074DBB0 becomes an Option S thin row of 0x0074B2B0's unit, the route the coordinator's caller-copy rule names first (o08 /
0x008AC7A0 pattern):
- Its source is now comments, its Leaf, and `#include "../src/compiled/00/74/CTCCreatureGenerator_CreateCreatures_0074b2b0.cpp"`.
- Its local models of CCharString, CSoundPair, CCombatActionBase and CCreatureAction_OnGenerate are gone.
- The unit's copy comes from the shared header's inline constructor.
- The catalog flags already agree, since neither row has CompilerFlags.
- The owner 0x0074B2B0 does not change.

## Proof (`logs/`)
| gate | result |
|---|---|
| regrade | RELOCATION_MATCH, test PASS (strict headers + strict leaf) (`REGRADE.txt`) |
| leaf | LEAFEQ PASS: 79 bytes, 5 relocations, HEAD's bytes (`LEAFEQ_0074dbb0.txt`) |
| copies | comdat_cmp IDENTICAL against 0x0074B2B0, 0x007FE040 and 0x008A9100 (`COMDAT_CMP_ctor_*`) |
| pk_all | 0 NEQ gained |
| vtgate2 | 1 object, OK |
| 6b | 0 clashes; 1 HEAD debt the parent unit already carries (below) |
| owner link (7b, 0x007FE040 / 0x008A9100 as definers) | HEAD 3 LNK2005 / LNK1169 lines, kit 0; 0 gained |
| tracker | 0 moves |

Gated at the commit in `logs/GATED_AT.txt` (after tools02d): `KIT_G02_GATES_PASS`.

**Finding G02-1 (HEAD debt, not this kit's).** 0x0074B2B0's unit defines `?HasHitCreationLimit@CTCCreatureGenerator@@QBE_NXZ` strongly.
That symbol is also the self of the landed 0x0074A190. 6b lists it as a debt the landed parent unit carries. It is a live LNK2005 at HEAD
for the full-link census to count and for a follow-up kit.

## Landing
Independent of the other kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh G02 \
      "land: 0x0074DBB0 CCreatureAction_OnGenerate's constructor becomes an Option S thin row of CreateCreatures' unit, the object both PDBs put it in, so the link keeps one body (PLAN3 kit G02)" \
      "PLAN3 G02: LEAFEQ 0x0074DBB0, comdat_cmp IDENTICAL against its three landed callers' copies, owner link HEAD 3 LNK2005 -> 0."
