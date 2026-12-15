# Plan 3 kit o02: n08 F2, the CWorldMap block-height inline gets its own name; the CMap callees get their PDB access; two owners go pick-any

Staged and gated; nothing landed. This kit covers three items.
1. **n08 F2** (owner 2026-12-15, "Accept if mapped"). The rows inline 0x0063A7E0 but spell it with 0x0063A5F0's name; they now use its own name.
2. **n06 leftovers** (the "friend with proof" rule). Six binders call two protected CMap members, the access-letter targets 0x0081FA90 and 0x00820100.
3. **Two owner ports** remove the LNK2005 debts these rows carry.

All edits are in place on models the rows already carry (no new model). The kit changes 7 landed rows (`OWNERS.tsv`), deletes 2 table lines
and makes 2 tracker moves. Gated by `land_check.sh` on origin/FullDecomp (`logs/GATED_AT.txt`); a passing run ends with `ADV_O02_GATES_PASS`
(`logs/land_check.log`).

## 1. The inline of 0x0063A7E0 is GetThemeSizeZAtBlock (0x0063B0F0, 0x0063AEE0)
- **Two rows, not one.** n08 found 0x0063B0F0 GetHighestThemeSizeZInArea. 0x0063AEE0 IsLineOfSight inlines the same body under the same
  wrong name (its comment says 0x0063A7E0).
- **Identity.**
  - 0x0063A7E0's landed self is `?GetThemeSizeZAtBlock@CWorldMap@@QBEMABVC2DCoordI@@@Z` (Ego_r, FableWin and Ego_d), and its body is token for
    token the inline's body.
  - 0x0063A5F0 (`GetThemeMinCameraSizeZOffsetAt`, two PDB sets) is the byte twin that forwards to CMap 0x0081FA90 instead.
  - Retail has no identical-code folding, so the two are different members.
- **Change.** The member declaration, the out-of-class definition and the call sites in each row are respelt. The comment lines are updated.

## 2. CMap::GetThemeMinCameraSizeZOffsetAt / GetThemeSizeZAt (C2DCoordI) are protected; CWorldMap is CMap's friend
- **Access letter.** All three PDB sets spell both members `IBE` (protected const):
  `?GetThemeMinCameraSizeZOffsetAt@CMap@@IBEMABVC2DCoordI@@@Z` (0x0081FA90) and `?GetThemeSizeZAt@CMap@@IBEMABVC2DCoordI@@@Z` (0x00820100).
  Both are the landed selves.
- **Retail call.** CWorldMap members call them on `PeekMap(map)`: 0x0063A5F0 / 0x0063BB40 call 0x0081FA90, and 0x0063A7E0 calls 0x00820100.
  The shared engine/CMap.h already makes CWorldMap CMap's friend (FABLE_RETAIL_CMAP_CWORLDMAP_FRIEND), so the landed header rows bind IBE.
- **Change.** The six rows' local CMap models move the two declarations under `protected:`, with `friend class CWorldMap;` and the proof
  comment.
  - Binders of 0x0081FA90: 0x0063A5F0, 0x0063BB40, 0x0063BF20, 0x0063C230.
  - Binders of 0x00820100: 0x0063AEE0, 0x0063B0F0.
  - These are the census binder sets (object truth); n06 had them as FAIL ("does not compile after the edit": the caller is not a member).
  - The other five rows that share this local CMap text bind neither member and are unchanged.

## 3. Owner ports: 0x0063A7E0 and 0x0063BB40 emit pick-any COMDATs
- 0x0063A7E0 defined GetThemeSizeZAtBlock strongly, while 0x0063B0F0 / 0x0063AEE0 emit it pick-any. 0x0063BB40 defined
  GetThemeMinCameraSizeZOffsetAtBlock strongly, while 0x0063BF20 / 0x0063C230 emit it pick-any.
- Each owner's definition is now `inline`, and a scaffolding helper in an anonymous namespace takes the member's address (`// Fidelity:
  scaffolding, not retail`), as in kit r16 / nf86 / nf88.
- `logs/COMDAT_CMP.txt` (shared_gates.py comdat_cmp): every emitter's copy is IDENTICAL to its owner's new COMDAT (selection, size, bytes,
  relocation symbols). Against the HEAD owner, only the selection differed (2 v 1).
- 0x0063BB40 and 0x0063A5F0 also gain their `// Leaf:` lines, which strict leaf needs.

## The F2 rule: the link census under the rename map
The owner link 7b has the 7 new owner objects plus the definers 0x0081FA90, 0x00820100 and 0x0063A540.
- **HEAD:** 2 LNK2005 symbols (`logs/LINK_owners_head_lnk2005.log`):
  - `?GetThemeMinCameraSizeZOffsetAt@CWorldMap@@QBEMABVC2DCoordI@@@Z`: strong 0x0063A5F0 v the inlines of 0x0063AEE0 / 0x0063B0F0. This is the F2
    clash.
  - `?GetThemeMinCameraSizeZOffsetAtBlock@...`: strong 0x0063BB40 v 0x0063BF20 / 0x0063C230.
- **Rename only:** the first clash maps to `?GetThemeSizeZAtBlock@...` (strong 0x0063A7E0 v the same two inlines), with the same count and
  the right owner.
- **With the owner ports:** **0 LNK2005** (`logs/LINK_owners_new_lnk2005.log`). Both clashes are removed, not moved. 0 gained.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| regrade, strict leaf | 7 / 7 RELOCATION_MATCH, test PASS. 0x0063A7E0 under strict headers too. The six local-model rows are `HDR_AS_HEAD.txt` rows: their 33 SHARED_HEADER_AVAILABLE / HEADER_POLICY lines are the same at HEAD and after (`logs/HDR_AS_HEAD_warnings_*.txt`), so no row gains a warning |
| rename equality 7c | OBJEQ_RENAME PASS for 0x0063A5F0, 0x0063BF20, 0x0063C230 (CMap QBE -> IBE), 0x0063AEE0, 0x0063B0F0 (that, plus the inline's name) |
| leaf equality 7d | LEAFEQ PASS for the two owner ports, 0x0063A7E0 (106 bytes) and 0x0063BB40 (114 bytes, CMap map) |
| pk_all | 0 NEQ gained (EQ 4, NOADDR 15) |
| vtgate2 | no vftables |
| owner link 7b | HEAD 2 LNK2005 symbols, after 0, gained 0 |
| residual-binder census | 0 (`RESIDUAL_OK.tsv`: the remaining text hits spell the IBE members or are comments; the object-truth binder sets of the QBE spellings were exactly these rows) |
| tracker | 2 moves, as expected: 0x0081FA90 and 0x00820100 split_fixable -> agree_pdb |

`reloc_bindings.tsv`: **2 deletes**, the QBE stand-in lines at 0x0081FA90 and 0x00820100.

## Landing
This kit is independent of o01. It replaces 0x0063B0F0, which n08 last landed; the HEAD sha1 is pinned in `FILES.tsv`.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh o02 \
      "land: the CWorldMap block-height inline takes its own name, the CMap callees their PDB access, and two block-query owners go pick-any (plan 3 kit o02)" \
      "n08 F2 and six n06 access leftovers under the owner's mapped-LNK2005 and friend-with-proof rules; the two LNK2005 clashes are removed, bytes and relocations equal under the rename."
