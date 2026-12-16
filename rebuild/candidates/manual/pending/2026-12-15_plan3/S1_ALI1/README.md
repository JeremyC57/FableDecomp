# Plan 3 kit S1_ALI1: four stand-in class names below 0x00840000 take their PDB class names, and two data tables take their PDB spellings

Staged and gated by N3 (S1 sweep, round 2). Nothing is landed. The kit holds the route-first **alias** and **data** kinds over S1_02..S1_46. The coordinator ruled that the two kinds may share one kit (Q1), and each has its own rate line below. Built with `naming_batch/respell_batch.py` (prep / build) and gated by the shared kit gate (stub `land_check.sh`).

- **7 landed rows change**, all below 0x00840000. No header or test changes.
- **Tables:** 3 `reloc_bindings.tsv` deletes and 3 `self_symbols.tsv` replacements.
- **7 tracker moves** (`EXPECTED_MOVES.tsv` = the tracker).
- Excluded: no K04-K07, identity-screen, excl10 or two-homes address; no STLport, GetDef or vftable line.
- No pending kit names these rows. I grepped the OWNERS.tsv / FILES.tsv of every pending kit at origin, N1_E1A included.
- Gated on origin/FullDecomp 733c66d80c (`logs/GATED_AT.txt`). Run 2 ends with `KIT_S1_ALI1_GATES_PASS` (`logs/land_check.log`).

## Changes (each proven by OBJEQ_RENAME against HEAD)
| row | target | change | evidence |
|---|---|---|---|
| 0x0045403D (self) | `??4CDragonActionNapalmDef@@QAEAAV0@ABV0@@Z` | local `CBase_00431f10_Derived_0045403d` -> `class CDragonActionNapalmDef : public CDefClassBase` | **one PDB** (FableWin); Ego_r layout CDragonActionNapalmDef 56 B = CDefClassBase 0x28 + the four words copied |
| 0x004E15A0 (self) | `??4CFishingRodDef@@QAEAAV0@ABV0@@Z` | local `CBase_00431f10_Derived_004e15a0` -> `class CFishingRodDef` | **one PDB** (FableWin); Ego_r CFishingRodDef 60 B = 0x28 + five words |
| 0x006815F0 (self) | `??0COpinionTransientOffset@@QAE@XZ` | local `SRecord_006815f0` -> `COpinionTransientOffset`. The truncated `// Leaf:` line now carries the full name. | Ego_r + FableWin; Ego_r 24 B, six words |
| 0x00579CFB (binder of 0x00579C35) | `??0SExpSpendUndo@@QAE@ABU0@@Z` | the pair's second member type `CSecond_00579c35` -> `SExpSpendUndo` (struct-keyed as in the PDB) | Ego_r + FableWin; the 7 other binders already spell it |
| 0x00633BF0, 0x00633CB0 (binders of 0x013B8C88) | `?PlayerModeInfo@CPlayer@@0QBVCPlayerModeInfo@@B` | `private: static const CPlayerModeInfo PlayerModeInfo[]`, CPlayerModeInfo class-keyed. The datum stays declaration-only (B7 data rule). | Ego_d set (`pdb_sets`); engine/CPlayer.h declares it so for the definer, landed `_$E1` row 0x0121AF20 |
| 0x006B97E0 (binder of 0x0129A168) | `?CRC32TAB@@3QBKB` | `#define FABLE_RETAIL_CRC32TAB_PASS29`, the existing engine/CCRC.h opt-in. 20 landed rows already bind this name. | CCRC.h: Ego_r / FableWin / Ego_d (`pdb_sets` lists Ego_d) |

On the local renames:
- The four renamed local classes have no shared header. The header gate printed NOTE lines only, with 0 gained warnings.
- Every binder of the three old data / callee spellings moves, so the table lines are deleted, not re-witnessed.
- Whether retail's `??4` members were compiler-generated was not checked. The row keeps HEAD's user-written strong shape, and 6b found no landed definer of the new selves.

## Gates (`logs/land_check.log`, run 2)
Run 1 stopped at 6b (`logs/land_check_run1_6b.txt`): 0x006B5B80's new self `??1CThemeChannel@CIDrawEnvironmentParams@@QAE@XZ` (strong) collides with the pick-any copy that landed 0x006B6B30 emits. That row left the kit (T3).

