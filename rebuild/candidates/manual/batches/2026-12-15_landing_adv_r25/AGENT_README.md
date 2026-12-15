# Advisor work kit r25: 0x00A7A0A0 CNavQuadTree::SetUpRegions, with the CNavRegion constructor on one header text (Codex Q1, 2026-12-15)

**An attempt, gated in full. Every gate passes. Landing is the coordinator's / owner's decision.** Two RULINGS.md lines still
apply:
- "Not ruled": 0x00A7A0A0 stays on owner hold.
- Line 295, under kit N3: "Do not touch 0x00A7A0A0 / 0x00A78680 (2026-12-08 ruling stands)". This kit replaces the 0x00A78680 owner.

This kit answers the evidence question the 2026-12-08 block left open; it does not lift either line.
Codex's Q1 answer (`pending/2026-12-15_codex_answers/q1/`, read as text, nothing run from it) supplied the texts. Nothing is landed.
Gated by `land_check.sh` on origin/FullDecomp 88ef04724c with kit r22 applied (scratch local base 48a53cd082, never pushed). A passing run ends with `ADV_R25_GATES_PASS` (`logs/land_check.log`).

## The 2026-12-08 block's premise, and the answer
EXTRA_RULES 2026-12-08: "Retail ORs the region id at the three SetUpRegions expansions, while its out-of-line ctor 0x00A78680 and
LoadFromFile's expansion XOR. A row-local `|` ctor would give one address two bodies: a strong duplicate of landed 0x00A78680 that
differs from it (R3, pick-any rule)."

**Answer: no second text is needed. One header text gives every retail site, and every definer emits the same COMDAT.**

1. **One text.** engine/CNavRegion.h already has an in-class constructor body under FABLE_RETAIL_NAV_REGION_PACK_ID_PASS32. It is the
   max_index local, two (dead-arm) bounds asserts and two assignments: `RegionID = (map_index & max_index) << 16; RegionID |= internal_index & max_index;`
   (Ego_d lines 37..41; FableWin 0327DD60..0327E076). From that one text VC7.1 emits:
   - the XOR in the standalone body (0x00A786AA);
   - the XOR in LoadFromFile's expansion (0x00A7B079);
   - the OR at all three SetUpRegions expansions (0x00A7A0CD, 0x00A7A1D6, 0x00A7A35B).

   OR v XOR is the compiler's choice per site, not two sources. All three leaves match: 62 B, 2,503 B, 1,222 B.
2. **One body per address.** The owner 0x00A78680 moves onto that header body in the nf86 / nf88 pick-any form.
   - An anonymous-namespace helper, marked `Fidelity: scaffolding, not retail`, references the inline constructor. It names only the leaf.
   - 0x00A7AF60 LoadFromFile drops its own row-local `^` constructor and uses the same header body.
   - So the owner, LoadFromFile and SetUpRegions all emit one identical COMDAT: 62 bytes, the same raw bytes, one relocation (_malloc at
     +0x0D), selection pick-any (`logs/PROBES.txt` section 1).
   - Against HEAD's strong owner, only the selection differs (nodup -> any). Bytes and relocations are equal, and LEAFEQ v HEAD passes.
3. **The R3 duplicate was already at HEAD, and this kit removes it.** HEAD's owner and HEAD's LoadFromFile both define the constructor
   strongly. A real link of the two gives LNK2005 `??0CNavRegion@@QAE@JJ@Z`: PROBES section 2, and this kit's owner link on HEAD's objects
   (`logs/LINK_owners_head_lnk2005.log`, line 1). With the kit, that line is gone (`logs/LINK_owners_new_lnk2005.log`).
4. **Strong v pick-any, decided by the gates (PROBES section 2).**
   - Keeping the owner strong while the two callers emit pick-any copies gives LNK2005 (lk_strongown).
   - All three pick-any links clean (lk_pickany).
   - Codex noted that a header-only owner with no use emits nothing. The helper is what makes the owner's object carry its COMDAT.
5. **Every definer is in the link.** A census of the 147 landed rows that define any symbol the three objects define found that none
   defines the constructor (`logs/DEFINER_CENSUS_ctor.tsv`). No landed source opts into PASS32. The gate's row link carries the new row,
   the two new owner objects and the 147 definers (DEFINERS.txt).

## Rows
| address | change | bytes |
|---|---|---|
| 0x00A78680 `??0CNavRegion@@QAE@JJ@Z` | owner: header body + pick-any helper (replaces a row-local class model with its own `^` text). The HEAD test is kept. | 62 |
| 0x00A7AF60 `?LoadFromFile@CNavQuadTree@@QAE_NAAVCAFile@@JABVC2DBoxI@@AAVCASuspendableProcess@@@Z` | owner: Codex's LoadFromFile text (row-local ctor removed, PASS32 opt-in). The HEAD test is kept. | 2,503 |
| 0x00A7A0A0 `?SetUpRegions@CNavQuadTree@@AAEXJ@Z` | new row, /O2: Codex's text + header comment, Codex's test (`00a7a0a0_TEST PASS`; Codex reports 3,456 graph, 7 list and 49 packed-index cases) | 1,222 |

- Catalog: one new row (NEW_ROWS.tsv, manifest have). Oracle label line (LABELS.tsv). No table changes.
  - All 26 relocation pairs of the new row are already bound, so `reloc_bindings.tsv` is unchanged.
- The BlockedNode tracker disagreement Codex mentions is separate, and untouched.

## Gates (`logs/land_check.log`)
- Strict headers + strict leaf: 3 / 3 MATCH or RELOCATION_MATCH with test PASS. No HDR_AS_HEAD entries.
- LEAFEQ v HEAD:
  - 0x00A78680: PASS (62 B, 1 relocation);
  - 0x00A7AF60: PASS (2,503 B, 76 relocations).
- pk_all: 0 gained NEQ. 6 NEQ copies that the owners' HEAD objects also have are untouched.
- vtgate2: 1 object with a vftable, OK.
- Real VC7.1 links (LNK2005 lines in `logs/LINK_*_lnk2005.log`):
  - row link (new row + 149 definers, including both new owners) v the definers alone: 6 v 6 symbols, **0 new**. None is the ctor.
  - owner link (2 new owner objects + 147 definers) v HEAD's owner objects: **0 gained, 1 lost** (the HEAD ctor LNK2005).
- Tracker: 1 move, expected (0x00A7A0A0 - -> agree_pdb). Residual binders: 0.

## Landing
Gated on origin with kit r22 applied (r22's owner link compiles 0x00A7AF60), so land r22 first. `KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv`, kit r25, if the hold is lifted.
