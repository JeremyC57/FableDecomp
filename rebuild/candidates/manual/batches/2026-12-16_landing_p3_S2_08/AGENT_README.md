# Plan 3 kit S2_08: first N2 row-range batch (S2_08 + S2_09 owner rows): two scorpion counted-pointer constructors, the two CastAssassinRush constructors, and the CModeConversation unit's enum / GetAnimGroupName spellings

Staged and gated; nothing landed. N2 round 14, the first range batch under the owner-approved efficiency order (PLAN3 S2_08..S2_46 with
respell_batch; one ruling and one build round per row). The kit takes the open lines of `kits/S2_08.tsv` and `kits/S2_09.tsv` (owner rows
0x008C0620..0x008DA2E0) that close in that round. Built with `naming_batch/respell_batch.py` (prep, then `build --hand HAND --headers`), gated
by the shared kit gate (stub `land_check.sh`).
- 7 landed rows change, all at or above 0x00840000, plus one shared header (engine/CConversationAttitude.h, a guarded opt-in). No test changes.
- `reloc_bindings.tsv`: 4 deletes, 3 adds. `self_symbols.tsv`: 3 added, 2 replaced.
- Catalog: 2 Module edits (the scorpion pointers gain `NCreatureMode::`), with 2 MANIFEST_RELABEL lines (name `CCountedPointer(T*)` -> `CCountedPointer`)
  and 4 LABELS lines (the two constructors and the two deleters 0x008C57E0 / 0x008C57F0, which have no rows).
- No excl10 address, no CENSUS_LINK/TWO_HOMES_TRIAGE.tsv address. No other pending kit's FILES.tsv names these rows or engine/CConversationAttitude.h.
  The staged header has no `__asm` text.
- Gated on origin/FullDecomp 7ca6b0b89b (`logs/GATED_AT.txt`). The run ends with `KIT_S2_08_GATES_PASS` (`logs/land_check.log`).

## The changes (spellings, evidence)
| row | was | now | evidence |
|---|---|---|---|
| self 0x008C58F0 | stand-in `??0CCountedPointer_008c57e0@@QAE@PAX@Z`, local count block | `??0?$CCountedPointer@VCModeScorpionKingTailPlunge@NCreatureMode@@@@QAE@PAV...@Z`: engine/CCountedPointer.h's (T*) constructor, explicitly instantiated (T declared; DELETEDATA_DECL_ONLY), pick-any | **one PDB**: FableWin.pdb `Debug\combat_action_scorpion.obj` proc 78; 0x008C48A0 already binds it |
| self 0x008C5980 | `??0CCountedPointer_008c57f0@@QAE@PAX@Z` | `??0?$CCountedPointer@VCModeScorpionKingVulnerable@NCreatureMode@@@@...` (same form) | **one PDB**: FableWin proc 81; 0x008C4990 binds it |
| the deleters 0x008C57E0 / 0x008C57F0 (no rows; bound by the two constructors) | `?Destroy_008c57e0@@YIXPAX@Z` / `?Destroy_008c57f0@@YIXPAX@Z` | `?DeleteData@?$CCountedPointer@VCModeScorpionKingTailPlunge@NCreatureMode@@@@SIXPAX@Z` / `...Vulnerable...` | **one PDB**: FableWin procs 84 / 85, same object; each is the deleter its constructor stores |
| self 0x008CE040 | `(CThingCreatureBase*, CThing*, bool, long, CCountedPointer_CCreatureActionBase)` with a local counted-pointer stand-in | `??0CCreatureAction_CastAssassinRush@@QAE@AAVCThingCreatureBase@@AAVCThing@@_NJV?$CCountedPointer@VCCreatureActionBase@@@@@Z`: references, and the shared CCountedPointer<CCreatureActionBase> by value | Ego_r + FableWin; 0x0072CAA0 binds it |
| self 0x008CE100 | `(CThingCreatureBase*, long, CCountedPointer_CCreatureActionBase)` | `...@AAVCThingCreatureBase@@JV?$CCountedPointer@VCCreatureActionBase@@@@@Z` | Ego_r + FableWin; 0x0072CAA0 binds it |
| self 0x008D92C0 | `??0CModeConversation@NCreatureMode@@QAE@PAVCThing@@J@Z` | `...@AAVCThing@@W4EConversationAttitude@@@Z` | Ego_r + FableWin; 0x00717710 binds it |
| binders 0x008D9220 / 0x008D92C0 / 0x008D9350 of 0x004CD9C0 | free `?GetAnimGroupName@@YIABVCCharString@@J@Z` | `?GetAnimGroupName@CConversationAttitude@@SIABVCCharString@@W4EConversationAttitude@@@Z` via engine/CConversationAttitude.h (opt-in FABLE_RETAIL_CCONVERSATIONATTITUDE_GETANIMGROUPNAME) | Ego_r + FableWin (the 0x004CD9C0 self) |
| the same three, binding 0x006E3180 | `?GetAttitude@CTCTalk@@QBEJXZ` | `?GetAttitude@CTCTalk@@QBE?AW4EConversationAttitude@@XZ` | Ego_r + FableWin; 0x00717710 binds it |

EConversationAttitude is now the MS forward enum (int-sized) in the three conversation rows (was `typedef long`). The CastAssassinRush rows keep the
base-constructor calls' HEAD spelling (`&owner`, `&target`).

