# E2_MODES_1: the class tables of 23 creature-mode rows match Fable.exe, and 12 functions get their PDB names

Account A kit (editor ED2). RS3 group F_CModeBase with the F_CAnimFilterBase lines of the same rows, RS6 G030 and G032 for 0x0073EAC0 and 0x008E1150. 26 rows edited, and three shared headers get opt-ins (1d); seven more rows include these headers and are rebuilt unchanged. No flag or test changes.
Built with `respell_batch.py prep / build --hand --model --headers` at 498c480d87. Home changes: 0x00742FD0, 0x00743000 and 0x0073A5D0 (section 1c).

## 1. What changes, and why

### 1a. Class tables (23 rows)

These rows described the creature modes with local classes that had only the first virtual function. Their objects therefore held class tables with missing slots or stand-in names. The rows now take CModeBase, CAnimFilterOfGroup and CCharString from the shared headers and declare the other virtual functions of their class, so every slot names retail's function. `vtgate2`: BAD at HEAD for all 23, GATE2 OK now. The other three rows (0x00742A40, 0x0073EA00, 0x008D70A0) were OK and change their name only.

- 0x008D7DE0, 0x00741FE0 and 0x00741DB0 take only CModeBase from the headers. They keep their local CCharString and filter, because the shared text class would turn the literal "" (0x0122D70E) into NullChar (0x0129AAF4), and at HEAD these rows use one name for both.
- 0x008E1150 uses `std::vector<C3DVector>` for its hand-written `C3DVectorVector`. That gives the constructor and `resize` (0x0075C040) their PDB names.
- 0x00742FD0, 0x00743000, 0x00743780, 0x007437C0, 0x007438A0, 0x008DDFB0, 0x00743990 and 0x008E1580 take CModeDragonFlyingBase, CModeDragonFlying and CModeDragonStrafeBurninate from the shared headers.
- 0x0073A5D0 takes CModeDragonBase from `engine/CModeDragonBase.h`, which declares no destructor. 0x008D70A0 takes CModeDragonFlyingBase from its header.
- Section 5 lists what stays local, and why.

### 1b. Names (12 rows)

| Row | New name | Found in |
|---|---|---|
| 0x0073EAC0 | `??0CModeBase@CTCCreatureModeManager@@QAE@AAVCThing@@@Z` | Ego_r, FableWin |
| 0x00740820 | `??0CModeKnockedDown@NCreatureMode@@QAE@AAVCThing@@@Z` | Ego_r, FableWin |
| 0x00742A40 | `?Alloc@CModeKnockedDown@NCreatureMode@@SIPAVCModeBase@CTCCreatureModeManager@@AAVCThing@@@Z` | Ego_r, FableWin; the mode registry 0x0073B130 already calls it so |
| 0x0073EA00 | `??RCAnimFilterOf2Groups@@UBE_NABVCAnimationEntry@@@Z` | Ego_r 0x007535E0, FableWin 0x024B94F0; slot 0 of table 0x01267578. Replaces a made-up name, whose line leaves descriptive_names |
| 0x008D70A0 | `?AnimUpdate@CModeDragonFlyingBase@NCreatureMode@@UAEXAAVCAnimateThing@@@Z` | Ego_r 0x00818410, FableWin 0x02866D20; slot 2 of 0x01268658, 0x0126868C, 0x012686C8, 0x01268718 |
| 0x008DDFB0 | `??0CModeDragonStrafe@NCreatureMode@@QAE@AAVCThing@@MMMM@Z` | Ego_r 0x00820A50, FableWin 0x02868990 |
| 0x008E1150 | `??0CModeDragonFlying@NCreatureMode@@QAE@AAVCThing@@AAV?$vector@VC3DVector@@...@std@@ABVC3DVector@@MV?$CCountedPointer@VCCreatureActionBase@@@@@Z` | Ego_r 0x00820630, FableWin 0x02866F00 |
| 0x008E1580 | `??0CModeDragonStrafeBurninate@NCreatureMode@@QAE@AAVCThing@@AAV?$vector@VC3DVector@@...@std@@ABVC3DVector@@MMAAV5@3@Z` | Ego_r 0x00820B10, FableWin 0x02868FD0; the row 0x00950CF0 already calls it so |
| 0x00743000 | `??1CModeDragonFlying@NCreatureMode@@UAE@XZ` | Ego_r, FableWin |
| 0x00743780 | `??_GCModeDragonFlyingBase@NCreatureMode@@UAEPAXI@Z` | Ego_d list; FableWin has `??_E`; slot 0 of 0x01268658 |
| 0x00742FD0 | `??1CModeDragonFlyingBase@NCreatureMode@@UAE@XZ` | one PDB with the decorated name: FableWin 0x024BFBC0 |
| 0x0073A5D0 | `??1CModeDragonBase@NCreatureMode@@UAE@XZ` | one PDB with the decorated name: FableWin 0x024C0C70. Was the made-up `CModeWithTwoFilters_0073a5d0` |