| gate | result |
|---|---|
| header policy | 7 staged sources, 0 gained warnings (4 NOTE: new local class names without a shared header) |
| tables | 3 delete, misses 0; multi-target 44 -> 44, none new; self_symbols 3 replaced, 2+-address symbols 1027 -> 1027 |
| 3d orphans | 6 symbols lose their last address; 22,736 landed candidate objects (shared cache); 0 orphans |
| regrade | 7 / 7 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | NEQ 0 gained (NEQ_AMBIG included); debt copies changed 0; 4 owner NEQ copies unchanged from HEAD |
| vtgate2 | 0 objects with a vftable |
| 6b | 0 clashes. 2 HEAD debt, unchanged: 0x006B97E0's pick-any CFaction::SetAsAlliedWithFaction / SetAsEnemyOfFaction v strong 0x006B94E0 / 0x006B9530 (FABLE_RETAIL_CFACTION_SETRELATIONS_INLINE at HEAD; this kit does not touch them). Selection changes 0. New-self check: 3 new selves, 0 definers |
| rename equality | OBJEQ_RENAME PASS 7 / 7 |
| owner link 7b | 7 owner objects: 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 7 moves = EXPECTED_MOVES; no address gains a spelling outside it |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0 gained, 0 booked, 0 stopping.
- Orphan census: 6 symbols, 22,736 candidates, 0 orphans.

**Known gaps, checked by hand:**
- (1) Same-object callee: rows here do define COMDATs (see pk_all). OBJEQ_RENAME shows each object's COMDATs and relocation names identical to HEAD apart from the mapped pair, so no same-object callee changed.
- (2) Row-v-library LNK2005: the owner link shows none.
- (3) Table-delete test: I checked binders and definers with the census (`binders.py`). The old spellings have no definer; 3d agrees.

**LNK2005, kept apart from LNK1169:** 0 and 0 (HEAD 0 and 0). **Multi-target before / after:** 44 / 44.

## Tracker moves (7)
- **split_fixable -> agree_pdb (6):** 0x0045403D, 0x004E15A0, 0x00579C35, 0x006815F0, 0x0129A168, 0x013B8C88.
- **standin -> agree_std (1):** 0x0121AF20, the PlayerModeInfo `_$E1`. Its old binder spelling leaves the tree. respell_batch did not predict this move, so it was added by hand (FINDINGS S1_ALI1-1).

## Rate per kind (route-first; FINDINGS S1_ALI1-3)
| kind | lines (addr) | passed | failed | LEFT (no build) | unopened |
|---|---|---|---|---|---|
| alias | 18 (16) | 4 lines / 4 addresses (0x0045403D, 0x004E15A0, 0x00579C35, 0x006815F0) | 1 (0x006B5B80, 6b; T3) | 13 | 0 |
| data (data_other + data_signature) | 5 (4) | 3 lines / 2 addresses (0x013B8C88, 0x0129A168) | 0 | 2 lines / 1 address (0x007A09B0, header_test_first) | 0 |

The 13 alias lines in LEFT (`LEFT.tsv` has the reasons):
- **vft_coupled, for N1 (ruling Q2):** 0x00512030, 0x007F3DC0, 0x00656ECC, 0x006B5D50. These are vector-deleting-destructor rows whose class would change.
- **self_forced, for N1's forwarder family (ruling Q2):** 0x004379C0, 0x00749C80, 0x00749C90.
- **header_test_first:** 0x004936EC, 0x006A92B0, 0x006AF1A0, 0x00810F90. In each, the target class or parameter has a shared header.
- **identity:** 0x006156E0. The instance arguments differ (naming wave 24).
- **Layout mismatch, T3:** 0x004E6CC6.

## T3
- **Added:** 2 lines.
  - 0x004E6CC6: Ego_r CAreaOfEffectAttackDef's members sit 4 bytes past the copied words; an identity check is needed.
  - 0x006B5B80: strong home v the pick-any copy in 0x006B6B30.
- **Fixed:** none. I grepped T3_PORT_QUEUE.tsv for every row and target address; none has a line.

## S kit
No S kit follows. No COMDAT selection change.

## Landing
    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_ALI1 \
      "land: four S1 stand-in classes take their PDB names in place, and the PlayerModeInfo and CRC32TAB tables their PDB spellings (PLAN3 kit S1_ALI1)" \
      "PLAN3 N3 route-first alias + data kit: CDragonActionNapalmDef / CFishingRodDef operator=, the COpinionTransientOffset ctor, the SExpSpendUndo copy ctor call, CPlayer::PlayerModeInfo (private static const) and CRC32TAB. OBJEQ_RENAME 7/7; 7 tracker moves (6 split_fixable -> agree_pdb, 0x0121AF20 standin -> agree_std); 3 table deletes; 2 T3 lines (0x004E6CC6, 0x006B5B80)."