## Copies (`logs/COMDAT_CMP.txt`, comdat_cmp)
- The two scorpion constructor homes move NODUPLICATES -> pick-any. Their one other landed emitter each (0x008C48A0 / 0x008C4990, in OWNER_DEFINERS)
  emits a copy IDENTICAL to the new home. 6b's new-self check: 2 identical pick-any copies, 0 debt.
- 0x008CE040 / 0x008CE100 now emit `??1?$CCountedPointer@VCCreatureActionBase@@@@QAE@XZ`, IDENTICAL to its home 0x0048C5C0 (pk_all EQ), and the
  unreached no-home copy constructor `??0?$CCountedPointer@VCCreatureActionBase@@@@QAE@ABV0@@Z` (listed).
- The scorpion rows emit the unreached no-home `??0CCPPointerInfo@@QAE@KP6IXPAX@Z0@Z` (listed).
- The conversation rows gain no COMDAT. No non-identical copy is gained. No GetDef / GetSubDef copy changes.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 8 staged files, 0 gained warnings (5 rows with HEAD warnings in HDR_AS_HEAD) |
| tables | 4 deletes + 3 adds, misses 0; multi-target symbols 44 -> 44 |
| 3c (self_multi) | self_symbols at 2+ addresses: HEAD 1028, kit 1028; 5 respelt selves |
| 3d (orphan census) | 6 symbols lose their last address (2 stand-in selves, 2 Destroy stand-ins, the free GetAnimGroupName, GetAttitude `QBEJ`); 9 candidate objects; 0 define or reference them. The other 3 old selves (CastAssassinRush x2, CModeConversation) have no table line; checked by hand: no reloc_bindings line and no landed binder |
| 3b (residual binders) | 0 |
| regrade | 7 / 7 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| 4b (header includers) | 4 includers of engine/CConversationAttitude.h, 3 differ, all kit rows |
| pk_all | EQ 11, NOADDR 35, 0 NEQ gained (NEQ_AMBIG included); debt copies changed 0 |
| no-home copies | 0 stopping, 4 listed (above; NOHOME_gained.txt), 0 booked |
| vtgate2 | 4 objects with a vftable, 4 OK |
| 6b | 0 clashes, 0 HEAD debt; new-self check: 5 new selves, 2 identical pick-any copies, 0 debt |
| rename equality | OBJEQ_RENAME PASS 0x008D9220 / 0x008D92C0 / 0x008D9350; LEAFEQ PASS 0x008C58F0 / 0x008C5980 (78 B) / 0x008CE040 (179 B) / 0x008CE100 (165 B) |
| owner link (7b) | HEAD 0 LNK2005 / 0 LNK1169; kit 0 / 0, rc=0; 0 gained |
| tracker | 8 moves = EXPECTED_MOVES; 0 addresses gain a spelling outside it |
| 8b | 1 T3 line added |

Tracker moves (8): 0x004CD9C0 split_fixable -> agree_pdb; 0x008C57E0 and 0x008C57F0 standin -> agree_pdb (one PDB); 0x008C58F0 and 0x008C5980
split_fixable -> agree_pdb (one PDB); 0x008CE040, 0x008CE100, 0x008D92C0 split_fixable -> agree_pdb. 0x006E3180 stays split_fixable: its self is in
N1's range and still `QAEJXZ`; its binders here now take the PDB spelling.

Multi-target before/after: 0x004CD9C0 2 -> 1, 0x006E3180 3 -> 2, 0x008C58F0 / 0x008C5980 / 0x008CE040 / 0x008CE100 / 0x008D92C0 2 -> 1 each.
LNK2005 0 -> 0, apart from LNK1169 0 -> 0.

## N1_TOOLS3 lines
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 4 listed (2 x `??0CCPPointerInfo`, 2 x the CCountedPointer<CCreatureActionBase> copy constructor, all unreached), 0 booked.
- Orphan census: 6 symbols, 9 candidate objects, 0 definers or referrers; 3 old selves checked by hand (0).

## T3
- Fixes nf294 (0x004CD9C0): every binder of the free spelling is respelt, so the line can be struck after landing.
- Partly fixes nf310 (0x006E3180): the three binders 0x008D9220 / 0x008D92C0 / 0x008D9350 now spell the enum and GetAnimGroupName (and 0x008D92C0's
  own leaf); the self 0x006E3180 (non-const, `long`) is left. The coordinator rewords it to the self.
- Adds 1 (T3_ADD.tsv): 0x008EFA00 AddNewCoin, which grades DIFFER 256 v 250 with the C3DVector parameter (one build round, reverted).
- Lines from these two ranges not in this kit (FINDINGS.tsv): the GetSubDef binders with same-TU stand-in bodies (0x008C79B0 / 0x008CBFF0, my
  family, S2_08-2), the CThingCreatureBase& second-parameter selves that need the header port (S2_08-3), and the remaining header_test_first,
  E2 Clone, dtor-stand-in and P_self lines, not attempted this round.

No S kit follows: no NODUPLICATES home stays behind (both constructor homes become pick-any with identical copies), and no GetDef / GetSubDef copy changes.

## Landing
Independent of the other pending kits.

    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S2_08 \
      "land: the S2_08 / S2_09 range batch: two scorpion counted-pointer constructors and their deleters, both CastAssassinRush constructors, and the CModeConversation unit's EConversationAttitude / GetAnimGroupName spellings take their PDB names (PLAN3 kit S2_08)" \
      "PLAN3 N2 S2_08: objeq_rename 3 + LEAFEQ 4, 0 LNK2005, 8 tracker moves, 4 table deletes + 3 adds, 1 header opt-in, 2 catalog Module edits; 1 T3 add."