### 1c. Three destructors become compiler-generated (home changes)

0x00742FD0, 0x00743000 and 0x0073A5D0 were written out and strong. Both PDBs flag them as compiler-generated (`tpi_flags.py`: COMPGEN in Ego_r and FableWin; ~CModeBase is [user] in both and keeps its form). The classes now declare no destructor, and a small harness call makes the compiler emit it, as in the landed 0x00458111. The four conditions of the owner's rule of 2026-12-19 hold: flag, no store of the own class table, strict leaf match, PDB name. HOME_CHANGE.tsv states them; they are on the MAY list.

### 1d. Three shared headers

Both PDBs flag the destructors of these classes as compiler-generated, but the headers declare them. New opt-ins, all off by default:

| Header `engine/NCreatureMode_...` | Opt-in | Effect |
|---|---|---|
| `CModeDragonFlyingBase.h` | `FABLE_RETAIL_CMODEDRAGONFLYINGBASE_IMPLICIT_DTOR` | declares no destructor |
| `CModeDragonFlyingBase.h` | `FABLE_RETAIL_CMODEDRAGONFLYINGBASE_INLINE_CTOR` | the `CThing&` constructor gets its body; retail has it expanded in 0x007437C0, 0x007438A0 and 0x008DDFB0 |
| `CModeDragonFlying.h` | `FABLE_RETAIL_CMODEDRAGONFLYING_IMPLICIT_DTOR` | declares no destructor |
| `CModeDragonStrafeBurninate.h` | `FABLE_RETAIL_CMODEDRAGONSTRAFEBURNINATE_IMPLICIT_DTOR` | declares no destructor |

Seven landed rows outside the edit include these headers: 0x00743CC0, 0x00743CF0, 0x00743D10, 0x008D7BB0, 0x008DCB00, 0x008DE080, 0x00950CF0. Their code, relocations and symbols are the same as at HEAD.

## 2. Evidence

- **Own functions.** All 26: bytes equal to HEAD's object and to Fable.exe. Every call goes to retail's address. Strict leaf 33 of 33, with the seven rows of 1d.
- **Deleting destructors.** The objects of 16 rows now emit the `??_G` of their class (11 names), because the class table names it. Each equals the bytes at slot 0 of that table in Fable.exe; NOHOME_BOOK.tsv books them. The landed rows at these 11 addresses still have private names.
- **Other copies.** None gained that differs. 0x00861E00 now emits `??_GCModeStandBase`, `comdat_cmp` IDENTICAL to the landed 0x00863110. No outside object clashes with a new name.
- **Retired names.** I searched the landed sources and the cached objects of all rows for every name these rows stop using. Outside the kit only `??_7CModeBase@@6B@` is still used (0x0084B840, 0x007420E0, 0x0073D860); its table line stays with a new witness.

