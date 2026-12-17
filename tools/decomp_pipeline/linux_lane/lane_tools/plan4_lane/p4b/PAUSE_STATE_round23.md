# Agent B (PLAN5 round 23): state at the pause (2026-12-17)
S = /tmp/claude-0/s/998039617953/scratchpad. Lane `$S/p4b/`. Round-23 work is in `$S/p4b/r23/`. Earlier notes: PAUSE_STATE_round22.md .. _round1.
- `r23/a` = P4B_R23A, `r23/b` = P4B_R23B. Each holds K.tsv, HAND.tsv, DECISIONS.tsv, prep.sh / build.sh, compose and probe bodies.
  The out and gate folders are deleted (disk rule).
- `r23/b/probe/chk.py`: leafeq check for operator= probes (key `??4`). `r22/b/probe/chk.py` is for __adjust_heap.
- Scripts gate23.sh / dry23.sh / reset23.sh / dry_check23.sh run on wt_p4b23, which is removed at the pause. To recreate it, add the
  worktree at $S/wt_p4b24, then `sed s/wt_p4b23/wt_p4b24/g` and 23 -> 24 in the script names.
- Agents never commit or push. Disk rule as before.

## Kits this round (both handed to main)
- **P4B_R23A** (committed b40b0bfd8b, queued), 5 moves:
  - 3 __adjust_heap ports: 0x00680750, 0x00A5A580, 0x00A20750.
  - 0x00A5A7D0 respells its callee 0x00A586D0 from `_Push_heap` to `__push_heap` (Codex RESERVED, binding only). Main accepted this.
  - Codex riders 0x00680460 -> agree_std and 0x004CFD80 -> agree_unverified, listed in plan5/codex/RIDERS.tsv.
- **P4B_R23B**, 5 moves:
  - 3 CIntelligentPointer<T>::operator= self ports (0x0050F3D0, 0x00655180, 0x007B82C0), plus a MANIFEST_RELABEL of 2 catalog names.
  - Binders 0x00967650 / 0x0065EE66 moved onto the header's CTOR_OUTOFLINE / ASSIGN_OUTOFLINE opt-ins, which closes 0x0065E133 and
    0x0065E0F8.

## Rulings this round
- 0x004CBED0 stays LEFT; its FINDINGS line is in R23A.
- Codex riders: list each in the kit README. Main adds them to plan5/codex/RIDERS.tsv.

## LEFT / next
- **CIntelligentPointer<> left:**
  - B3 copy ctors 0x00654D58 / 0x0065D795 / 0x0065D7D6 / 0x0065D83E / 0x0065E65F: their binders are Codex C11 Buynode rows
    (`CRetailList_node0x10`). They need a Codex decision or a joint kit.
  - B4 0x004A96F0 (many binders), 0x0050F380 (binder 0x00931010 local CIntelligentPointerBuilding).
  - B5 0x00655145 (binder 0x006463FF is a local template with a CThing* ctor; its truth rider is in F2d).
  - 22 B7 vftable data records (`??_7?$CIntelligentPointer@V...`) and A2 0x01237F1C: a data route, not started.
- **Then:** NInventory::CTCInventoryBase (33), GFSerialiseMapBinaryOut<>() (27), the __pop_heap<>() / pair<> sort TUs,
  NGraphicAppearance::CTCGraphicAppearance (16), CCharString (15), FindMostRecentMessage<>() (14), then the rest by size (`r22/scope.tsv`).

## Lessons
- **catalog_standin:** a self respell can leave the record at catalog_standin when the catalog or manifest name is a placeholder
  (`_global::X_<addr>`). Add MANIFEST_RELABEL.tsv lines (address module name manifest_name_now manifest_module_now).
- **Binder ports onto CIntelligentPointer.h:** use the header's existing out-of-line opt-ins (CTOR_OUTOFLINE, ASSIGN_OUTOFLINE). The
  local struct's inline dtor copy renames to `??1?$CIntelligentPointer@...` and needs a HAND line (target `-`, map only).
- **Gained spelling on a callee:** when another binder spells the callee differently, respell that binder in the same kit (R23A,
  0x00A5A7D0).
