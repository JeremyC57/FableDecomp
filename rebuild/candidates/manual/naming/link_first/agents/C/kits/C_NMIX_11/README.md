# C_NMIX_11: 48 rows get their real names; their local class models give way to the shared headers

Account C kit, made on C's second machine. 48 rows, 48 tests, 3 shared headers, each with one new switch that is off by default. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at 232616bbcf, gated at d11b1e0d51.

**Used copies that differ from their home** (all 48 rows, trial objects)

| | HEAD | now |
|---|---|---|
| in total | 12 | 0 |
| of these new | | 0 |

Unused copies that differ and are new: 0.

**On top: what needs reading**

- **0x013BB660 has its real name:** `long NBalverineCombat::LungeLastFrameUsed`, a public symbol of Ego_r.pdb, Ego_d.pdb and FableWin.pdb (`?LungeLastFrameUsed@NBalverineCombat@@3JA`). FableWin.pdb puts it at 4:00086D94 = 0x04AC6D94, the word that `CanLungeThisFrame` of FableWin.exe reads at 0x02B3BF75. HEAD called it `g_lastLungeFrame` and said that no PDB has it. The two rows that use it, 0x00905550 and 0x009054F0, both change; 0x009054F0 joins the kit for that. ghidra_out/egod_carved_names.tsv has it, so its line in descriptive_names.tsv goes.
- **0x013BC3B0 has its real name too:** the static array of 0x00989BF0 is `ps_constants` (a static of the function in Ego_r.pdb, Ego_d.pdb and FableWin.pdb); HEAD called it `constants`. The descriptive line for the old spelling goes.
- **TWONAME_OK.txt has seven lines,** for 0x0080C190 0x00815F00 0x00817540 0x00818240 0x008183E0 0x00818B00 0x00818C20. The names at each address differ in nothing but the number of the unnamed namespace (`?A0x..`), which VC7.1 makes from the path of the file. The list was tested once with a wrong letter: that line stops again (logs/twoname.txt).
- **No new inline control:** no source and no header has a noinline, forceinline, inline_depth, auto_inline, inline_recursion or optimize that HEAD's file lacks (logs/inlctl.txt). 0x00CD365E loses HEAD's `optimize("y", off)`.
- **0x007BED30 is `NThingShot::CTCShotDefinitionBase::SetKnockDown`.** The proof stands in the README of C_GETSUBDEF_3 (section 2). Its landed caller 0x008C89D0 uses the name already; here the home gets it.
- **0x0071FE70 joins:** `__make_heap` of the weighted skeletal morphs. Its caller 0x00721400 now uses the real name, so the home must have it too.
- **0x00403C60 joins:** 0x00563920 needs the body of this comparison in sight (its copy of `__find` 0x00567240 is right only then), so its object has a pick-any copy. The home was strong and would clash; it is the instance of the shared template now, pick-any too.
- **0x00491AD2 joins:** `CSubtitleRenderer::ProcessEmbeddedHighlightTags` has its own strong copy of the same comparison, which must be pick-any for the same reason. One word changes, `inline`, and the comment `// Flags: default` goes, because the catalog has no flag for the row; its own function and the copy have Fable.exe's bytes before and after. Its copy of `operator==` 0x0040F0A0 stays strong beside a pick-any home, as at HEAD: as a pick-any copy it would meet the wrong ones in 0x004804DE and 0x004830A1. Its test is new and links the object; HEAD's test held a copy of the function.
- **Four rows of the order are not in the kit.** Nothing is left to do for three: 0x007119C0 (right since C_SHARED_3), 0x008954A0 and 0x008C89D0 (rewritten in C_GETSUBDEF_3); the texts prepared for them were older and worse than the landed ones. **0x00AF5770 `DeleteAllDecals` stays as at HEAD:** its text is finished, but it needs the body of `ClearDecal` 0x00AF5430 in sight, and then its object has pick-any copies of `CDecal::ClearAll` 0x00AF7C50 and `CParticleSystem::DeleteDecal` 0x00AF5690 beside their strong homes. `ClearDecal` and `DeleteDecal` are ordinary functions of particle_system.cpp (line table of FableWin.pdb) and stay strong; `ClearAll` stands in decal.hpp, so it is inline in retail. The row lands later as one file text with the two.
- **23 names stand in no PDB** (raw search of the three PDB files for all 48 symbols, logs/pdb_names.tsv). 22 of them have a line in DESCRIPTIVE.tsv: instances of STLport templates on element types that the PDBs or the callers prove; each line says which function binds it. The last one, 0x00403C60, is STLport's own `compare`; it had this name at HEAD, and the name tracker leaves it at agree_std.
- **Selections.** 28 functions go from strong to pick-any (gate step 7d): 0x00403C60 0x0045887F 0x0045D2D1 0x004D97B2 0x004D97CE 0x0051C400 0x0065602F 0x00656239 0x006567EC 0x0071EC60 0x0071ECF0 0x0071F570 0x0071F650 0x0071F710 0x0071FC20 0x0071FE70 0x00720D30 0x00721400 0x00721890 0x00789515 0x00817540 0x008183E0 0x00818C20 0x00CD2790 0x00CD2860 0x00CD2D61 0x00CD3187 0x00CD365E. 27 are templates, members of class templates or deleting destructors and need no line. One has a line in HOME_CHANGE.tsv: 0x004D97CE, `~CTCAvoidRegionExit`, a destructor that the compiler writes; the constructor's unit emits it with the class table.
- **54 addresses move in the name tracker,** announced in EXPECTED_MOVES.tsv. The list was made before the build from the kit's own names.
- **One local class stays** although a shared header has its name: `CTCDExplosion` in 0x0080D0B0 (section 2).

