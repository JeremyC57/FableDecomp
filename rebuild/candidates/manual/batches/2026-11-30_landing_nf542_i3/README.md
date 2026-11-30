# NF542 landing (2026-11-30): NF539-1's three units by PDB-build call targets, three strong-definer ctor units, IsAngry, seven screened singles

The hand-back is in `pending/2026-11-30_nf542_handback/` (with the screen NF543 works from), and rulings NF542-1..3 are in
BRIEF_NF_BATCH.md. The batches are `_i3/` (this one) and `../2026-11-30_landing_nf542_{i1,i2,s4}/`.
- **Result:** 20 rows. agree_pdb 32,292 -> 32,306 (14 moves). Landed with `land_all.sh`; I3's pk stop was 0x006C59A0's HP31-1 copy,
  checked by hand.

## The runs
- **I3 (6 rows, three units, NF542-2):** the units NF539-1 pulled. The tie is broken by the call target in the PDB builds.
  - The retail callers are proven, all agree_pdb: 0x009C5310 InitBuffers, 0x0066FF20 CTCCoopSpirit::SwapToHero and 0x00684050
    DecriminaliseAllKnownCrimes.
  - 0x009C5110 -> `?ClearBuffers@CFileInstaller@@QAEXXZ`.
  - 0x00449CB0 -> `?UpgradePlayerToMainPlayer@CPlayerManager@@QAEXJ@Z`, not NF539's SwapInPlayerToMainPlayer
    (`../../pending/2026-11-30_nf539_handback/CORRECTION.md`). SwapToHero calls Upgrade at this point in Ego_r and FableWin, and the body
    calls Kill and GetPControlledCreature twice, as Ego_r's Upgrade does. (0x00449B40 turned out to be RemovePlayerCharacter, NF543-1,
    so SwapInPlayerToMainPlayer has no retail candidate.)
  - 0x006C59A0 -> `?Decriminalise@CTCHeroOpinionDeedLog@@QAEXJ@Z`. It keeps HEAD's leaf-referenced NEQ `?find@CDeedMap` copy
    (0x006C77E0). The coordinator's objdump compare of the lander's objects reads them identical HEAD against new apart from the self's
    name (HP31-1).
  - Table changes:
    - two replaces;
    - three adds witnessed by 0x0066FF20;
    - the delete of the stale `?GetPlayer@CPlayerManager@@QAEPAUCPlayer@@J@Z` line. The coordinator's census found no source declaring
      GetPlayer with a `struct CPlayer` return: the three CThingSwitch rows get `class CPlayer` from `engine/CPlayer.h`, and 0x0083C690
      declares `class CPlayer`.
  - Three descriptive_names lines were removed by content. Closes the three NF539-1 HOLDS lines.
- **I1 (6 rows, three units, NF542-3):** 0x007412B0, 0x00873A10 and 0x008D8120, each with the landed owner that defined its new self
  strongly: 0x00741390, 0x00873930 and 0x008E3A20.
  - Each owner's ctor becomes `__declspec(noinline) inline` (NF540-3). The two implicit-destructor owners take the anonymous placement-new
    helper.
  - 0x00741390's NEQ stand-in ctor body becomes retail's (R491-6), so its copy reads EQ (146 B) at 0x007412B0.
  - The owners' Leaf lines (two destructors, one `Alloc`) never equal a partner's ctor spelling. pk shows only the anonymous helpers gained
    (NOADDR), and no `??_G` / `??1` / `??_7` at a table address.
- **I2 (1 row):** 0x007BBA50 `?IsAngry@CTCOnHeroPush@@QBE_NXZ`. `return DistPushed > limit;` compiles to retail's bytes.
- **S4 (7 rows, from NF542's screen, NF542-1):** 0x008E5750, 0x008802B0, 0x0083BD80, 0x008006D0, 0x00723AC0, 0x004C0000 and 0x0048F1F4.

## Before landing
- **T3:** `t3_mentions()` finds no line naming any row. NF542's list (482, 1028, 3048) names them only in other columns, so nothing was
  pulled.
- **Census, by source text, not by compile:** the outside hits are declarations (0x0092B800, 0x0083C5D0) or another overload (0x0096DD10).
- **pk evidence:** leaf-referenced NEQ only on 0x006C59A0, as stated.

## Checks
- **land_all.sh:** pre OK on all four runs; land 1 + 6 + 7 + 6, 0 held; multi-target 21 -> 21; relabel 3.
- **Tracker:** against the post-0x009B05F0 rec dump. Exactly the 14 expected moves, giving agree_pdb 32,306; no extra CHANGED records.
- **pk:** 0 leaf-referenced NEQ except the HP31-1 copy.
- **Re-witness:** 0 missing pairs. The controls are 1 of 1, 25 of 25 (20 through a slot), 7 of 7 and 13 of 13 (I3 by hand).
