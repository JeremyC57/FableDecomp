# Plan 3 kit S1_SIG4: twenty-three S1 rows take their PDB signatures in place, five Alloc factories among them

Staged and gated by N3 (S1 sweep, round 3). Nothing is landed. This is the route-first **signature** batch over the 72 signature lines round 2 left unopened (S1_02..S1_46, below 0x00840000). It was built with `naming_batch/respell_batch.py` (prep / build) and gated by the shared kit gate.

- **23 landed rows change**, all below 0x00840000. No header or test changes.
- **Tables:** 17 `reloc_bindings.tsv` lines: 8 deletes, 8 adds, 1 rewitness. `self_symbols.tsv`: 14 replaced and 1 added.
- **21 tracker moves** (`EXPECTED_MOVES.tsv` = the tracker).
- **Scope:**
  - No K04-K07, identity-screen, excl10 or two-homes owner. 0x004D7DE2, a target here, is an owner row of a K06 line, but this kit's line is its Alloc binder 0x004DAF4B. Neither the target nor the owner is a K06 address, so it stays in scope by the scope rule's reading.
  - No STLport, GetDef or vft_coupled line.
  - No rename map holds a `??_7` / `??_R` / `??_G` / `??_E` symbol, and vtgate2's verdicts are unchanged.
- **Pending kits:** none of these rows is in a pending kit (FILES / OWNERS / rows of every unlanded kit at origin grepped; S1_ECS, N4_FIX1 and N1_RS included).
- **Includer grep** (the new EXTRA_RULES line): a case-insensitive grep of rebuild/src, rebuild/tests and rebuild/include for an `#include` of each of the 23 row files found no includer. No row is made thin, renamed or deleted.
- **Gate:** run 3 on origin/FullDecomp (`logs/GATED_AT.txt`) ends with `KIT_S1_SIG4_GATES_PASS` (`logs/land_check.log`).

