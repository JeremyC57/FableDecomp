# PLAN3 kit G06: CTCCreatureGenerator::HasHitCreationLimit is defined once, in a tc_creature_generator unit, and the two region statics take their Ego_d names

Staged and gated; nothing landed. This is finding G02-1 (the coordinator's order: G02-1 first).

## The problem
At HEAD four landed objects define `?HasHitCreationLimit@CTCCreatureGenerator@@QBE_NXZ` strongly, a real LNK2005 (`logs/LINK_HEAD.txt`):

| row | how it defined the symbol |
|---|---|
| 0x0074A190 HasHitCreationLimit (home) | its own body, on a local CTCCreatureGenerator / list model |
| 0x0074AF50 CreateCreaturesUndead | engine/CTCCreatureGenerator.h opt-in `FABLE_RETAIL_CTCCREATUREGENERATOR_HASHITCREATIONLIMIT_DEFINITION` |
| 0x0074B2B0 CreateCreatures | the same opt-in |
| 0x0074A100 GetNumGeneratedCreatures | the same opt-in, copied with the include chain; it never calls the function |

The two callers need the definition earlier in their own TU: VC7.1 then knows the callee leaves ecx alone and does not reload `this`
after the call (no `mov ecx,esi` before PeekWorld, 0x0074AF8A / 0x0074B327). Both PDBs put all four functions in
tc_creature_generator.obj (Ego_r 0x0075BD70 / 0x0075C1D0 / 0x0075DD00 / 0x0075E740; FableWin 0x0251ACE0 / 0x02519000 / 0x0251A3A0 /
0x02517A20). So the two callers and the callee must be one translation unit.

## The fix (Option S, GOTCHAS 2026-11-24)
- **0x0074B2B0 stays the owner** (it already owns the 0x0074DBB0 thin row, G02). It now holds, in retail address order:
  - HasHitCreationLimit 0x0074A190;
  - CreateCreaturesUndead 0x0074AF50, with its text unchanged except the static's name;
  - CreateCreatures 0x0074B2B0.
  The union of the two rows' opt-ins adds one include, engine/CCreatureAction_UndeadIdleUnderground.h. The meaningless `// Flags: none`
  line is dropped, because c32book reads it against the empty catalog field.
- **0x0074A190 and 0x0074AF50 are thin rows**: their own `// Leaf:`, notes and `#include` of the owner, and no code. 0x0074A190's local
  model is gone.
- **0x0074A100** drops the `_DEFINITION` define. Its leaf is unchanged (LEAFEQ, no map).
- **engine/CTCCreatureGenerator.h**: the non-inline `HasHitCreationLimit` body under the `_DEFINITION` opt-in is removed; a non-inline
  definition in a shared header is how the clash happened. The new declaration-only opt-in `FABLE_RETAIL_CTCCREATUREGENERATOR_REGIONCREATIONCOUNT`
  adds the two protected class statics; RegionCreationCount is skipped when FRAME_PASS29 has already declared it.

## Names (one address, one name)
| address | was | now | evidence |
|---|---|---|---|
| 0x013BAD54 | `?g_GeneratedCreatureCount@@3JA` in 0x0074AF50 / 0x0074B2B0 (made up) | `?RegionCreationCount@CTCCreatureGenerator@@1JA` | Ego_d carved names (PUB32); 0x0074A190 and FrameUpdate 0x0074C130 already bind it (NF481) |
| 0x013824A8 | `?g_GeneratedCreatureLimit@@3JA` (descriptive, style) | `?RegionCreationLimit@CTCCreatureGenerator@@1JA` | Ego_d carved names (PUB32, one PDB set). The class has only these two statics; this is the limit HasHitCreationLimit compares RegionCreationCount with |

The old descriptive line for 0x013824A8 said the address had no name in Ego_d. That was wrong (finding G06-2), and the line is deleted
under the one-PDB rule (owner, 2026-11-30). The tests' own file statics are renamed the same way, so the residual census finds nothing.

0x013BAD54 keeps one more spelling, `?CreatureCount_013bad54@@3HA`. It comes from the destructor body row 0x0074AB00 (a made-up
`__fastcall` free function on local models), and fixing it needs a header port: T3_ADD line.

## Proof (`logs/`)
| gate | result |
|---|---|
| regrade | 5 / 5 MATCH or RELOCATION_MATCH, test PASS (strict headers + strict leaf) |
| 4b header equivalence | 32 includers, only kit rows differ |
| 7d LEAFEQ | 0x0074A100 137 B, 0x0074A190 75 B, 0x0074AF50 856 B, 0x0074B2B0 1208 B, 0x0074DBB0 79 B: all PASS |
| pk_all | 0 NEQ gained |
| vtgate2 | 4 OK |
| 6b | 0 clashes, 48 self hits |
| owner link | new: 0 LNK2005; HEAD: LNK2005 x3 on HasHitCreationLimit (the bug); 0 gained |
| residual census | 0 |
| tracker | 1 move: 013824a8 agree_descriptive -> agree_pdb |

Every COMDAT of the new unit object equals a HEAD copy from 0x0074AF50's or 0x0074B2B0's object (117 / 117). Four unreferenced
pick-any COMDATs that only 0x0074AF50's old object emitted are no longer emitted by the unit:
- the CBaseIntelligentPointer copy constructor, vftable and `??_G`;
- `vector<CDefIndex>::at`.

LEAFEQ.tsv carries ten `$L` jump-table label lines for 0x0074B2B0. The gate's lmap.py keys labels by section index, and the unit object
has more sections, so it finds none (finding G06-1; fix in the next tools patch). The lines were generated from the HEAD and new objects
at the gated commit. If an included header lands first and renumbers them, 7d stops; regenerate them then.

## Tables
- reloc_bindings: delete `?g_GeneratedCreatureCount@@3JA 013bad54` and `?g_GeneratedCreatureLimit@@3JA 013824a8`; add
  `?RegionCreationLimit@CTCCreatureGenerator@@1JA 013824a8` (witness 0x0074A190).
- descriptive_names: delete the 0x013824A8 line.
- T3: 0x0074AB00 header port.

## Landing
Independent of the other pending kits. EXPECTED_MOVES lists the move.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh G06 \
      "land: CTCCreatureGenerator::HasHitCreationLimit is defined once, in the tc_creature_generator Option S unit of 0x0074B2B0, and the two region statics take their Ego_d names (PLAN3 kit G06)" \
      "PLAN3 G06: the 4-way strong HasHitCreationLimit clash is gone (owner link 0 LNK2005), LEAFEQ x5, 0x013824A8 named RegionCreationLimit."
