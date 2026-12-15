# Plan 3 kit o03: ConvertVector and the C3DAnimationInterpolator two-state constructor take the pick-any form (two LNK2005 debts cleared)

Staged and gated; nothing landed. These are owner ports in the r16 / nf86 / nf88 style, for advisor findings r20-2 (ConvertVector) and r20-3
(the C3DAnimationInterpolator constructor). This is an in-place kit with three owners, no table change, no rename and no tracker move. Gated
by `land_check.sh` on origin/FullDecomp (`logs/GATED_AT.txt`); a passing run ends with `ADV_O03_GATES_PASS` (`logs/land_check.log`).

## Definer census (every landed row that names the function, compiled with its catalog flags)
| symbol | home | definers at HEAD |
|---|---|---|
| `?ConvertVector@CUIScreenUnitConverter@NUISystem@@SI?AVC2DVector@@V3@@Z` | 0x0052E580 (strong, row-local model) | pick-any: 0x00531EC0, 0x005B9641, 0x0060EEB0, 0x0061E6D0, 0x006224C0 (27 rows naming it compiled) |
| `??0C3DAnimationInterpolator@@QAE@ABVC3DAnimationBlendState@@0@Z` | 0x00550A20 (strong, row-local models) | **strong: 0x005502E0** (a second strong definer); pick-any: 0x0064E978, 0x005B9641 (37 rows naming the class compiled) |

At HEAD every copy was byte- and relocation-identical to its home. Only the COMDAT selection differed (shared_gates.py comdat_cmp: "selection
2 v 1").

## Changes
| row | change |
|---|---|
| 0x0052E580 ConvertVector | The row-local CUIScreenUnitConverter model is gone. The row takes the header's inline body (engine/NUISystem_CUIScreenUnitConverter.h, VECTOR + VECTOR_INLINE + ORIGINAL_DIMENSIONS: the direct-global text 0x0060EEB0 / 0x005B9641 use). A scaffolding helper takes its address (r16 form). The ConvertX / ConvertY text of the other three emitters gives the same COMDAT, but it also emits ConvertX / ConvertY copies, which have their own rows (0x0052E470 / 0x0052E4D0). |
| 0x00550A20 two-state ctor | The row-local models (SCountedAnimation_00550a20, a local C3DAnimationBlendState, C3DAnimationInterpolator) are gone. The row takes the shared header's inline constructor (engine/C3DAnimationInterpolator.h under FABLE_RETAIL_CLOTHING_INTERPOLATOR_STATE_CTOR_PASS33, 0x005B9641's text) and gains its `// Leaf:` line. A constructor has no address to take, so the scaffolding helper is **kit r25's constructor form** (0x00A78680): an anonymous-namespace function that constructs into caller storage with placement new (`#include <new>`), marked `Fidelity: scaffolding, not retail` and never called. No pragma and no new scaffolding form. (A first text with an inline_depth(0) helper was withdrawn on the advisor's ruling; r25's form passes, so it is the one device.) |
| 0x005502E0 NUISystem::CMesh::Draw | Its own out-of-class definition of the constructor is now `inline`, with a trailing comment on the same line (no line moves). Draw is unchanged: the whole-object objeq passes, and only the constructor's COMDAT selection goes 1 -> 2. |

## Proof (`logs/COMDAT_CMP.txt`, `logs/land_check.log`)
- comdat_cmp is IDENTICAL for every emitter's copy against the new owner COMDAT: ConvertVector x5, the constructor x3 (0x0064E978,
  0x005B9641, and 0x005502E0's new copy).
- LEAFEQ PASS against HEAD: ConvertVector 80 bytes / 5 relocations; the constructor 65 bytes / 3 relocations. OBJEQ_RENAME PASS for
  0x005502E0 (66 sections, 101 symbols; objeq does not compare the COMDAT selection).
- Gated again on the current origin after the constructor form changed (`logs/GATED_AT.txt`).
- Strict headers + strict leaf: 3 / 3 RELOCATION_MATCH, test PASS. The two owner tests are standalone models and are unchanged.
- pk_all: 0 NEQ gained (EQ 52, NOADDR 51). The constructor owner now also emits the pick-any copies every TU that constructs the class
  emits (blend-state copy and destructor, vftables, scalar deleting destructors). Those with a retail home read EQ (0x004C2DF0, 0x004C3D10,
  ??_GCBaseClass EQ_AMBIG as in 0x005B9641).
- vtgate2: 2 objects with vftables, both OK.
- Owner link 7b, with the 3 new owners and the 11 definers (`OWNER_DEFINERS.txt`):
  - HEAD: 10 LNK2005 lines, of which 5 are ConvertVector, 3 the constructor and 1 ConstructQuestListPC.
  - After: **2 lines, ConstructQuestListPC only**. 0 gained. Both target clashes are gone.
- Tracker: 0 moves.

`reloc_bindings.tsv`: unchanged.

## Header equivalence
No shared header text changes. `FILES.tsv` lists only the three row sources (`logs/HEADER_EQUIVALENCE.txt`), so land_check step 4b does not
apply: no includer's preprocessed text can change. The two ports *use* existing opt-ins of engine/NUISystem_CUIScreenUnitConverter.h and
engine/C3DAnimationInterpolator.h.

## Booked (`T3_ADD.tsv`)
- **0x0061E6D0 ConstructQuestListPC.** 0x006224C0 OpenInventoryPC's in-row `inline` definition emits it pick-any, while the home defines it
  strongly (pre-existing LNK2005, seen in this kit's owner link). comdat_cmp finds equal bytes and relocations, with only the selection
  differing, so the same owner port is expected to clear it.

## Landing
This kit is independent of o01 / o02.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o03 \
      "land: ConvertVector and the C3DAnimationInterpolator two-state constructor take the pick-any form, clearing two LNK2005 debts (plan 3 kit o03)" \
      "Owner ports in the r16 form: every landed copy is comdat_cmp IDENTICAL to the new owner COMDAT; owner bytes LEAFEQ-equal to HEAD."
