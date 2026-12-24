# E1_CTORDTOR_1: twelve constructors with retail's class table, their deleting destructors and six destructors with their class's name

Built at BASE with `respell_batch.py prep / build` (edits: `logs/edits.patch`). No function byte changes, no header changes.

**Problem.** The twelve constructor rows had class models with one or no virtual function and members without a destructor. The class table in their objects was short, and the deleting destructor beside it called the base class's destructor: an object destroyed through it would keep its own members. The landed deleting destructors stood in files of their own as free functions, and six destructors were named by their address.

**Constructors (12).** They take the class text of list RS2: all virtual functions as retail declares them (FableWin.pdb class record). Eleven of them no longer declare a destructor. Ego_r.pdb and FableWin.pdb both flag it as compiler-generated (`tpi_flags.py`), so the class gets the members that have one, and the compiler makes the class's own destructor: `CIntelligentPointer`, `CDefPointer`, `CCharString`, the vectors and the lists. The compiler's copies are equal to the landed destructors in bytes and call targets: 0x00457AE4, 0x0066C2F0, 0x006866F0, 0x006CA760, 0x00785D80, 0x0079A4D0, 0x007B2720, 0x007DE440, 0x009005EC, 0x0090190F, 0x00903456.
0x007FEC60 (CTCUserActionPointBase) keeps a declared destructor although the PDBs flag it: its home 0x004DDF6F stands in a file compiled for size (47 bytes); tried: the undeclared form with two vectors that free their block. The copy made in this file then has 51 bytes and differs from the home at +0x11 (`add esp,4` for `pop ecx`), and the class table uses it. Retail's deleting destructor 0x007FEFA0 calls the home, as this row's does now.

**Thin rows (18).** The twelve deleting destructors and the six destructors with an address-made class name include the constructor's file and have no code of their own (Option S, owner ruling 2026-11-24).