The three tests of the owner, in one line each: *matches retail:* own functions, their call targets, exception tables and strings are those of Fable.exe. *Behaves as retail:* every row has a test that runs its own function. *Clean portable C++:* HEAD's 48 files define 173 classes, structs and enums of their own, now 1 is left (swarm/localdefs.py, logs/local_classes.tsv). 108 of the 173 had a definition in a shared header: 22 are STLport's own (pair, less, _Rb_tree and so on), 86 are classes of the game and its engine; the other 65 had none under their name. No new pragma outside `_MSC_VER` guards: 8 files keep the size pragma that they had at HEAD without one. No asm, no volatile.

**Pairs of HEAD that the check before the build let through: one line, one name, one row.** 0x00491AD2 holds a strong copy of `operator==` 0x0040F0A0, whose home is pick-any. HEAD has the same. What let it through is one early check of this builder's own build line (clash_t.py, before the build; the user's answer of 2026-12-28 for it: "Let old ones through"): it passes only pairs that HEAD has with the same name, home, row and selections. The full gate is unchanged and knows no such list; its step 6b compares with HEAD by itself and says "0 clashes, 1 HEAD debt". logs/HEAD_PAIRS.tsv, control in logs/HEAD_PAIRS_CONTROL.txt.

## 1. The rows

