# Plan 3 kit S1_SIG1: nineteen S1 binder and self rows take PDB signatures (pointer -> reference, long / int -> enum)

Staged and gated; nothing landed. This is the first route-first S1 kit (N3; coordinator go-ahead after the S1_01 pilot, which follows the
"Route-first for the S2 ranges" ruling). It takes the cheap-shape **signature** lines of the respell_existing_model pool across
S1_02..S1_46. Built with `naming_batch/respell_batch.py` (prep / build) and gated by the shared kit gate (stub `land_check.sh`).
- **19 landed rows change**, all below 0x00840000, plus 1 test (0x005EDFF7's linked test declares the enum parameter). No header changes.
- **Tables:** 9 `reloc_bindings.tsv` lines (7 delete, 2 add) and 8 `self_symbols.tsv` lines.
- **15 tracker moves**, all split_fixable -> agree_pdb (`EXPECTED_MOVES.tsv`; the build's tracker check matched 16 before 0x0064CC11 left the kit at 6b).
- No row at or above 0x00840000; no K04-K07, `N1_*`, identity-screen, excl10 or two-homes address; no STLport or GetDef line.
- No other pending kit names these rows.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`). The run ends with `KIT_S1_SIG1_GATES_PASS` (`logs/land_check.log`).

## Route-first triage (no builds; FINDINGS S1_SIG1-1)
- S1_02..S1_46 hold **396 in-scope respell_existing_model addresses** (S1_01's scope rules).
- 31 are already closed at the tip.
- 98 are dropped because their target or owner row already has a T3_PORT_QUEUE line.
- **267 are open.** By kind: signature 100, other 48, std_key_letters 35, letters_virtual 30, classmove 25, alias 16,
  respell_onto_registered 9, data_other 3, data_signature 1.
- Of the 100 signature addresses, 23 lines have a cheap shape; this kit takes 21 of them. The other 91 lines change a class or access
  together with the types (S1_SIG1-2).

## Rate: signature kind
| outcome | addresses |
|---|---|
| passed | 15 |
| failed (one build round) | 2: 0x0042E3CE (objeq, bool return), 0x0064CC11 (6b: landed 0x0065431D defines the PDB constructor strongly) |
| unopened in the signature pool | 83, including the two cheap lines left for the next kit: 0x00477964 (a donor-quarantine operator= model) and 0x007C8660 (its enum is nested in CTCSpecialAbilities, which the row does not model) |

## Changes (each proven by OBJEQ_RENAME against HEAD; every target is in Ego_r + FableWin)
| row(s) | target | change |
|---|---|---|
| 0x004C97B0 (binder) | 0x0051DF80 `?AddToRenderList@CThingManager@@QAEXAAVCThing@@@Z` | `AddToRenderList(CThing&)`, called with `*this` |
| 0x004DC821 (binder) | 0x004DB0CA `??0CTCInterestingToVillagers@@QAE@AAVCThing@@@Z` | constructor takes `CThing&`, `new ...(*owner)` |
| 0x0057C2E6 (binder) | 0x006C9FA0 `?GiveTutorialForCategory@CTCHero@@QAE_NW4ETutorialCategory@@_N@Z` | MS forward enum, `(ETutorialCategory)0x19` |
| 0x005BF654 (binder) | 0x005BF5A4 `?AddItem@CCategory@NInventory@@QAE_NAAVCThing@@_NJ@Z` | `AddItem(CThing&, bool, long)`, called with `item` |
| 0x006BABD0 (binder) | 0x006BA8B0 `CPersistTraits<CFaction>::TransferBinaryIn(CMemoryDataInputStream&, CFaction&)` | called with `*PLoadStream, value` |
| 0x006C9A10 (binder) | 0x006C8780 `CPersistTraits<CIntelligentPointer<CThing> >::TransferBinaryIn(CMemoryDataInputStream&, ...)` | called with `*PLoadStream` |
| 0x00780C80, 0x00784500, 0x007846B0, 0x007849C0, 0x00784BD0 (binders) | 0x007008C0 `?ClearOpinionSource@COpinionReactionManager@@QAEXAAVCThing@@_N@Z` | `ClearOpinionSource(CThing&, bool)`; all five binders of the old spelling move |
| 0x0049166E (self) | `??0CSubtitleRenderer@@QAE@ABVCGraphicDataBank@@@Z` | `const CGraphicDataBank&`, the member set through `const_cast` (S1_SIG1-3) |
| 0x0056EF6F (self) | `?UpdateExperienceSpendPool@CTCInventoryExperience@@QAEXW4EHeroExperienceStatCategory@@J@Z` | MS forward enum parameter |
| 0x005EDFF7 (self) | `?GetAbilityMoralityCostFactor@CTCInventoryAbilities@@QAEMW4EHeroAbility@@@Z` | MS forward enum parameter; its linked test declares the same (gate run 2 stopped on the test link with the old `int`) |
| 0x006A8240 (self) | `??RCThingFilter_NoiseCanBeHeardFromPosition@@QBE_NABVCThing@@@Z` | `operator()(const CThing&) const` |
| 0x006FEAE0 (self) | `?LogDeedReactionPlayingSpeech@COpinionReactionManager@@QAEXW4EOpinionDeedType@@_N@Z` | MS forward enum parameter |
| 0x007004B0 (self) | `??0COpinionReactionManager@@QAE@ABVCWorld@@@Z` | `const CWorld&`, `World(const_cast<CWorld*>(&world))` |
| 0x0072AC90 (self) | `?ToggleUsingAbility@CTCSpecialAbilities@@QAE_NW4EHeroAbility@@@Z` | MS forward enum parameter |
| 0x0082BA00 (self) | `?InitialiseOnRegionLoad@CMiniMapDisplay@@QAEXABVCRegion@@@Z` | `const CRegion&`; the callee and the PRegion store take `const_cast<CRegion*>(&region)`. The empty `// Flags:` line HEAD carried is removed: it stopped gate run 1 at the flags step |

The row models are the rows' own (HDR_AS_HEAD for all 19: their row-local models are HEAD debt, unchanged in kind). No new local model of a
class with a header. The enum parameters use MS forward enums, as engine/CMouse.h does.

## Gates (`logs/land_check.log`, run 4)
Earlier runs stopped as follows:
- run 1: the flags step, on the empty `// Flags:` line;
- run 2: the regrade, at 0x005EDFF7's test link;
- run 3: 6b, on 0x0064CC11 (`logs/land_check_run3_6b.txt`).

| gate | result |
|---|---|
| header policy | 20 staged sources / tests, 0 gained warnings |
| tables | 7 delete, 2 add, misses 0; multi-target symbols 44 -> 44, none new; self_symbols 8 replaced |
| 3d orphans | 15 symbols lose their last address; 23,223 landed candidate objects (the shared cache); 0 orphans |
| regrade | 19 / 19 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | NEQ 0 gained (NEQ_AMBIG included); debt copies changed 0; 5 owner NEQ copies unchanged from HEAD |
| vtgate2 | 6 objects with a vftable, 6 OK, no VT_ACCEPT |
| 6b | 0 clashes; 1 HEAD debt, unchanged (see below); selection changes 0; new-self check: 8 new selves, 157 candidate objects (13 compiled), none defines a self |
| rename equality | OBJEQ_RENAME PASS 19 / 19 |
| owner link 7b | 19 owner objects: rc 0, 0 LNK2005 and 0 LNK1169 (HEAD 0 / 0) |
| tracker | 15 moves = EXPECTED_MOVES; no address gains a spelling outside it |

The 6b HEAD debt: 0x005BF654's object defines `??$GetSubDef@VCHeroTitleDef@@@CDefClassBase@@...` strongly, against 0x005B1E5A. It is unchanged from
HEAD and is a GetSubDef family item (N2's); this kit does not change that copy.

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0 listed, 0 booked, 0 stopping.
- Orphan census: 15 symbols, 23,223 candidates, 0 orphans.

**LNK2005, kept apart from LNK1169:** 0 and 0 (HEAD 0 and 0).

**Multi-target before / after:** 44 / 44.

## Tracker moves (15, all split_fixable -> agree_pdb)
0x0049166E, 0x004DB0CA, 0x0051DF80, 0x0056EF6F, 0x005BF5A4, 0x005EDFF7, 0x006A8240, 0x006BA8B0, 0x006C8780, 0x006C9FA0,
0x006FEAE0, 0x007004B0, 0x007008C0, 0x0072AC90, 0x0082BA00.

## T3
- **Added:** 2 lines. 0x0042E3CE: `?InstallationComplete@@YI_NXZ` spelt bool compiles to different bytes than the int-shaped retail body. 0x0064CC11: landed 0x0065431D defines the PDB constructor strongly, so its copy goes first.
- **Fixed:** none. The pool dropped every address that has a T3 line. I grepped T3_PORT_QUEUE.tsv for every row and target.

## S kit
No S kit follows. No COMDAT selection changes.

## Copies
No GetDef / GetSubDef copy changes.

## Landing
    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_SIG1 \
      "land: nineteen S1 rows take their PDB signatures in place, references for pointers and enums for longs (PLAN3 kit S1_SIG1)" \
      "PLAN3 N3 route-first signature kit 1: objeq_rename 19 / 19, 15 tracker moves, 7 table deletes + 2 adds; 2 T3 lines (0x0042E3CE, 0x0064CC11)."
