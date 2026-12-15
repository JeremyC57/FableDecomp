# Advisor work kit r01: 0x00A86B10 unit, as an Option S unit with 0x00A85FF0 (2026-12-15)

RULINGS Q5 0x00A86B10, done as one unit: the 0x00A86B30 witness is re-authored, the 19-byte CArray copy 0x00A870F0 is added, the wrong
table line `??0?$CArray@G@@QAE@ABV0@@Z -> 0x00A87090` is retargeted, and 0x00A86B10 lands. Coordinator decision (2026-12-15): option (A), an
Option S unit, which emits retail's 79-byte `??_G` with no gate exception. Staged and gated, nothing landed. Gated on origin/FullDecomp
4060f184db by `land_check.sh` (`logs/land_check.log`). Last line of a passing run: `ADV_R01_GATES_PASS`.

## The unit
Owner 0x00A85FF0 `CPhysicsFacesSegmentBranch::~CPhysicsFacesSegmentBranch` holds the out-of-line bodies in retail address order: the
destructor, then the Branch constructor. Four thin rows `#include` the owner and have no code of their own:

| Address | Row | Leaf | State |
|---|---|---|---|
| 0x00A85FF0 | owner, in place | `??1CPhysicsFacesSegmentBranch@@MAE@XZ` (was `UAE`, row-local model) | RELOCATION_MATCH, test PASS |
| 0x00A86B10 | new, thin | `??0CPhysicsFacesSegmentLeaf@@QAE@ABV?$CArray@G@@@Z` | RELOCATION_MATCH, test PASS |
| 0x00A86B30 | in place, thin | `??0CPhysicsFacesSegmentBranch@@QAE@...` (same symbol) | RELOCATION_MATCH, test PASS |
| 0x00A86F60 | in place, thin | `??_GCPhysicsFacesSegmentBranch@@MAEPAXI@Z` (was `UAE`, row-local model + `new` factory) | RELOCATION_MATCH, test PASS |
| 0x00A870F0 | new, thin (manifest gap of 0x00A87090) | `??0?$CArray@G@@QAE@ABV0@@Z` | RELOCATION_MATCH, test PASS |

All bodies use the shared headers: `engine/CArray.h` (`FABLE_RETAIL_CARRAY_ORIGINAL_USER_SPECIAL_MEMBERS_PASS22`, the user-written copy
constructor both PDB type records give), the PASS32 physics-face-segment opt-ins, and the two VIRTUAL_MODEL class headers. No header is
edited and no declaration-only device is used: the vector copy body is visible and VC7.1 calls it out of line.

## Same-object evidence (one retail .obj = one TU)
- **Retail, contiguous.** 0x00A85F90..0x00A87140 is one run of `CIPhysicsFacesSegmentBase` / `CPhysicsFacesSegmentBranch` /
  `CPhysicsFacesSegmentLeaf` members (`rebuild/manifest/functions.tsv`). In order: 0x00A85F90 base `??_G`, 0x00A85FB0 / 0x00A85FD0 /
  0x00A85FF0 / 0x00A86030 Branch, 0x00A860F0 / 0x00A86100 Leaf, 0x00A86110 / 0x00A868C0 base statics, 0x00A86B10 Leaf ctor, 0x00A86B30
  Branch ctor, 0x00A86CD0 Create, 0x00A86E20 Leaf, 0x00A86EA0 base, 0x00A86F10 / 0x00A86F60 Branch, 0x00A87090 vector<unsigned short>
  copy, 0x00A870F0 CArray<unsigned short> copy, 0x00A87110 / 0x00A87120 / 0x00A87140 Leaf. The only other functions in the run are this
  TU's pick-any COMDATs (the vector / CArray copies, and the small template helpers in the gap after 0x00A86FB0). No function from
  another class or TU sits between them.
- **Ego_r.pdb, same order.** 0x00C093B0 `??_ECIPhysicsFacesSegmentBase` .. 0x00C09420 `??1CPhysicsFacesSegmentBranch@@MAE@XZ` ..
  0x00C09D00 Leaf ctor, 0x00C09D20 Branch ctor, 0x00C09F10 Create .. 0x00C0A140 `??_ECPhysicsFacesSegmentBranch@@MAEPAXI@Z`,
  0x00C0A1A0 `??_ECPhysicsFacesSegmentLeaf`. That is one module, in retail's member order (`ghidra_out/egor_pdb_names.tsv` 36145-36160).
- **Callers.** The exe has no direct call to 0x00A85FF0, 0x00A86B10 or 0x00A870F0 (capstone sweep of `.text`). They are the survivors
  this TU emitted. Every `delete` of a Branch goes through the `??_G`, which expands the destructor.

## Why the destructor shares the TU (measured)
The Branch ctor stores the vptr, so its TU emits the vftable and `??_G`. With 0x00A86B30 alone in a TU (the r01 draft `a1`, leaf
RELOCATION_MATCH), the `??_G` comes out as a 30-byte call to `??1`. vtgate2 reads BAD on slot 3 against retail's 79 bytes at 0x00A86F60.
Two probes:

| Probe | `??_G` | Leaf | vtgate2 |
|---|---|---|---|
| a2: destructor as an `inline` body in the TU | 30 B (`??1` emitted out of line) | RELOCATION_MATCH | BAD |
| a3: destructor defined out of line in the same TU | 79 B, comdat sha 4348e94c1319 | RELOCATION_MATCH | OK |