| Row | Function | Bytes | What changes |
|---|---|---|---|
| 0x00403C60 | `std::__char_traits_base<wchar_t, wint_t>::compare` | 75 | STLport instance of the shared header |
| 0x004564B5 | `CRegionDef::CRegionDef` | 48 | shared CRegionDef, CSoundMap |
| 0x004585E0 | `CHitLocationDef::CHitLocationDef` | 26 | shared CHitLocationDef; the primitive is a `CCountedPointer` |
| 0x0045887F | `CHitLocationDef`, deleting destructor | 38 | thin row of 0x004585E0 |
| 0x0045D2D1 | `CRegionDef`, deleting destructor | 38 | thin row of 0x004564B5 |
| 0x00491AD2 | `CSubtitleRenderer::ProcessEmbeddedHighlightTags` | 2223 | its copy of 0x00403C60 is pick-any |
| 0x004D975C | `CTCAvoidRegionExit::CTCAvoidRegionExit` | 61 | shared class |
| 0x004D97B2 | `CTCAvoidRegionExit`, deleting destructor | 28 | thin row of 0x004D975C |
| 0x004D97CE | `CTCAvoidRegionExit::~CTCAvoidRegionExit` | 27 | thin row of 0x004D975C |
| 0x0051C400 | `std::sort<CThingBuilding**, CIsHouseLargerThan>` | 112 | STLport instance |
| 0x00563920 | `CTCHeroOnlineScoreboard::DisplayScoreboardGUI` | 3143 | calls the member template `find`; four copies of size units are only declared |
| 0x00566FE0 | `_Rb_tree::find` of the scoreboard map | 71 | member template |
| 0x00615820 | `_Rb_tree::find` of the log book map | 71 | STLport instance on the real types |
| 0x0064DAE0 | `NPlayerGui::CStatBar::AddChangeText` | 75 | shared CStatBar; `push_back`, not `push_front` |
| 0x0065602F | `std::list<CChangeText>::_M_create_node` | 33 | STLport instance |
| 0x00656239 | `std::list<CChangeText>::insert` | 37 | STLport instance |
| 0x006567EC | `std::list<CChangeText>::push_back` | 26 | STLport instance |
| 0x006594BB | `CTCVillage::UpdateCrowds` | 362 | shared CTCVillage, CWorld and four more |
| 0x006B7760 | `CGameMap::CGameMap` | 137 | shared CGameMap; references and `CGameMapInit` as in the PDBs, private |
| 0x0071EC60 | `std::__unguarded_linear_insert`, skeletal morphs | 66 | STLport instance |
| 0x0071ECF0 | `std::__push_heap`, skeletal morphs | 108 | STLport instance |
| 0x0071F570 | `std::__unguarded_insertion_sort_aux`, skeletal morphs | 101 | STLport instance |
| 0x0071F650 | `std::__adjust_heap`, skeletal morphs | 152 | STLport instance |
| 0x0071F710 | `std::__push_heap`, texture layers of the hero | 145 | STLport instance |
| 0x0071FC20 | `std::__unguarded_partition`, skeletal morphs | 127 | STLport instance |
| 0x0071FE70 | `std::__make_heap`, skeletal morphs | 101 | STLport instance |
| 0x00720D30 | `std::sort_heap`, skeletal morphs | 169 | STLport instance |
| 0x00721400 | `std::__partial_sort`, skeletal morphs | 158 | STLport instance |
| 0x00721890 | `std::__final_insertion_sort`, skeletal morphs | 80 | STLport instance |
| 0x007305F0 | `CTCDoor::PostVandalismCrimeIfDestroyed` | 20 | shared CTCDoor and CDoorDef |
| 0x00789515 | `vector<pair<CIntelligentPointer<CThing>, long> >::push_back` | 56 | STLport instance |
| 0x007BED30 | `CTCShotDefinitionBase::SetKnockDown` | 10 | name; shared class |
| 0x0080D0B0 | `CTCDExplosion::CreateStaticExplosion` | 580 | shared vector, definition, component and list classes; the statements of FableWin.exe |
| 0x008168B0 | `CTCHitLocations::GetPCombatFirstHitLocationIntersectionWithFiniteLine` | 244 | shared classes |
| 0x008169B0 | `CTCHitLocations::GetPCombatFirstHitLocationIntersectionWithTriangle` | 234 | shared classes |
| 0x00817540 | `std::__unguarded_insertion_sort_aux`, hit-location records | 133 | STLport instance |
| 0x008183E0 | `std::__insertion_sort`, hit-location records | 103 | STLport instance |
| 0x00818C20 | `std::sort`, hit-location records | 115 | STLport instance |
| 0x0081EE00 | `CMap::InitGameMap` | 88 | shared CMap; `scoped_ptr::reset` |
| 0x008CC8E0 | `CCreatureAction_BalverineLungeAttack::Initialise` | 214 | shared classes |
| 0x009054F0 | `NBalverineCombat::SetLungedThisFrame` | 11 | name of the variable |
| 0x00905550 | `NBalverineCombat::CanLungeThisFrame` | 140 | shared classes, name of the variable |
| 0x00989BF0 | `CShaderRenderManager::UpdatePixelShaderConstants` | 186 | shared class; no call through a table by number |
| 0x00CD2790 | `map<CCharString, CScriptGameResourceObjectScriptedThingBase>::begin` | 14 | STLport instance |
| 0x00CD2860 | `_Rb_tree_base` of `map<int, CCharString>` | 22 | STLport instance |
| 0x00CD2D61 | `_Rb_tree` of `map<int, CCharString>` | 42 | STLport instance |
| 0x00CD3187 | `map<CCharString, CScriptGameResourceObjectScriptedThingBase>::find` | 20 | STLport instance |
| 0x00CD365E | `std::map<int, CCharString>::map` | 25 | STLport instance |