| row | name at HEAD | now | unit |
|---|---|---|---|
| 0x00457AC8 | `void * CSpecialAbilitiesTurncoatSpellDef_scalar_deleting_destructor(CSpecialAbilitiesTurncoatSpellDef *, int, ` | `void * CSpecialAbilitiesTurncoatSpellDef::`scalar deleting dtor'(unsigned int)` | 0x00457A83 |
| 0x0066C2D0 | `void * CTCSoundPlayer_scalar_deleting_destructor(CTCSoundPlayer *, int, unsigned int)` | `void * CTCSoundPlayer::`scalar deleting dtor'(unsigned int)` | 0x0066AC80 |
| 0x006866D0 | `void * CTCCreatureOpinionOfHero_scalar_deleting_destructor(CTCCreatureOpinionOfHero *, int, unsigned int)` | `void * CTCCreatureOpinionOfHero::`scalar deleting dtor'(unsigned int)` | 0x00684420 |
| 0x006CA740 | `void * CTCHero_scalar_deleting_destructor(CTCHero *, int, unsigned int)` | `void * CTCHero::`scalar deleting dtor'(unsigned int)` | 0x006C9FE0 |
| 0x00785D60 | `void * CTCVolumeContainmentTracker_scalar_deleting_destructor(CTCVolumeContainmentTracker *, int, unsigned int` | `void * CTCVolumeContainmentTracker::`scalar deleting dtor'(unsigned int)` | 0x00785110 |
| 0x0079A4B0 | `void * CTCShopKeeper_scalar_deleting_destructor(CTCShopKeeper *, int, unsigned int)` | `void * CTCShopKeeper::`scalar deleting dtor'(unsigned int)` | 0x00798E70 |
| 0x007B2700 | `void * CTCFishing_scalar_deleting_destructor(CTCFishing *, int, unsigned int)` | `void * CTCFishing::`scalar deleting dtor'(unsigned int)` | 0x007B0800 |
| 0x007DE420 | `void * CTCCreatureFlyInCircles_scalar_deleting_destructor(CTCCreatureFlyInCircles *, int, unsigned int)` | `void * CTCCreatureFlyInCircles::`scalar deleting dtor'(unsigned int)` | 0x007DDF90 |
| 0x007FEFA0 | `void * CTCUserActionPointBase_scalar_deleting_destructor(CTCUserActionPointBase *, int, unsigned int)` | `void * CTCUserActionPointBase::`scalar deleting dtor'(unsigned int)` | 0x007FEC60 |
| 0x009005D0 | `void * CAIStateGroup_NymphFloatAround_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_NymphFloatAround::`scalar deleting dtor'(unsigned int)` | 0x0090059C |
| 0x009018F3 | `void * CAIStateGroup_Thunder_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_Thunder::`scalar deleting dtor'(unsigned int)` | 0x009018B8 |
| 0x0090343A | `void * CAIStateGroup_ScorpionKing_ScalarDeletingDestructor(void *, int, unsigned int)` | `void * CAIStateGroup_ScorpionKing::`scalar deleting dtor'(unsigned int)` | 0x00903177 |
| 0x0066C2F0 | `CAggregate_0066c2f0::~CAggregate_0066c2f0(void)` | `CTCSoundPlayer::~CTCSoundPlayer(void)` | 0x0066AC80 |
| 0x006CA760 | `CTCTargetedCountedComponent_006ca760::~CTCTargetedCountedComponent_006ca760(void)` | `CTCHero::~CTCHero(void)` | 0x006C9FE0 |
| 0x007B2720 | `CTCNamedTargetBase_007b2720::~CTCNamedTargetBase_007b2720(void)` | `CTCFishing::~CTCFishing(void)` | 0x007B0800 |
| 0x009005EC | `CAggregate_009005ec::~CAggregate_009005ec(void)` | `CAIStateGroup_NymphFloatAround::~CAIStateGroup_NymphFloatAround(void)` | 0x0090059C |
| 0x0090190F | `CAggregate_0090190f::~CAggregate_0090190f(void)` | `CAIStateGroup_Thunder::~CAIStateGroup_Thunder(void)` | 0x009018B8 |
| 0x00903456 | `CAggregate_00903456::~CAggregate_00903456(void)` | `CAIStateGroup_ScorpionKing::~CAIStateGroup_ScorpionKing(void)` | 0x00903177 |

**Proof of the classes.** Read in Fable.exe for each class: the class table that the constructor stores, the class name in front of that table (RTTI), slot 0 of the table, the function that slot 0 calls, and the member offsets that this function uses before it jumps to the base class's destructor (0x00686830 ~CTCBase, 0x008FD288 ~CAIStateGroupBase, 0x00430300 ~CParentDefClassBase).