## 3. Checks

- Behaviour tests: 33 rows, 0 not PASS. No test was changed.
- Pre-check: KIT_E2_MODES_1_PRECHECK_PASS, 12 moves of 12 expected. The builder predicted 7. The other five (0x0073A5D0, 0x00742FD0, 0x00743000, 0x008DDFB0, 0x008E1150: split_unknown to split_fixable) are added by hand: rows outside the kit still bind these addresses under stand-in names, and the right name is known now.
- New-self scan: 0 clashes. Call targets: 383 references, 0 bad, 2 stand-in names as at HEAD. Pick-any copies (gate step 5): PASS. Class tables: 24 objects, 0 bad. Orphaned names: 0.

## 4. Scaffolding

- 0x0073EAC0 and 0x00743780 hold a small unnamed-namespace helper that makes the compiler emit the function; it is marked in the source.
- 0x008E1580 copies its two vectors through a local inline helper. With plain statements one store comes later than in Fable.exe, and with the class's own assignment the stores go through an address register.

## 5. Not done, and left open

- The full gate and a whole link were not run by me.
- **Copies that differ and stay, as at HEAD:** the constructor of CAnimFilterOfGroup (0x0073E8F0) in 0x00867010 and 0x008D7DE0; ReleaseData (0x0048AFB0) in 0x008E1150 and 0x008E72D0; GetTC (0x005CC447) and CDefString::GetString (0x00415D70) in 0x00867010. `order_link.py` for these six pairs: none in the wrong order.
- 0x0073D860 (ED1's row) is landed as `??1CModeStandBase@@QAE@XZ`; the callers and both PDBs say `UAE`. Not touched here.
- 0x008D9220 and 0x008D92C0 still call 0x006E3180 `GetAttitude` under a name other than the landed one, as at HEAD.

### Classes that stay local

Each stood in its row at HEAD; the kit adds none. I searched every one by class name in `rebuild/include`.

| Class | Rows | Why |
|---|---|---|
| CModeConversation, CModeCrouch, CModeDragonStrafe, CModeRockTrollVulnerable, CModeSleepBed, CBlendPair | 0x008D9220 0x008D92C0; 0x0073FDB0; 0x007438A0 0x008DDFB0; 0x008D7DE0; 0x008D7CD0; 0x008D70A0 | no shared header |
| CCardinalSpline, CModeDragonFlyingBase, CModeDragonFlying | 0x008E1150 | the constructor writes to `FlightSpline.ControlPoints`, private in the shared CCardinalSpline |
| CCharString, CCharStringData, CCRC, CAnimFilterOfGroup | 0x008D7DE0 0x00741FE0 0x00741DB0 | the shared text class turns the literal "" into NullChar (1a) |
| CModeDragonBase, CModeIntangible | 0x00741DB0 | they hold the local CAnimFilterOfGroup of the line above |
| CModeKnockedDown | 0x00740820 0x00742A40 0x00867010 | the header has another constructor (`CThing&, const CCharString&`), not 0x00740820 |
| CModeStrafe | 0x00741FE0 | the header declares no constructor |
| CAnimFilterOf2Groups | 0x0073FDB0 | the row needs the constructor's body; the header only declares it |
| CConcreteMode | 0x00743780 | scaffolding (section 4) |
| the other local classes | 0x00867010 0x008E72D0 0x008D7CA0 0x008D9220 0x008D92C0 0x008D70A0 0x008DDFB0 | a shared header exists; not tried in this kit, which changes only the virtual functions there |

## Landing
- Queue subject: `land: 23 creature-mode rows store retail's class tables, 12 functions get their PDB names (E2_MODES_1)`
- Body: `Name-risk work, list RS3 group F_CModeBase. The mode classes come from the shared headers, so every slot of their tables names retail's function. The own functions are unchanged. Three destructors that both PDBs flag as compiler-generated take that form and become pick-any.`
