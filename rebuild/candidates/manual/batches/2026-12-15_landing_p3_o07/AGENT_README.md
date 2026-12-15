# Plan 3 kit o07: the anonymous-namespace filter 0x00857250 and the RemoveLOD access leftover (a friend with proof)

Staged and gated; nothing landed. Two held items of PLAN3 N2: S2_02's anonymous-namespace hold and one of the four n06 access leftovers the
owner allowed through a friend "with proof". 2 landed rows change, 2 `reloc_bindings.tsv` lines, 3 tracker moves. Gated by the shared kit gate
on origin/FullDecomp (`logs/GATED_AT.txt`); the run ends with `KIT_O07_GATES_PASS` (`logs/land_check.log`).

## Changes (each proven by OBJEQ_RENAME against HEAD)
| row | was | now |
|---|---|---|
| 0x00857250 | global `struct CThingFilter_CombatCanCollideOrInteractWithThing`, `operator()(CThing*) const` | the class in the anonymous namespace, `operator()(const CThing&) const`: Ego_r + FableWin `??RCThingFilter_CombatCanCollideOrInteractWithThing@?A0xad05d24c@@QBE_NABVCThing@@@Z` |
| 0x00A254A0 | `C3DMeshLODInfo_Methods::OnResourceLoadAborted` (a row-local subclass) calling public non-const `C3DMeshInfo::RemoveLOD` | `C3DMeshLODInfo::OnResourceLoadAborted` (virtual, `UAE`) calling private const `RemoveLOD` (`ABE`) through `friend class C3DMeshLODInfo` |

**0x00857250 (GOTCHAS 501 / 527 / 756).** The functor is not polymorphic, so the exe's RTTI carries no type from this TU and the PDB hash stands.
The table already binds it at this address (witness 0x0085B160). The row follows the landed sibling 0x008565E0 CThingFilter_CombatIsStrikeToStrike:
- `// Leaf:` is the `@?A0x` prefix;
- RENAME / OWNERS / SELF_SYMBOLS carry the PDB hash ad05d24c;
- the shared objeq_rename and the gate's leaf checks normalise the eight hash digits, so the build path's hash does not matter.

**RemoveLOD (owner decision, EXTRA_RULES 2026-12-15: a friend with no PDB support, with proof).**
- Access: Ego_r + FableWin `?RemoveLOD@C3DMeshInfo@@ABEXK_N@Z` is private const.
- Retail call: 0x00A254A0 calls 0x00A249A0.
- The row's local C3DMeshInfo model declares `friend class C3DMeshLODInfo;` with a comment that says so. engine/C3DMeshLODInfo.h already
  carries the reverse friend.
- Friendship is not inherited, so the C3DMeshLODInfo_Methods stand-in goes. The binder's self takes its PDB spelling
  (`?OnResourceLoadAborted@C3DMeshLODInfo@@UAEXXZ`, a CResource virtual), and the local model's CResource pad shrinks by the vptr.

`reloc_bindings.tsv`: delete `?RemoveLOD@C3DMeshInfo@@QAEXK_N@Z` 0x00A249A0 (its only binder is respelt); add the PDB self of 0x00A254A0.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 2 staged sources, 0 gained warnings (both HDR_AS_HEAD) |
| regrade | 2 / 2 RELOCATION_MATCH with test PASS (strict headers + strict leaf; the `?A0x` prefix leaf passes) |
| rename equality | OBJEQ_RENAME PASS 2 / 2 |
| pk_all | 0 NEQ gained |
| strong-definition pre-check | 0 clashes |
| owner link | 0 LNK2005 (HEAD 0) |
| residual-binder census | 0. The old 0x00857250 self is still named in text by 0x0085B160 / 0x0085B2A0 / 0x0085B5B0, which were compiled and bind only the anonymous-namespace spelling (RESIDUAL_OK.tsv) |
| tracker | 3 moves, all in EXPECTED_MOVES: 0x00857250 / 0x00A249A0 split_fixable -> agree_pdb, 0x00A254A0 rtti_identified -> agree_pdb |

## Held (FINDINGS o07-3, T3_ADD.tsv)
The other three n06 access leftovers need an owner or header port first:
- **0x00582027 GetQuickAccessNextFreeSlot.** Binder 0x0058509F defines a same-TU copy, which retail's ecx knowledge needs. The const
  respell would clash strong-v-strong with the home, so the home needs the pick-any form first.
- **0x00686DB0 GetPLocalSeed.** Binder 0x00731BF0 is a free-function stand-in over the flattened CTCSpotLight header. It needs the
  CTCBase-based branch and a GetPLocalSeed opt-in.
- **0x00B2F8B0 ClearHandles.** Binder 0x00B2F8E0 is a `_Methods` stand-in. It needs CheckVisibilityResult declared in
  engine/CEnginePrimitiveOcclusionManager.h, then the friend.

## Landing
Independent of the other kits; touches no K02 / K02b / n13 row.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o07 \
      "land: the combat collide filter moves into its anonymous namespace and C3DMeshInfo befriends C3DMeshLODInfo for RemoveLOD, with proof (PLAN3 kit o07)" \
      "PLAN3 N2 o07: objeq_rename 2 / 2, 0 LNK2005, 3 tracker moves, 1 table delete + 1 add."