| constructor | class table it stores (RTTI name) | slot 0 | which calls | offsets the destructor uses |
|---|---|---|---|---|
| 0x00457A83 | 0x0123453C `.?AVCSpecialAbilitiesTurncoatSpellDef@@` | 0x00457AC8 | 0x00457AE4 | +0x6c +0x60 +0x54 +0x48 +0x3c then 0x430300 |
| 0x0066AC80 | 0x0125B1C4 `.?AVCTCSoundPlayer@@` | 0x0066C2D0 | 0x0066C2F0 | +0x18 +0x14 +0xc then 0x686830 |
| 0x00684420 | 0x0125BC3C `.?AVCTCCreatureOpinionOfHero@@` | 0x006866D0 | 0x006866F0 | +0x344 +0x338 +0x338 +0x54 +0x48 +0x3c +0x30 +0x24 +0x20 +0x20 +0x1c +0x1c then 0x686830 |
| 0x006C9FE0 | 0x0125EB54 `.?AVCTCHero@@` | 0x006CA740 | 0x006CA760 | +0x30 +0x1d +0x18 +0x18 then 0x686830 |
| 0x00785110 | 0x0126B66C `.?AVCTCVolumeContainmentTracker@@` | 0x00785D60 | 0x00785D80 | +0x1c +0x1c +0xc then 0x686830 |
| 0x00798E70 | 0x0126C154 `.?AVCTCShopKeeper@@` | 0x0079A4B0 | 0x0079A4D0 | +0x1c +0x20 +0x1c +0x14 +0xc then 0x686830 |
| 0x007B0800 | 0x0126D5CC `.?AVCTCFishing@@` | 0x007B2700 | 0x007B2720 | +0x60 +0x60 +0x44 +0xc then 0x686830 |
| 0x007DDF90 | 0x0126FB04 `.?AVCTCCreatureFlyInCircles@@` | 0x007DE420 | 0x007DE440 | +0x4c +0x44 +0x3b then 0x686830 |
| 0x007FEC60 | 0x0127216C `.?AVCTCUserActionPointBase@@` | 0x007FEFA0 | 0x004DDF6F | +0x2c +0x18 +0xc then 0x686830 |
| 0x0090059C | 0x0128C134 `.?AVCAIStateGroup_NymphFloatAround@@` | 0x009005D0 | 0x009005EC | +0x1c +0x14 then 0x8fd288 |
| 0x009018B8 | 0x0128CE2C `.?AVCAIStateGroup_Thunder@@` | 0x009018F3 | 0x0090190F | +0x1d +0x14 then 0x8fd288 |
| 0x00903177 | 0x0128D5B0 `.?AVCAIStateGroup_ScorpionKing@@` | 0x0090343A | 0x00903456 | +0x30 +0x1c +0x14 then 0x8fd288 |

**Members of the six named classes at these offsets** (class text in the constructor's file; the offsets are those of the class records in Ego_r.pdb, except PEnemy of the scorpion king: +0x34 there, because the vector before it has 16 bytes in that build and 12 in retail):

| destructor | members that it destroys, last first |
|---|---|
| 0x0066C2F0 ~CTCSoundPlayer | ExtraTag +0x18, VoiceName +0x14, PAttachedEmitter +0x0c |
| 0x006CA760 ~CTCHero | PTeleportParticle +0x30, LastWeaponEquipped +0x1d, PHeroTitleSubDef +0x18 |
| 0x007B2720 ~CTCFishing | PDef +0x60, Text +0x44, PFish +0x0c |
| 0x009005EC ~CAIStateGroup_NymphFloatAround | LimboEffect +0x1c, PEnemy +0x14 |
| 0x0090190F ~CAIStateGroup_Thunder | PTargetThing +0x1d, PArenaCentre +0x14 |
| 0x00903456 ~CAIStateGroup_ScorpionKing | PEnemy +0x30, TrapThings +0x1c, PArenaCentre +0x14 |

None of the six stores a class table. No other landed row calls them.

**Used deleting destructors.** A class table names each of the twelve, so they count as used. Each stands in one landed object only, that of its constructor, and equals Fable.exe there; no other landed object holds a copy.

**Size switch.** 0x00457A83, 0x0090059C, 0x009018B8 and 0x00903177 get `#pragma optimize("s", on)`: their deleting destructors end in `pop ecx` in Fable.exe.

**Copies.** 0x00684420 holds two copies that differ from their homes and that nothing uses: `COpinionSet::COpinionSet` (home 0x004538EB, as at HEAD) and the `_List_base<COpinionTransientOffset>` constructor (home 0x00450D90). Both are expanded in the constructor, as in Fable.exe.

**Selection.** The six destructors turn from strong to pick-any (HOME_CHANGE.tsv; MAY list of 2026-12-24). The twelve deleting destructors too: they are functions the compiler makes.

**Checks.** CHECKS

## Landing
- Queue subject: `land: twelve constructors with their full class table, their deleting destructors and six named destructors (E1_CTORDTOR_1)`
- Body: `Name-risk work, list RS2. The deleting destructors in these objects called the base class's destructor; they call the class's own now, as retail does. No function byte changes.`
