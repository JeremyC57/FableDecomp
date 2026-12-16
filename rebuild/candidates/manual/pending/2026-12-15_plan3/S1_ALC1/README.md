# Plan 3 kit S1_ALC1: eight factory stand-ins become their classes' static Alloc, and two Clone virtuals take their PDB spellings under an improvement-only VT_ACCEPT

Staged and gated by N3 (S1 sweep, round 3). Nothing is landed. Two route-first groups, both in-place local-model edits, as the coordinator approved:
- the "other (a)" Alloc self lines whose PDB class has no namespace;
- the two letters_virtual Clone rows that emit their class's vftable, under the coordinator's improvement-only VT_ACCEPT ruling (N4_FIX1 0x00AC56F0 precedent).

Built with `naming_batch/respell_batch.py` (prep / build) and gated by the shared kit gate.

- **10 landed rows change**, all below 0x00840000. No header, test or catalog change.
- **Shared headers:** none staged. No class here has an `engine/<Class>.h`: CDefClassBase / CTCBase / CThing are only forward declared.
- **Tables:** `reloc_bindings.tsv` gets 2 adds; `self_symbols.tsv` gets 10 replaced lines.
- **10 tracker moves** (`EXPECTED_MOVES.tsv` = the tracker).
- **Scope:**
  - No identity-screen, excl10, K04-K07 or two-homes entry; no pending kit names these rows; no T3 line.
  - No rename-map line holds a `??_7` / `??_R` / `??_G` / `??_E` symbol.
- **Includer grep:** no landed source or test includes any of the ten files. include_gate.py (step 1, N4_TOOLS2) reads 10 changed paths and 0 includer lines, so no row has includers to regrade. No row is made thin, renamed or deleted.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`). The last line of `logs/land_check.log` is `KIT_S1_ALC1_GATES_PASS`.

## Alloc selves (Ego_r + FableWin; OBJEQ_RENAME, 1 map line each)
Each landed factory was a free stand-in (`?X_Alloc@@...`). It becomes the class's static member, with the PDB's base-typed return. The new object is returned as that base, which starts the object (offset 0, no adjustment), so the bytes are unchanged.

| row | new self | family |
|---|---|---|
| 0x0044FEC7 | `?Alloc@CDragonActionHoverDef@@SIPAVCDefClassBase@@XZ` | CDefClassBase (was `__cdecl`; no parameters, so the same code) |
| 0x004D885E | `?Alloc@CSummonableCreatureDef@@SIPAVCDefClassBase@@XZ` | CDefClassBase |
| 0x004E31FA | `?Alloc@CMultiStaticMeshDef@@SIPAVCDefClassBase@@XZ` | CDefClassBase |
| 0x004D2A14 | `?Alloc@CTCSimpleAppearanceMorph@@SIPAVCTCBase@@AAVCThing@@@Z` | CTCBase |
| 0x004D3E99 | `?Alloc@CTCDegradableBarrier@@SIPAVCTCBase@@AAVCThing@@@Z` | CTCBase |
| 0x004D5A11 | `?Alloc@CTCTavernGameCardSorting@@SIPAVCTCBase@@AAVCThing@@@Z` | CTCBase |
| 0x004D60A2 | `?Alloc@CTCFineDialogue@@SIPAVCTCBase@@AAVCThing@@@Z` | CTCBase |
| 0x004DF1CC | `?Alloc@CTCSoundAtmosphereVillage@@SIPAVCTCBase@@AAVCThing@@@Z` | CTCBase |

The constructor bindings are unchanged: the owner is passed in the type each landed constructor declaration already takes. Each row carries a `// Naming (N3 S1_ALC1)` comment.

**Alloc count (coordinator check).** The pool's "other" Alloc lines are 18: CTCBase 11, CDefClassBase 3, CModeBase@CTCCreatureModeManager 4. An earlier message of mine said 12 + 3 + 4 = 19; the CTCBase count was wrong by one. Of the 18:
- 8 are here.
- 0x004D8264 waits for S1_SIG4, which stages that row.
- 9 have a namespaced PDB class: NThingShot x4 (0x004D5414, 0x004D8D9C, 0x004D8E14, 0x004DEB83), NGraphicAppearance (0x004D5E44), NCreatureMode x4 (0x0073A0A0, 0x0073A290, 0x0073A540, 0x00742A80). Their constructor bindings spell the class without the namespace, so moving the class moves the constructor binding too. They go to the nesting kit's per-type prep.

## Clone virtuals (Ego_r + FableWin; OBJEQ_RENAME, 1 map line each)
| row | new self | change |
|---|---|---|
| 0x004AB210 | `?Clone@CGameNavigatorManagerExternalInterface@@UBEPAVCNavigatorManagerExternalInterface@@XZ` | the virtual's base-typed return (CNavigatorManagerExternalInterface forward declared); the copy is handed back as its base view |
| 0x0073EA70 | `?Clone@CAnimFilterOf2Groups@@UBEPAVCAnimFilterBase@@XZ` | const, with the base-typed return |