So the destructor's out-of-line definition belongs in the constructor's TU, as in retail. Alone, a3 would be a strong duplicate of landed
0x00A85FF0 (2026-11-27 R3), so this kit makes the destructor row the unit owner instead.

## 0x00A86B30 re-author (RULINGS Q5 step 1): shapes tried
fg stops at the first match, so each shape below was graded on its own.

| Shape | Result |
|---|---|
| (a) plain `clear()` on the shared headers (STLport `erase(begin(), end())`; the POD copy folds to finish = start) | RELOCATION_MATCH |
| (b) `erase(begin(), end())` written at the call site | RELOCATION_MATCH |
| (c) `resize(0)` | DIFFER(486v409) |
| control: (a) + `FABLE_RETAIL_FACE_LEAF_CTOR_PASS33` (declared-only Leaf ctor) | DIFFER(367v409): this reproduces g49's figure |

g49's DIFF came from the declared-only Leaf constructor, not from `clear()`. Retail expands the Leaf ctor at both sites (vftable store,
then the inline CArray copy calling 0x00A87090). The kit uses (a). The leaf now relocates to
`??0?$vector@GV?$allocator@G@std@@@std@@QAE@ABV01@@Z` (0x00A87090) and no longer to the CArray spelling.

## Tables
- `delete ??0?$CArray@G@@QAE@ABV0@@Z 00a87090` (the line RULINGS Q5 calls wrong) and `add ... 00a870f0` (witness the new row).
  The pk_all copy of `??0?$CArray@G@@QAE@ABV0@@Z` that every unit object emits is now EQ at 0x00A870F0 (19 B, comdat sha b7bae635b798 in
  every object).
- `replace ??_ECPhysicsFacesSegmentBranch@@UAEPAXI@Z -> ...@@MAEPAXI@Z` at 00a86f60. Both PDBs give the protected `MAE`: Ego_r 0x00C0A140,
  FableWin 0x033E3F50, Ego_d `??_G...MAE`. This is the coordinator's second requirement: one PDB name for the `??_G` everywhere.
- self_symbols: 0x00A85FF0 / 0x00A86F60 respelled to MAE (RENAMED.tsv feeds the census); new lines for 0x00A86B10 / 0x00A870F0.
- Residual census: 0 after `RESIDUAL_OK.tsv`. The two hits on `~CPhysicsFacesSegmentBranch` are the self-contained behaviour tests of
  0x00A85FF0 / 0x00A86F60. They model the class locally and link no row object.
- Manifest: 0x00A870F0 functions.tsv line and boundary-starts line (BOUNDS.tsv); 0x00A86B10 relabelled from `FUN_00a86b10`. The
  manifest-gaps line of 0x00A87090 stays, as for the other 3,705 landed gap rows.
- Oracle name of 0x00A86F60 respelled to the house form `` `scalar deleting destructor' `` (spaces, as 0x00BBBBA0). This clears vland's
  non-blocking STANDIN_LEAF warning.

## Gates (`logs/`)
| Gate | Result |
|---|---|
| Strict headers + strict leaf | 5 / 5 RELOCATION_MATCH, test PASS (owner + 4 thin rows; recheck `--with-includers`) |
| Byte purity | no `__asm` / `naked` / `_emit` |
| pk_all `--leaf` | 0 gained NEQ (EQ 35); HEAD's NEQ copies in the three owners' objects are gone |
| vtgate2 | 5 / 5 objects OK (Base, Branch, Leaf tables; HEAD had three truncated BAD tables in 0x00A86B30) |
| Row link (one object per TU) | 0 new LNK2005 against definers 0x0063EC80, 0x00A85F90, 0x00A87090 |
| Owner link | 0 gained; HEAD's three owner objects had 2 LNK2005 lines between themselves (two strong `??1...UAE` bodies), gone |
| Residual binders | 0 |
| Tracker | 5 moves == EXPECTED_MOVES |

Tracker moves:
- 0x00A85FF0 agree_unverified -> agree_pdb
- 0x00A86F60 rtti_conflict -> agree_pdb
- 0x00A86B10 and 0x00A870F0: - -> agree_pdb
- 0x00A87090 split_pdb_multi -> split_fixable. The wrong CArray spelling leaves; the placeholder `??0CElement12_00a87090@@QAE@ABU0@@Z`
  (witness 0x00F3FAA0, below) remains.

## land_check.sh fork (differences from pass 33 g61)
- PK_DEBT from g45, applied to new rows and owners. It is unused here.
- `onetu`: one object per translation unit in both links. A thin row and its parent, or two thin rows of one parent, are one TU
  (GOTCHAS 2026-11-24 Option S line). Without this the links would count the unit's strong `??1` / `??0` twice.

## Not done here (follow-ups)
- 0x00F3FAA0 still binds `??0CElement12_00a87090@@QAE@ABU0@@Z` at 0x00A87090 (RULINGS Q5 step 3). It is a placeholder
  vector<vector<unsigned short>>-style push_back family (`CRetailVector_CElement12_00a87090`). It is an STL family respell, not part of
  this unit, so 0x00A87090 stays split_fixable until then.
- The behaviour tests of the owner and the in-place thin rows are HEAD's self-contained models (unchanged). The new rows' tests:
  0x00A870F0 exercises `engine/CArray.h`'s copy; 0x00A86B10 is a model.

## Landing
`KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_advisor_work TAG=adv land_followon.sh r01 ...`. It touches only the five
CPhysicsFacesSegment rows' files. It is independent of the other agent's batch A table lines, but rerun the kit's land_check on the landing
HEAD.