## Changes (each proven by OBJEQ_RENAME against HEAD, except 0x004EB1A8 by LEAFEQ; Ego_r + FableWin for every name)
| row | binding / self | change |
|---|---|---|
| 0x004D8264, 0x004D8942, 0x004D3422, 0x004DAF4B, 0x004DB124 | binders of 0x004D3AF4 / 0x004D4EEF / 0x00732780 / 0x004D7DE2 / 0x004D8B3C, `??0CTCCameraPointTrack` / `CTCCombatLeader` / `CTCClock` / `CTCCreatedEntity` / `CTCTavernTankard` `@@QAE@AAVCThing@@@Z` | the Alloc factory's local ctor takes `CThing&` (the registered constructors, as S1_SIG2's four factories); the factory's own stand-in self is unchanged |
| 0x00438CB0 | self `?DrawInventory@CPlayerGui@@QAEXABVCEnginePrimitivePrepareInfo@@@Z` | `const CEnginePrimitivePrepareInfo&` (forward declared); the component's slot-11 virtual takes the same |
| 0x00455F3C | binder of 0x009BBCC0, `?TransferSubComponentLoadText@CPersistContext@@IAEXPBDAAVCPersistContext_TransferableSubComponentGenericType@@@Z` | protected; the item is passed as its generic-type view (forward declared) |
| 0x0046AA91 | binder of 0x0046AAF0, `?TransferBinaryOut@?$CPersistTraits@VCSoundBankEntry@@@@QAEXAAVCDataOutputStream@@ABVCSoundBankEntry@@@Z` | non-const, `CDataOutputStream&`, `const T&` |
| 0x00488B20 | self `?LocateCharacterStartHolySite@CPlayer@@ABE_NPAPBVCThingHolySite@@@Z` | private const; `const CThingHolySite**` (forward declared). The body writes RespawnPos, so the local model marks it `mutable` (the PDB's const; see the build note) |
| 0x0048DBA6 | self `?SetVWindowsForDeprecatedDrawInterface@CSubtitleRenderer@@QAEXABVC2DBoxF@@0@Z` | the local VWindow stand-in becomes the shared `engine/C2DBoxF.h` (4 floats); references |
| 0x004EB1A8 | binder of 0x004EB1D9, `?TransferBinaryOut@CExplosionRing@@QAEXAAVCDataOutputStream@@@Z` | non-const, `CDataOutputStream&`; the inline traits forwarder takes a non-const pointer. LEAFEQ on the graded leaf |
| 0x0051EBD0 | self `?RenderUpdateThings@CThingManager@@QAEXPBVCInterpolationInfo@@@Z` | `const CInterpolationInfo*` (forward declared); the two render-update virtuals take the same |
| 0x00530260 | self `?Draw@CComponent@NUISystem@@UAEXAAVCIEngine@@PAVCEnginePrimitiveHandle@@JPAJPAV12@@Z` | CIEngine / CEnginePrimitiveHandle forward declared as global classes (they were structs inside NUISystem) |
| 0x005EE288 | self `?GetMenuEntryFromCategory@CTCInventoryAbilities@@QAEPAVCComponent@NUISystem@@W4EUISpellCategory@1@PAV23@@Z` | non-const; the local CComponent model moves into namespace NUISystem; the enum is nested in the class |
| 0x00654392, 0x006543AF, 0x006543FF | selves `??0CCrimeStatBar` / `CMultiStatBar` / `CAutoPickupBar` `@NPlayerGui@@QAE@ABVCPlayerGuiDef@@@Z` | `const CPlayerGuiDef&`. The base call keeps its landed `CStatBase(CStatBarInfo*)` binding at 0x0065431D, so the def is passed as that pointer (see the note) |
| 0x006778A0 | self `?TransferBinaryIn@?$CPersistTraits@VCReactionFrequencyTraitsArray@@@@QAEXAAVCMemoryDataInputStream@@AAVCReactionFrequencyTraitsArray@@@Z` | references; the body reads the stream through its CDataInputStream view |
| 0x006B8550 | self `?RadialBlurFadeTo@CEnvironmentSpellEffectInterpolator@@QAEPAXMW4ScreenEffectPriority@NScreenEffect@@ABVC3DVector@@M1MMM@Z` | the row's own parameter takes `NScreenEffect::ScreenEffectPriority` (MS forward enum). The call to the 0x006B84E0 overload keeps its landed spelling through a cast, because that overload's identity is its own question |
| 0x006DB0F0 | self `?TransferBinaryOut@?$CPersistTraits@VCHeroStatIncreaseData@@@@QAEXAAVCDataOutputStream@@ABVCHeroStatIncreaseData@@@Z` | non-const, `CDataOutputStream&`; the writes go through the row's methods view |
| 0x0074A260 | self `?GetUndeadGenerationPoint@CTCCreatureGenerator@@IAE_NABVCThingCreatureBase@@AAVC3DVector@@@Z` | protected, references; the creature is read through its CThing view |
| 0x007E5FF0 | binder of 0x006E3B10, `?PlaySpeech@CTCTalk@@QAE?AW4ESpeechPlaybackResult@1@KW4EDialogueLayer@NSpeechGainManager@@_N1@Z` | enum return nested in CTCTalk (MS forward enum); EDialogueLayer in namespace NSpeechGainManager |
| 0x008110A0 | self `??0CEventHitThing@NEntityEvents@@QAE@ABVCThing@@AAV2@_N22PBV2@22@Z` | `const CThing&`, `CThing&`, `const CThing*` |

Each row carries a `// Naming (N3 S1_SIG4)` comment with its evidence.

**Notes:**
- The three stat bars and 0x006B8550 keep one landed callee binding that is not the PDB's. Their selves are now right, but the callee (0x0065431D's CStatBase constructor, 0x006B84E0's RadialBlurFadeTo overload) needs its own identity call first. 0x0064CC11 (CStatBase) already holds a T3 line from S1_SIG2 for the same family.
- No tracker move for 0x006B8550 or 0x006E3B10:
  - 0x006B8550 is still bound by 0x006B8730 under a stand-in spelling.
  - 0x006E3B10's old spelling is still referenced by the landed row 0x01229DE0. respell_batch rewitnessed the table line to it instead of deleting it (`DEFINER_KEPT.tsv`).

## Build note
- 0x00488B20 did not compile in build 1, because of an edit typo: CThingHolySite was not forward declared, and the const member writes RespawnPos. It took a second compile after the fix. That is a compile error, not a measured respell failure, but it is reported against the one-build-round budget.
- Gate run 1 stopped at 6b on 0x0043FA20 (below). That row was dropped and the kit rebuilt without it.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| header policy | 24 staged sources / tests, 0 gained warnings (2 NOTE: declarations added to HEAD-debt local models) |
| tables | 17 lines (8 delete, 8 add, 1 rewitness), misses 0; multi-target 44 -> 44, none new; self_symbols 13 replaced + 1 added, 2+-address symbols 1027 -> 1027 |
| 3d orphans | 21 symbols lose their last address; 27,206 landed candidate objects; 0 orphans |
| regrade | 23 / 23 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | NEQ 0 gained (NEQ_AMBIG included); debt copies changed 0; 2 owner NEQ copies unchanged from HEAD |
| no-home copies | 0 stopping; 1 listed, unbooked and unreached: 0x004EB1A8's inline traits forwarder `?TransferBinaryOut@?$CPersistTraits@VCExplosionRing@@@@QBEXAAUCDataOutputStreamWriter@@PAVCExplosionRing@@@Z`, renamed by its non-const pointer parameter. No reached copy changes, so the optimisation-mode interim rule does not apply |
| vtgate2 | 5 objects with a vftable, 5 OK; no VT_ACCEPT |
| 6b | 0 clashes, 0 HEAD debt, selection changes 0. New-self check: 14 new selves, 1,275 candidate objects read (967 compiled), 0 define them |
| 6b blind-spot check (coordinator interim rule, partial) | none of the 14 new selves is defined (`D`) by any `$S/orphan_cache` object, kit owners included. The cache covers about 62 % of rows |
| 7c / 7d | OBJEQ_RENAME PASS 22 / 22; LEAFEQ PASS 1 / 1 (0x004EB1A8) |
| owner link 7b | 23 owner objects: 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 21 moves = EXPECTED_MOVES; no address gains a spelling outside it; T3 lines added 2 |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0 stopping, 1 listed (unreached), 0 booked.
- Orphan census: 21 symbols, 27,206 candidates, 0 orphans.

**LNK2005, kept apart from LNK1169:** 0 and 0 (HEAD 0 and 0). **Multi-target before / after:** 44 / 44.

**Run 1** (`logs/land_check_run1.log`): step 6b, S2_CST-2. 0x0043FA20's new self `??0CEnginePrimitive2DSprite@@QAE@_KABVC2DVector@@W4EEngine2DLayer@@AAVCTexture@@W4EEnginePrimitiveBlendMode@@W4EEngineInterpolationSet@@MMEEEEK11@Z` (strong) has a pick-any copy in landed 0x00439070. Dropped, with a T3_ADD line.

**Run 2** was killed by my own wrapper timeout during 6b (no verdict); run 3 is the gated run.

## Tracker moves (21, all split_fixable -> agree_pdb)
0x00438CB0, 0x0046AAF0, 0x00488B20, 0x0048DBA6, 0x004D3AF4, 0x004D4EEF, 0x004D7DE2, 0x004D8B3C, 0x004EB1D9, 0x0051EBD0, 0x00530260, 0x005EE288, 0x00654392, 0x006543AF, 0x006543FF, 0x006778A0, 0x006DB0F0, 0x00732780, 0x0074A260, 0x008110A0, 0x009BBCC0.

## Rate per kind (signature, S1 pool at the tip; the reason for every LEFT line is in `LEFT.tsv`)
| | lines |
|---|---|
| signature pool (round 2) | 94 lines (87 addresses) |
| passed before (S1_SIG1..3) | 16 |
| failed before (T3) | 4 |
| EnterCrowdState | 2 lines in the pool; 5 owner lines in S1_ECS, all passed |
| opened this round | 39 |
| passed here | 23 |
| failed here (one round, T3_ADD) | 2: 0x0056E5DE (OBJEQ_RENAME), 0x0043FA20 (6b) |
| LEFT here without a build (read, not cheap; reasons in LEFT.tsv) | 14 |
| LEFT, round 2's reading (not re-read, as briefed) | 17 lines: the BestForTargeting2 family (0x007F9E70, 0x007F9F00 and 6 std binders), 0x00798DD0, 0x00640320, 0x0069AC90, 0x00760870, 0x00813C50, 0x0057BB8D, 0x00704790, 0x0046944C, 0x005EB080 |
| LEFT, the CThingSearchToolsMethods -> CThingSearchTools family (N4_FIX1 ports G03 onto the header; coordinator first) | 14 |
| unopened | 0 |

The 14 read-and-left lines group as follows:
- 6b / 3d by prediction, because landed copies already define the PDB spelling: 0x0042DAE0, 0x00477964, 0x006C7F30, 0x00789238.
- header port or header_test_first: 0x004C74B0, 0x0070A3E0, 0x0073ACC0, 0x00798D90, 0x007C8660, 0x00829D90.
- callee entanglement or a class model: 0x004387F0, 0x0070E6A0, 0x008168B0.
- vft_coupled for N1: 0x004549B2.

## T3
- **Added** (`T3_ADD.tsv`): 2 lines, 0x0056E5DE and 0x0043FA20.
- **Fixed:** none. I grepped T3_PORT_QUEUE.tsv for every row and target address; none has a line.

**FINDINGS (measured, for the coordinator to log):**
- 0x0056E5DE: the void thiscall spelling compiles to 16 B (`8B81BC010000 48 7806 8981BC010000 C3`). Retail is 14 B (`8D81BC010000 8B08 49 7802 8908 C3`): the counter address stays live in eax, so the original reaches it through a reference-returning accessor or an indexed member.
- 0x0043FA20: landed 0x00439070 emits the PDB constructor pick-any (the 0x0057A43E shape).

## S kit
No S kit follows. No COMDAT selection change.

## Landing
    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_SIG4 \
      "land: twenty-three S1 rows take their PDB signatures in place, five Alloc factories among them (PLAN3 kit S1_SIG4)" \
      "S1 route-first signature kit (N3 round 3): five Alloc factories bind their registered CThing& constructors; 18 rows take their Ego_r + FableWin signatures in place (references for pointers, nested and namespaced enums, non-const persist traits, NUISystem / global class scopes, C2DBoxF through its shared header). OBJEQ_RENAME 22 + LEAFEQ 1; 17 table lines; 21 tracker moves (split_fixable -> agree_pdb); 2 T3 lines (0x0056E5DE, 0x0043FA20)."