**Names that were wrong at HEAD in the bodies.** 0x008CC8E0: slot 84 of the physics component is `SetAsPushableByHero` (HEAD: SetLunging); the two bytes +0x19 and +0x1A of the component are set by `SetBlockable` and `SetPassThroughWhenHit` (HEAD: m_hitsCreatures, m_hitsObjects); the last test is `HasTC(TCI_HIT_ON_COLLISION)` (HEAD: a flag 0x100). 0x0080D0B0: the numbers of the emitters are `ExplosionBlendSmall` and `ExplosionBlendLarge`, the camera flag is `CausesRumble`. 0x0064DAE0: the two places are `MoneyChangeStartOffset` and `MoneyChangeEndOffset`.

## 2. What stays

- **0x0080D0B0, local class `CTCDExplosion`.** engine/CTCDExplosion.h was tried with more than 60 texts and switches. As soon as `PExplosionDef` is a `CDefPointer<const CExplosionDef>`, as the header and the PDBs have it, VC7.1 gives 575 bytes instead of 580: another register holds the interpolation value in the loop. With the plain pointer that HEAD has too, the same statements give Fable.exe's bytes. Open. Bases, vector, definition and lists are the shared ones.
- **0x00989BF0, `goto`.** HEAD has it too. `if (CurrentPixelShader.Data) { .. }` gives 204 bytes, because VC7.1 then writes the end of the function twice; five other forms were tried.
- **0x00567240 `__find`:** its home file is written on `list<CWideString>`; 0x00563920 uses it on `list<CClanMember>`, whose element begins with the name. HEAD's tables bind both names to the address. The home is not in this kit.
- **0x006B7760:** the marker on `~CGameMap` is a switch of the shared header; without it the deleting destructor that this file writes calls the destructor, and Fable.exe's 0x006B81A0 does not.

## 3. Shared headers

| Header | New switch | For | Readers with it off |
|---|---|---|---|
| engine/CTCAvoidRegionExit.h | FABLE_RETAIL_CTCAVOIDREGIONEXIT_CLASS_TABLE | constructor and three overrides, declared | 11, 0 differ |
| engine/CTCHitOnCollision.h | FABLE_RETAIL_CTCHITONCOLLISION_BLOCK_SETTERS | two setters, names in FableWin.pdb and Ego_d.pdb, not in Ego_r.pdb | 9, 0 differ |
| engine/CTCVillage.h | FABLE_RETAIL_CTCVILLAGE_UPDATECROWDS | `UpdateCrowds`, declared | 216, 0 differ |

## 4. Evidence