**VT_ACCEPT** (`VT_ACCEPT.tsv`, `logs/vt_<addr>.expected`; `logs/vt_<addr>.head` is the HEAD object's verdict with the kit's tables applied). Each row emits its class's vftable. The verdict change is a removal only: the one BAD line for the slot this kit respells goes away, its "want" is the PDB spelling above, and every other line is identical to HEAD's.
- 0x004AB210, `??_7CGameNavigatorManagerExternalInterface@@6B@` (0x01238C58): removed `2 BAD 004ab210 ?Clone@CGameNavigatorManagerExternalInterface@@UBEPAV1@XZ want ?Clone@CGameNavigatorManagerExternalInterface@@UBEPAVCNavigatorManagerExternalInterface@@XZ`. Slots 0 (`??_E` bytes NOTE) and 1 (Initialise v GetNavigationInformation) stay BAD as at HEAD.
- 0x0073EA70, `??_7CAnimFilterOf2Groups@@6B@` (0x01267578): removed `1 BAD 0073ea70 ?Clone@CAnimFilterOf2Groups@@UAEPAU1@XZ want ?Clone@CAnimFilterOf2Groups@@UBEPAVCAnimFilterBase@@XZ`. Slot 0 (Accepts) stays BAD as at HEAD.

**Other emitters of these vftables** (`$S/orphan_cache`, partial):
- `??_7CGameNavigatorManagerExternalInterface@@6B@` is also defined by 0x004A6E30.
- `??_7CAnimFilterOf2Groups@@6B@` is also defined by 0x0073E9D0, 0x0073EA40, 0x0073FDB0 and 0x0073FEA0.
- None of them references the old Clone spellings: the cache's only users of the old spellings are the rows themselves, and 0x004A6E30 / 0x0073EA40 already reference the PDB spellings.
- Step 3d confirms it: 10 symbols lose their last address, 11 candidate objects, 0 orphans.

0x0044FEC7 also emits a vftable (`??_7CDragonActionHoverDef`, through its inline ctor). Its verdict is unchanged from HEAD.

## Gates (`logs/land_check.log`)
| gate | result |
|---|---|
| include gate (step 1) | 10 changed paths, 0 includer lines |
| header policy | 10 staged sources, 0 gained warnings |
| tables | 2 add, misses 0; multi-target 44 -> 44, none new; self_symbols 10 replaced, 2+-address symbols 1027 -> 1027 |
| 3d orphans | 10 symbols lose their last address; 11 landed candidate objects; 0 orphans |
| regrade | 10 / 10 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| pk_all (step 5) | NEQ 0 gained; debt copies changed 0; 1 owner NEQ copy unchanged from HEAD; no reached copy changes |
| no-home copies | 0 gained |
| vtgate2 | 3 objects with a vftable: 1 OK (0x0044FEC7, HEAD verdict unchanged), 2 as recorded in VT_ACCEPT.tsv |
| 6b | 0 clashes; 2 HEAD debt, unchanged by this kit: 0x0044FEC7's pick-any `??0CDragonActionHoverDef@@QAE@XZ` v strong 0x0044C5E9, and 0x0073EA70's pick-any `??0CAnimFilterOf2Groups@@QAE@ABVCCharString@@0@Z` v strong 0x0073E9D0. Selection changes 0. New-self check: 10 new selves, 98 candidates, 0 define them |
| 6b blind-spot check (coordinator interim rule, partial: the cache covers about 62 % of rows) | no `$S/orphan_cache` object defines (`D`) any of the 10 new selves |
| 7c | OBJEQ_RENAME PASS 10 / 10 |
| owner link 7b | 10 owner objects: 0 LNK2005, 0 LNK1169 (HEAD 0 / 0) |
| tracker | 10 moves = EXPECTED_MOVES; no address gains a spelling outside it |

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 0.
- Orphan census: 10 symbols, 11 candidates, 0 orphans.

**LNK2005, kept apart from LNK1169:** 0 and 0. **Multi-target before / after:** 44 / 44.

## Tracker moves (10)
- **split_fixable -> agree_pdb (8):** 0x0044FEC7, 0x004D2A14, 0x004D3E99, 0x004D5A11, 0x004D60A2, 0x004D885E, 0x004DF1CC, 0x004E31FA.
- **rtti_identified -> agree_pdb (2):** 0x004AB210, 0x0073EA70.

## Rate per kind
| kind | lines | passed | failed | LEFT | unopened |
|---|---|---|---|---|---|
| other (a) Alloc selves | 18 | 8 | 0 | 10: 0x004D8264 (waits for S1_SIG4) and the 9 namespaced classes (nesting kit) | 0 |
| letters_virtual | 12 (round 2) | 2 here (3 with S1_SIG5) | 0 | 0 | 9: the 7 other Clone rows (S2_LV1 header-port precedent), 0x004FB2B0, 0x00698430 |

## T3
- **Added:** none.
- **Fixed:** none (no line names these rows).

## S kit
No S kit follows. No COMDAT selection change.

## Landing
    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_ALC1 \
      "land: eight factory stand-ins become their classes' static Alloc, and two Clone virtuals take their PDB spellings (PLAN3 kit S1_ALC1)" \
      "N3 S1 kit: 0x0044FEC7 / 0x004D885E / 0x004E31FA (CDefClassBase) and 0x004D2A14 / 0x004D3E99 / 0x004D5A11 / 0x004D60A2 / 0x004DF1CC (CTCBase) become the Ego_r + FableWin static Alloc members; 0x004AB210 and 0x0073EA70 Clone take their base-typed virtual spellings under an improvement-only VT_ACCEPT (one BAD slot removed each, the rest as HEAD). OBJEQ_RENAME 10/10; 2 table adds; 10 tracker moves (8 split_fixable + 2 rtti_identified -> agree_pdb)."
