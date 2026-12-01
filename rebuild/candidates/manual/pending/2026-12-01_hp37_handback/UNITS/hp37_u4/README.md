# Unit hp37_u4 = unit 009a6610 (item 3, F567-2, carries F559-5; HEAD 6a897337fb, base lhp37b)

## Rows (3)
- **0x009A6610 CSystemManager::Initialise.** The self is unchanged (`?Initialise@CSystemManager@@QAEJABVCSystemManagerInit@@@Z`; the `// Leaf:` line now spells it in full).
  - The row-local CDriveManager is dropped for engine/CDriveManager.h's PATH class. No other row-local class changed (diff orig/ rows/).
  - The callee becomes the Ego_r + FableWin `?Initialise@CDriveManager@@QAE?AW4ESystemCode@@PAVCSystemManager@@@Z`, which is 0x009E4AD0's landed self.
- **0x009A6E80 -> `??_GCDriveManager@@UAEPAXI@Z`.** FableWin; the Ego_r `??_E` twin also matches under --fold-eg.
  - Before: the free `__fastcall` stand-in `?CDriveManager_scalar_deleting_destructor@@YIPAXPAVCDriveManager@@HI@Z`.
  - Now: the compiler-generated deleting destructor of the PATH class.
  - The helper `MakeOne_009a6e80()` constructs the class. It has a unique name, so the object has no shared strong `?MakeOne@@YAPAXXZ` (the BRIEF's 539-row debt), as in the landed `MakeOne_<addr>` rows.
- **0x009E4D90 -> `??1CDriveManager@@UAE@XZ`** (FableWin + Ego_r). Before: `??1T@@QAE@XZ`.
  - Body: `CDriveManager::~CDriveManager() { }`. The base dtor is inline and empty (FABLE_RETAIL_SINGLETON_INLINE_DTOR, the landed 0x009A6B70 form).
  - That compiles to retail's `mov [ecx],0x0129AFEC ; ret`.

## Header (HEADERS/, HEADERS_u4.diff)
- engine/CDriveManager.h gets `FABLE_RETAIL_CDRIVEMANAGER_INITIALISE` in the PATH branch.
  - It adds one public declaration, `ESystemCode Initialise(CSystemManager*)`, the 0x009E4AD0 spelling. It is add-only and changes no layout.
  - Started from the 6a897337fb copy. pin_asserts: 0 to pin.
- Includers: 7 rows (includers/CDriveManager.txt).
- Equiv: 0 real differences; the token tree flags 7 / 7 (equiv/).

## Gates (evidence/)

**vland.** HEAD v new, overlay on the new side only (vland/vl_u4b_*).
- Non-strict: RELOCATION_MATCH 3/3 on both sides.
- Strict: 0x009A6E80 and 0x009E4D90 go from HEADER_POLICY to RELOCATION_MATCH.
- 0x009A6610 stays HEADER_POLICY. Its SHARED_HEADER_AVAILABLE warns go 11 -> 10: the CDriveManager warn is gone, and the init-struct views are unchanged HEAD debt.
- The unit's warn total goes 12 -> 10.

**objcmp.** Leaves are raw-equal: 998 / 30 / 7.
- 0x009A6610 changes only the callee spelling and the vftable slot. It also gains pick-any copies of the class / base template ??_G, ??_7, ??0 and ??1.
- No strong symbol is gained apart from the selves and `?MakeOne_009a6e80@@YAPAXXZ`.

**.drectve:** EQUAL 3/3.

**pk** (--tsv --merge-anon --fold-eg --leaf=<self> --addrs pk/addrs_u4.tsv): no NEQ on either side.
- `??_GCDriveManager` reads EQ at 0x009A6E80 from 0x009A6610's object.
- The base `??_G?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@UAEPAXI@Z` reads EQ at 0x009A6B70 from all three objects.
- The other gained copies read NOADDR leaf=n reach=n: base ??0 / ??1, ??0CDriveManager, Set / Get.
- No table line or self binds a gained copy's name (grep), so NF532-4 is not triggered.

**NF532-3 census** (census/emitters.txt, census_nm.txt): llvm-nm of the 24 compiled HEAD rows that name CDriveManager.
- No HEAD object defines `??_GCDriveManager`, `??_ECDriveManager` or `??1CDriveManager`.
- Only 0x009A6B70 defines the base ??_G.

**Vftables** (table/pairs_diff.txt):
- 0x009A6610: ??_7CDriveManager slot 0 goes from the stand-in `?v00@CDriveManager@@UAEXXZ` to `??_ECDriveManager` (-> 0x009A6E80). The object also gains the base ??_7 (slot 0 `??_E` base -> 0x009A6B70).
- 0x009A6E80 gains both ??_7.
- 0x009E4D90 drops `??_7T@@6B@` (no table line) and gains the base ??_7.
- Its leaf pair 0x0129AFEC goes from `??_7T@@6B@` to the base ??_7, which is already tabled under 0x009A6B70.

**Definer link** (EXPECT.txt stated first; the extras are the 21 other CDriveManager rows): 0 duplicates added.
- Both sets carry the same HEAD duplicate, `?GetDriveFromPath@CDriveManager@@AAEGPBG@Z` (0x009E4DA0 / 0x009E4C70). That is HEAD debt and outside this unit.
- Control: +1, exactly `??1CDriveManager@@UAE@XZ`.

**name_gate** (S sandboxed, base lhp37b):
- 0x009A6E80 and 0x009E4D90 go FAIL(3) -> PASS.
- 0x009A6610 goes FAIL(25) -> FAIL(23); the remaining failures are callees outside this unit (ng/SUMMARY.txt).

**Layout** (repo layout/laymove.py, `complete`): 0x009A6610 CDriveManager sizeof 8 = 8 SAME_OFFSET.
- 0x009A6E80 and 0x009E4D90 touch no data member (layout/NO_MEMBER.tsv; 0x009E4D90 writes only the vptr at +0).

**Table** (table/): witness501s control on HEAD reproduces 31 / 31. derive on new finds 2 leaf adds and 2 slot adds.
TABLE_CHANGES:
- Replace the Initialise stand-in line with the PDB spelling (same target 0x009E4AD0, witness 0x009A6610).
- Add `??1CDriveManager@@UAE@XZ` 009e4d90, witness 009a6e80. Its target's self is respelled in this unit.
- Add slot `??_ECDriveManager@@UAEPAXI@Z` 009a6e80, witness 009a6610. ??_E folds to ??_G, and the target is respelled in this unit.
- Add slot `??_E?$CTBaseSingletonNoDefaultAlloc@VCDriveManager@@@@UAEPAXI@Z` 009a6b70, witness 009a6610. The target's self is already the folded ??_G spelling.
- apply_table --dry: misses 0, multi-target 21 = 21.

**Census of old spellings** (census/old_spellings_text.txt): the Initialise stand-in, `CDriveManager_scalar_deleting_destructor` and `CDriveManager_dtor` appear only in:
- the one table line;
- the unit's HEAD sources;
- the self-contained HEAD tests.

**Hash-keyed lists:** 0 lines.

**T3:** 3 pull_and_restore (T3_PULL.tsv: 0x0099B510 x2, 0x009C0E50 named as a binder). No line names a unit row.

**Tracker** (sandbox base = coordinator base, 0 diffs; trkdiff.txt):
- 0x009E4D90 standin -> agree_pdb.
- 0x009A6E80 rtti_identified -> agree_pdb.
- 0x009E4AD0 split_fixable -> agree_pdb. This closes the split; the stated expectation was "narrows or closes".
- 0x009A6B70 is unchanged in status and gains spellings.
- agree_pdb 32,652 -> 32,655; 0 NEW_SPLIT.
- self_symbols.tsv has no 0x009E4D90 line (SELF_SYMBOLS applied 2 of 3; the tracker read the Leaf line). The lander adds it.

## Tests and locks
- The three HEAD tests (orig/*_test.cpp) are self-contained models: they never include or link the row. They are left unchanged, and vland ran them with the new rows.
- 0x009A6E80's test still models the old free stand-in. It is a follow-up, not a gate.
- Locks were taken at 6a897337fb with the marker absent, and are released at hand-back.
