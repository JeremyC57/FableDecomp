# NF539 landing (2026-11-30): 34 rows at `CF` and above: registered guesses yield to PDB names, the sort helpers unit, AddResource binders, P6 singles

The hand-back is in `pending/2026-11-30_nf539_handback/`, and rulings NF539-1..4 are in BRIEF_NF_BATCH.md. The batches are `_d1/` (this
one) and `../2026-11-30_landing_nf539_{a1,b2,c3,d2,e4,e5}/`.
- **Result:** 34 rows. agree_pdb 32,264 -> 32,291 (27 moves: 12 from agree_descriptive, 15 from split_fixable). Landed with `land_all.sh`;
  E5's and A1's pk stops were HP31-1 copies, checked by hand.
- 12 descriptive_names lines were removed by content (`DESCRIPTIVE_REMOVED` in the coordinator's scratch): each registered guess now has
  its PDB name.

## The runs
- **A1 (1 row, HP31-1):** 0x0055EF00 OnOkClicked -> `?DisplayErrorMessage@CTCHeroOnlineScoreboard@@QAEXABVCWideString@@@Z`.
  - It keeps HEAD's leaf-referenced NEQ `CCountedPointer<NUISystem::CAction>` ctor copy (0x0042AA29).
  - The coordinator's objdump compare reads disassembly, relocations and symbols identical HEAD against new apart from the self's name.
  - Closes HOLDS line 154.
- **B2 (3 rows, one unit, NF539-2):** 0x006238A0's `??RCTestQuestNameCompare@@QBE_NABVCTestQuest@@0@Z`, with the sort helpers 0x006251C0 /
  0x00625440 carrying the same body.
  - All three copies read EQ at 0x006238A0, and the unit link removes HEAD's duplicate.
  - Closes HOLDS line 155.
- **C3 (3 binders, no move):** 0x009AD6E0, 0x00A25D20 and 0x00A42EA0 call AddResource by reference, the PDB form bound at 0x009FBFE0.
  T3 line 2974 (nf374, 0x00A42EA0) was pulled for the landing and restored byte-for-byte.
- **D1 (10 rows) and D2 (4 rows):** registered selfs that move to their PDB names; binders 0x00635840 and 0x00994960 come with them.
  - The second source is a vftable slot, a string or a call target. For 0x0099B240, 0x009DE2A0, 0x006BC210 and 0x0077F7E0 it is
    NF539-1's elimination test, which the coordinator ran on NF540's post rec: one unbound PDB name with the signature in the class, and one
    unproven address.
  - 0x00802650 lands on NF539-1(b): its PDB field PTargetLockedThing is pinned at +0xE4 by the agree_pdb 0x004E2328.
  - **Pulled** (elimination test fails; NF542 item 3):
    - 0x009C5110 + 0x009C5310: two unbound CFileInstaller names.
    - 0x00449CB0 + 0x0066FF20: two names, two addresses. D2's GetPlayer table delete leaves with them.
    - 0x006C59A0 + 0x00684050: five unproven addresses.
- **E4 (3 rows, NF539-3):** the CUserProfileManager accessors, char -> bool const (FableWin-only names). 0x00548590 is pick-any, EQ beside
  the header-emitted copy in 0x0087BD70. 0x005485D0 stays strong; the latent duplicate with the header goes to the header queue.
- **E5 (10 rows):** P6 singles. 0x0066EAB7 keeps HEAD's leaf-referenced NEQ STLport vector-ctor copy (0x0066ECBE); the objdump compare reads
  it identical HEAD against new apart from the self's name (HP31-1).

## Before landing
- **T3:** `t3_mentions()` on all rows finds only line 2974.
- **Census, by source text, not by compile:** class token and member over `rebuild/src`. The outside hits are other overloads, another
  class's constructor (`NUISystem::CManager`) or declarations. None defines a new self.
- **pk evidence:** the agent's `pk_n_*` files show leaf-referenced NEQ copies only on 0x0055EF00 and 0x0066EAB7, as stated.
- **Cross-check against NF540:** no NF539 row names a spelling NF540 changed.

## Checks
- **land_all.sh:** pre OK on all seven runs; land 3 + 3 + 4 + 3 + 10 + 10 + 1, 0 held; multi-target 21 -> 21; relabel 12.
- **Tracker:** against NF540's post rec dump. Exactly the 27 expected moves, giving agree_pdb 32,291.
- **pk:** 0 leaf-referenced NEQ except the two HP31-1 copies; C3's two reach-only NEQ copies are NEQ in HEAD too.
- **Re-witness:** 0 missing pairs in every run. The controls are 5, 8, 2, 0, 6, 7 and 0 of the same; E5's and A1's witnesses were run by hand.
- **Derived slot adds:** 14, other-spelling pairs, unapplied (RHP25-5).