- **Own functions against Fable.exe alone** (copiesonly.py --retail): 48 of 48 rows equal (logs/retail.tsv). 0x00818C20 calls three functions of an unnamed namespace, whose names hold the hash of the file's path (0x00818B00, 0x008183E0, 0x00817540); HAND.tsv gives each name its address.
- **Before the build, on trial objects:** 0 clashes in step 6b (48 objects; one pair is left as at HEAD, `operator==` in 0x00491AD2), 0 new strong definitions outside the kit, 0 new local models, all 190 slots of the 13 class tables on their addresses, 155 functions compared for their call targets, all are Fable.exe's (7 calls carry another name than their home: 6 as at HEAD, and `__find` 0x00567240 in 0x00563920, section 2), 48 of 48 tests pass and none passes without the kit's object or source, no test outside the kit reads a changed file, no landed caller outside binds one of these rows under an old name.
- **The built objects against Fable.exe alone:** 48 of 48 rows equal in both programs (logs/retail.tsv, logs/exe.txt): all bytes, the target of every relocation, strings and exception tables. Three rows, 0x0080D0B0 0x008169B0 0x00818C20, use functions of an unnamed namespace, whose number in the name follows from the folder of the compile; for them the second program reads seven names from logs/names_here.tsv, each checked to be the name of that address but for the number. The Leaf and descriptive lines of 0x00817540 and 0x008183E0 and the Leaf line of 0x00818C20 carry the numbers of the built objects.
- **The build:** pre-check passed, 54 moves measured and 54 expected; 451 references, 0 wrong targets, 0 wrong values; step 6b 0 clashes and 1 HEAD debt; 48 tests pass (logs/kit_tests.log). 91 copies in the built objects equal their home, 39 of them used; none differs. Every function in them is the same as in the trial objects of the checks below and above.
- **0x004D97CE:** this kit gives the row its name `~CTCAvoidRegionExit`, so the two lines of the NONAME table below have their home with this kit. Its section has alignment 1 now (16 at HEAD); the address is no multiple of 16.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 48 of 48 missing none | names with another letter 0. The used copies are the same as above.
- **`// Leaf:` lines written:** new in 0x0045887F 0x0045D2D1 0x004D97B2 0x004D97CE 0x0051C400 0x0065602F 0x006567EC 0x00721890 0x007305F0 0x00789515 0x00818C20 0x00CD2790 0x00CD2860 0x00CD2D61 0x00CD3187; name changed or made full in 0x00566FE0 0x00615820 0x0064DAE0 0x00656239 0x006B7760 0x0071EC60 0x0071ECF0 0x0071F570 0x0071F650 0x0071F710 0x0071FC20 0x0071FE70 0x00720D30 0x00721400 0x007BED30 0x008168B0 0x008169B0 0x00817540 0x008183E0 0x008CC8E0 0x00989BF0 0x00CD365E.
- **Tests.** 42 link the object of the row; none links without it. Six compile the source of their row, because its own name or a name that it calls belongs to an unnamed namespace and holds the hash of the file's path: 0x00817540, 0x008183E0, 0x00818C20, 0x008168B0, 0x008169B0, 0x0080D0B0. Most of HEAD's tests held a copy of the function instead.
- **Error control of the 42 tests.** Each conditional jump, store, field or number of the own function was made wrong once, on the trial objects (logs/error_control.txt; in 0x009054F0 and 0x00CD3187, which have none of these, and besides in 0x00CD365E chosen bytes by hand, listed there): 313 errors, 302 noticed. The other 11 change nothing that a test can see: 0x00491AD2 (1) the short cut for two names in the same block, whose comparison by content gives the same; 0x0051C400 (1) a filler instruction before a loop; 0x006567EC (1) the address of an unused result; 0x006B7760 (1) a comparison that decides the same way for both answers (the low word can never be below 0); 0x00721890 (2) the constant and the sign bit of the division by 12, with the same result for every length of the test; 0x00789515 (1) the address of an empty tag; 0x00905550 (1) five seconds longer by half a millionth; 0x00989BF0 (1) whether the static array is built once more: its constructor does nothing; 0x00CD365E (2) the addresses of the two empty temporaries.
- **Error control of the six others:** 51 wrong versions of the source, or of the template in the shared header, all noticed.

- **Copies that were wrong at HEAD and are right now** (12 used ones): the deleting destructors of `CRegionDef`, `CHitLocationDef`, `CGameMap` and `CIntelligentPointer<CThing>` in the four constructors; in 0x00563920 three members of `CCountedPointer`, `list::push_back` and `__find`; `bitset<274>::test` in 0x006594BB; `GetSubDef<CBalverineBattleDef>` in 0x008CC8E0 and 0x00905550. Six unused ones are gone too.

## 5. Not checked

- The order of functions in a linked image.
- 0x00563920 with a record of somebody who is no clan member reads the number of the list's head node (`(*member).MemberID` at the end of the list). Fable.exe does the same; the test holds it.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

2 in 2 rows, open work. The bytes of the copy equal Fable.exe; the name it calls is defined by no landed row.

| Row | Copy | It calls | Fable.exe calls | At HEAD already |
|---|---|---|---|---|
| 0x004D975C | `??_GCTCAvoidRegionExit@@UAEPAXI@Z` | `??1CTCAvoidRegionExit@@UAE@XZ` | 0x004D97CE `??1CAggregate_004d97ce@@QAE@XZ` | yes |
| 0x004D97CE | `??_GCTCAvoidRegionExit@@UAEPAXI@Z` | `??1CTCAvoidRegionExit@@UAE@XZ` | 0x004D97CE `??1CAggregate_004d97ce@@QAE@XZ` | **no** |

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Queue subject: `land: 48 rows get their real names and use the shared classes (C_NMIX_11)`
- Body: `Sort and heap functions of the skeletal morphs and the hit locations, list and map members, the balverine lunge, the static explosion and others were written on local models under stand-in names. They are instances of the shared STLport headers or use the shared classes now. No own function changes a byte.`
