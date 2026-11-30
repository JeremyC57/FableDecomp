# NF543 landing (2026-11-30): 24 rows at `CF` and above from NF542's screen

The hand-back is in `pending/2026-11-30_nf543_handback/`, and rulings NF543-1..3 are in BRIEF_NF_BATCH.md. The batches are `_s1/` (this
one) and `../2026-11-30_landing_nf543_{u2,i2}/`.
- **Result:** 24 rows. agree_pdb 32,329 -> 32,352 (23 moves). Landed with `land_all.sh`. Every new self is in Ego_r and FableWin; no
  relabel or descriptive line.

## The runs
- **S1 (15 rows):** item 1's clean singles from NF542's screen.
  - 0x00A762F0 `?SetUpMapStructure@CNavQuadTree@@QAEXABVC2DVector@@MMJ@Z` retypes its row-local +0x10 / +0x14 to float. That matches
    `engine/CNavQuadTree.h`'s MapWidth / MapHeight (NF543-2, NF535-5).
  - Debt: 0x004B4590 keeps two reach-only NEQ CCountedPointer<CGameScriptThingManager> copies that HEAD has too.
- **U2 (2 rows, one unit):** 0x006619F0 with its only other binder 0x007339E0. TABLE_CHANGES deletes the long-form SetLastActionHandedness
  line.
  - 0x007339E0 carries a tabled `?A0x` anonymous-namespace data name. NF543 showed the hash does not follow the file's content (NF537-1).
    The landing's re-witness reproduced that line (control 1 of 1).
- **I2 (7 rows):** item 2's rows.
  - 0x007AA840 `?FinishMove@CTCAssassinRush@@AAEXAAVCThingCreatureBase@@@Z` uses the pick-any form with the landed 0x006E8730 friend-helper
    class (NF543-3).
  - The coordinator's pk `--addrs` on HEAD's owner 0x007AAC50 reads its copy pick-any and EQ at 0x007AA840 (49 B), so the row adds no
    strong copy.

## Held and written up
- 0x00449B40 (R3) is `?RemovePlayerCharacter@CPlayerManager@@QAEXJ@Z`, not SwapInPlayerToMainPlayer (NF543-1). It holds for header
  declarations (HEADER_QUEUE F543-2).
- F542-1 (0x00A76580 + 0x00A7D900) needs a CNavQuadTreeNode opt-in (F543-1).

## Before landing
- **Marker:** written by hand first.
- **T3:** `t3_mentions()` finds no line naming any row. NF543's list (2974, 3030, 1221, 2985) names them only in other columns.
- **Census, by source text, not by compile:** the outside hits are other overloads (0x0066B280, 0x009BA330, 0x009BA170, 0x007714B0),
  default ctors or destructors, or declarations. None shares a new self.
- **pk evidence:** no leaf-referenced NEQ copy.

## Checks
- **land_all.sh:** pre OK; land 15 + 2 + 7, 0 held; multi-target 21 -> 21.
- **Tracker:** against NF541's post rec dump. Exactly the 23 expected moves, giving agree_pdb 32,352.
- **pk:** 0 leaf-referenced NEQ; 2 reach-only NEQ (debt).
- **Re-witness:** 0 missing pairs; controls 16 of 16, 1 of 1 and 6 of 6.
