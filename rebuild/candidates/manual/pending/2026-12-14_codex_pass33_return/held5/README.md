# The five held rows of Codex pass 33: review, staging and gates (2026-12-14)

Scope (owner, via the coordinator): get the five rows Codex held for review ready to land, and report. Nothing here is landed: no file under
`rebuild/include`, `rebuild/src`, `rebuild/tests`, `rebuild/oracles`, the catalog or the manifest was changed. The staged change sets are in
scratch (`$S/held5/stage/<unit>/`, exact files and sha1 in `units/<unit>/FILES.tsv`); `tools/restage.sh` rebuilds all four from the Codex
extract and reproduces every sha1. Nothing from the Codex package was run.

## Result

| Unit | Rows held | Staged rows | State | What is left |
|---|---|---:|---|---|
| headunit63 (tc_look.obj) | 0x00752B00 SetHeadLooking | 2 (owner 0x00752B00, thin 0x00751FC0) | **ready** | landing only |
| deedunit63 (tc_trespasser.obj) | 0x007BB1F0 FrameUpdate | 2 (owner 0x007BB1F0, thin 0x007BADD0) + 2 companion respells (0x007BB660 required, 0x00700780 optional) | **ready** | landing only; three follow-up caller respells (NAME_FIXES.tsv) |
| allocatorunit63 (lib_memory_allocator_variable_size.obj) | 0x00A64EF0 RemoveFromTree | 6 (owner 0x00A64EF0, thin 0x00A64680 / 0x00A646E0 / 0x00A64740 / 0x00A64910 / 0x00A64E70) | **ready, with a correction to Codex's names** | landing; one manifest line; one header line; a file rename |
| eventunit63 (libpk, no PDB) | 0x00C20720 CheckState, 0x00C213C0 UpdateTrackedParameters | 55 (unit 26 + 23 landed window rows + 6 callers) | **ready after the owner's ruling of 2026-12-14**: see `EVENTUNIT63.md` (the section below is the state before the ruling) | the relocation-reader patch in `relocfix/`, then landing |

**Correction found (allocatorunit63): Codex's two rotation names are swapped, and so is the landed row.** Retail 0x00A64680 is `RotateLeft`
and 0x00A646E0 is `RotateRight`. The row landed today at 0x00A646E0 is named `RotateLeft`, and Codex kept that name and called the new
0x00A64680 `RotateRight`. Evidence, three independent sources (`evidence/ROTATION_FIRST_READ.tsv`, `evidence/ADDRESS_PROOF.tsv`):
- Ego_r.pdb `RotateLeft` (ego_r.exe 0x00C06600, 84 B) is instruction-identical to retail 0x00A64680, and Ego_r `RotateRight` (0x00C06660)
  to retail 0x00A646E0. Crossed, the similarity drops to 0.77.
- Both PDB builds' `RotateLeft` read `node+4` first, and Ego_r.pdb names that member `PRightChild` (`+0x10` is `PLeftChild`): taking the
  right child first is a left rotation. Retail 0x00A64680 reads `+4` first, 0x00A646E0 reads `+0x10` first.
- The Ego_r object order (RotateLeft index 10, RotateRight index 11) equals the retail address order, as it does for the other four
  members. The one retail call (0x00A64910+0x106, to 0x00A646E0) is the red-black delete case that right-rotates the sibling, and
  FableWin's unoptimised `RemoveFromTreeFixup` makes its calls in the order RotateLeft, RotateRight, RotateLeft on that path.
The staged set swaps the two identifiers in the owner, the thin rows, the tests and the file names. No byte changes.

## Membership (condition 2 of the Option S rule: two sources that the members share one retail .obj)

| Unit | FableWin.pdb object | Ego_r.pdb object | Met |
|---|---|---|---|
| headunit63 | `debug\tc_look.obj` (indices 81, 38) | `release\tc_look.obj` (28, 42) | yes |
| deedunit63 | `debug\tc_trespasser.obj` (14, 12) | `release\tc_trespasser.obj` (2, 8) | yes |
| allocatorunit63 | `.\Debug\lib_memory_allocator_variable_size.obj` (48, 50, 52, 55, 51, 54) | `.\Release\lib_memory_allocator_variable_size.obj` (10, 11, 12, 13, 26, 27) | yes |
| eventunit63 | none | none | **no**: libpk has no compiland in any PDB (see its section) |

Object, index, debug-build address and size per member and per PDB: `evidence/ADDRESS_PROOF.tsv`.

## Each name belongs to its address (not only to the object)

`tools/addrproof.py` compares the retail body at each address with the body the PDB gives that decorated name in `ego_r.exe` and
`FableWin.exe` (the two PDB builds are on disk): masked instruction similarity, the ordered sequence of callee names, and the `ret N`
operand. Retail callee names come from the catalog, PDB-build callee names from that PDB.

| Address | Name | Ego_r body v retail | FableWin (unoptimised) | Other |
|---|---|---|---|---|
| 0x00751FC0 | `?IsWithinYZHeadRange@CTCLook@@AAE_NM@Z` | 0.59; same fields (`[this+0x14]` then `+0x34`, `+0x38`); `ret 4` | `ret 4` | only retail caller is 0x00752B00+0xDF; Ego_r SetHeadLooking calls it first too |
| 0x00752B00 | `?SetHeadLooking@CTCLook@@AAEXM_N0MM@Z` | callee sequence equal, 6 of 6 (IsWithinYZHeadRange, CentreHead, GFGetSignedAngleDifference x2, ChangeHeadAngleXY, ChangeHeadAngleYZ); `ret 0x14` x3 | retail callees are a subsequence of its 39; `ret 0x14` | landed caller 0x007530D0 already binds this spelling |
| 0x007BADD0 | `?GetDeedType@CTCTrespasser@@ABE?AW4EOpinionDeedType@@J@Z` | **identical** (44 B) | `ret 4` | called twice from 0x007BB1F0, as in Ego_r |
| 0x007BB1F0 | `?FrameUpdate@CTCTrespasser@@UAEXXZ` | callee sequence equal, **35 of 35** | `ret 0` | vftable slot 9 in retail and in ego_r.exe, after `HasFrameUpdate`, before `CTCBase::BulletTimeFrameUpdate` |
| 0x00A64680 | `?RotateLeft@...@@IAEXPAVCMemoryArea@1@@Z` | **identical** (84 B) | reads `+4` first | no retail reference at all (not called, not in a table) |
| 0x00A646E0 | `?RotateRight@...@@IAEXPAVCMemoryArea@1@@Z` | **identical** (84 B) | reads `+0x10` first | one retail caller, 0x00A64910+0x106 |
| 0x00A64740 | `?InsertFixup@...@@IAEXPAVCMemoryArea@1@@Z` | 0.97 (464 v 477 B); `ret 4` | `ret 4` | called only from 0x00A64E70 (InsertIntoTree), as in Ego_r |
| 0x00A64910 | `?RemoveFromTreeFixup@...@@IAEXPAVCMemoryArea@1@PBVCDeletedNodeChildInfo@@@Z` | 0.15 (Ego_r inlines every rotation, retail keeps one call); `ret 8`, the only tree method with two arguments | `ret 8` | the only callee of 0x00A64EF0, as `RemoveFromTreeFixup` is the only callee of Ego_r `RemoveFromTree` |
| 0x00A64E70 | `?InsertIntoTree@...@@IAEXPAVCMemoryArea@1@0@Z` | 0.94 (122 v 122 B); callees equal; `ret 8` | `ret 8` | landed caller 0x00A650F0 already binds this spelling |
| 0x00A64EF0 | `?RemoveFromTree@...@@IAEXPAVCMemoryArea@1@@Z` | 0.93 (305 v 303 B); callees equal; `ret 4` | `ret 4` | landed callers 0x00A65060, 0x00A65390 already bind this spelling |
| 0x007BB660 (companion) | `??$GetAllThings@VCThingAICreature@@V?$list@...@CThingSearchTools@@QBE...` | 0.66; `ret 8` | `ret 8` | the 7th callee of FrameUpdate in retail and in Ego_r |
| 0x00700780 (companion) | `?AttachOpinionSource@COpinionReactionManager@@QBE_NAAVCThing@@ABVCCharString@@PAPAVCTCOpinionSource@@@Z` | 160 v 160 B, callees equal; `ret 0xC` | `ret 0xC` | landed caller 0x00682810 already binds this spelling |

`evidence/NAMES_3units.tsv` lists every relocation of every staged row (column `pdb`: E = Ego_r, F = FableWin, D = Ego_d name set). All the
bindings the units add or change are in both PDB sets. Of the others, three data symbols are in the Ego_d set only, the `CVectorMap`
`LowerBound` instance is in no set under this spelling (the table already binds it this way), and the companion 0x007BB660 binds a
`std::list::push_back` instance that is in FableWin only. `CHECK` in that file is not a failure: it marks a target where older landed
callers bind a stand-in spelling beside the unit's one (shared targets such as `CBaseIntelligentPointer` and `CCharString`), which is
naming debt that exists at HEAD.

## Gates run on the coordinator's tree (HEAD 4643ffbeaf, replayed header tree `$S/v33/include` as overlay)

The gates ran on 4643ffbeaf. `rebuild/include`, `rebuild/src`, `rebuild/tests`, `rebuild/oracles`, `rebuild/manifest` and the catalog are
unchanged between that commit and 12786c63e3 (`git diff --stat`, empty), so the results hold there.

A symlink sandbox root (`tools/mkroot.sh`: real copies of the catalog, oracles and manifest only) holds the staged files, catalog entries,
oracle lines and one manifest line; the repo itself is untouched. Grades use `recheck.py --with-includers` + `vland.py --recheck-landed`.

| Gate | headunit63 | deedunit63 | allocatorunit63 | Evidence |
|---|---|---|---|---|
| Grade, strict headers + strict leaf | 2 / 2 RELOCATION_MATCH | 0x007BB1F0 RELOCATION_MATCH, 0x007BADD0 MATCH; companions 2 / 2 RELOCATION_MATCH | 3 MATCH + 3 RELOCATION_MATCH | `evidence/GRADE_3units.log` |
| Test, repo contract | 2 PASS | 4 PASS | 6 PASS | same |
| HEAD baseline of the replaced rows | 0x00751FC0 RELOCATION_MATCH | 0x007BADD0 MATCH, 0x007BB660 / 0x00700780 RELOCATION_MATCH | 0x00A646E0 / 0x00A64740 MATCH, 0x00A64910 / 0x00A64E70 RELOCATION_MATCH: every row grades as before | `evidence/GRADE_head_baseline.log` (under strict headers all six replaced rows are HEADER_POLICY at HEAD, and four are LEAF_MISMATCH under strict leaf; the staged rows clear both) |
| Purity (`crawl/purity.py`) | genuine x2 | genuine x4 | genuine x6 | no `__asm`, `naked`, `_emit`, `volatile`, `__forceinline` in any staged file |
| pk_all, every copy of every object | 8 EQ, 18 NOADDR, 0 NEQ | 43 EQ, 129 NOADDR, 0 NEQ (HEAD's 0x007BB660 object has one NEQ copy, `IsIncludedInThingScans` 33 v 36 B; the new one has none) | 30 EQ, 6 NOADDR, 0 NEQ | `evidence/PK_ALL_3units_new.tsv`, `PK_ALL_head.tsv`; no NOADDR copy is reachable from a leaf |
| No duplicate strong definition | each object's strong definitions are exactly the unit's members, each EQ at its own address | same | same | checked by symbol inspection (pk `strong` lines) and a grep of `rebuild/src/compiled` for other definers (only the rows the unit replaces); **no full link was run** |
| s_unit_check `--objdir` | OK, DEF checked | OK, DEF checked | OK, DEF checked | `evidence/S_UNIT_CHECK_3units.log` (322 checked; the 3 FAIL and 2 UNCHK lines are HEAD's own) |
| `recheck.py --with-includers` on each owner | includer 0x00751FC0 graded | includer 0x007BADD0 graded | 5 includers graded | the final runs were made this way |
| vftables (vtgate2) | none emitted | 2 template vftables, GATE2 OK (the `??_G` copies are EQ) | none emitted | run on the 0x007BB1F0 and 0x007BB660 objects |
| Names against the tables | 0x00751FC0 self QAEJM -> AAE_NM | selves 0x007BADD0, 0x007BB660, 0x00700780 respelled | 0x00A646E0, 0x00A64740, 0x00A64E70 respelled; two stale binding lines removed | `units/<unit>/TABLE_EDITS.tsv` (what the lander's table step would write, emulated on the sandbox) |
| Tracker (naming_status, HEAD v sandbox) | 0x00751FC0 agree_unverified -> agree_pdb; 0x00752B00 new agree_pdb | 0x007BADD0 agree_unverified -> agree_pdb; 0x007BB1F0 new agree_pdb; 0x007BB660 standin -> agree_pdb | 0x00A646E0, 0x00A64E70 split_fixable -> agree_pdb; 0x00A64740 agree_unverified -> agree_pdb; 0x00A64680 new agree_pdb | `evidence/EXPECTED_MOVES_3units.tsv`: 9 moves, all to agree_pdb, no new split |
| Landed callers of the members | 0x007530D0 | 0x006CA400, 0x00784260, 0x00890A20, 0x00682810 | 0x00A65060, 0x00A65390, 0x00A650F0 | `evidence/GRADE_callers.log`: 8 / 8 RELOCATION_MATCH PASS at HEAD and with the units staged; the only difference is that 0x007530D0 loses its RELOC_NAME warning |

## What the coordinator does to land each unit

Common: stage `units/<unit>/FILES.tsv` (scratch paths in its last column) through the in-place route with the unit's catalog entries
(`units/<unit>/CATALOG.tsv`; thin rows keep their own Leaf, test and catalog entry; no CompilerFlags, the rows use the default /O2 /Oy /W3),
cut the oracle lines for the new addresses, apply `TABLE_EDITS.tsv`, write `EXPECTED_MOVES` from `evidence/EXPECTED_MOVES_3units.tsv`, and
keep one object per unit in link and census sets.

- **headunit63.** New catalog entry and oracle line for 0x00752B00 (757 B). Replace the source and test of 0x00751FC0. No header change
  beyond the pass 33 batch. No caller to respell. Label fix: 0x00752B00 is still labelled `CTCLook_UpdateHeadDirection`.
- **deedunit63.** New catalog entry and oracle line for 0x007BB1F0 (960 B). Replace the source and test of 0x007BADD0. Land the
  0x007BB660 respell in the same batch (required: the owner's object emits that template instance, and without the respell the address goes
  standin -> split). The 0x00700780 self respell is staged too and is optional (the address is split_fixable at HEAD and stays so until its
  three other callers are respelled: NAME_FIXES.tsv). Two edits made here on top of Codex's files: the owner no longer carries the
  test-only `#ifndef FABLE_TEST_TRESPASSER_DECLARATIONS` guard (the two tests now carry the owner's defines and includes instead), and the
  0x00700780 test prints `00700780_TEST PASS` (it printed a line the catalog pattern does not match). Codex's constructor respells
  0x006C54C0 / 0x006C5410 are not referenced by FrameUpdate and are not part of this set.
- **allocatorunit63.** New catalog entries and oracle lines for 0x00A64680 (84 B, MATCH) and 0x00A64EF0 (305 B); a new oracle name for
  0x00A646E0 (`RotateRight`). 0x00A64680 has **no manifest line**: it lies inside the code `manifest-gaps.tsv` records after 0x00A64590
  (padding before and after it checked), and the grader reports OUTSIDE_MANIFEST until `units/allocatorunit63/MANIFEST.tsv` is applied.
  Rename the landed files `CMemoryAllocatorVariableSize_RotateLeft_00a646e0{,_test}.cpp` to `..._RotateRight_00a646e0...` (`REMOVE.txt`;
  the catalog entry in `CATALOG.tsv` already names the new files). One header line, `units/allocatorunit63/HEADER.diff`: the PDB member
  `IsNodeBlack` replaces Codex's stand-in static `IsBlackArea`. It sits inside the existing `FABLE_RETAIL_ALLOCATOR_REMOVE_TREE_PASS32`
  opt-in, which no landed source or test defines, and the six member bodies are byte-identical with either helper. `IsNodeBlack` is in
  FableWin.pdb only (release inlines it everywhere), so it is a one-PDB name. The variant with Codex's static helper graded the same
  (first block of `GRADE_3units.log`) but is no longer staged; leaving out the `IsNodeBlack` step of `tools/restage_edits.py` restores it.
  Labels: 0x00A64680 has no label line yet (add `CMemoryAllocatorVariableSize::RotateLeft`), and the label, catalog name and manifest
  name of 0x00A646E0 change from `RotateLeft` to `RotateRight`.

## eventunit63 (CSoundEvent): what the evidence says, and what blocks it

**Bytes and tests are not the problem.** Codex's 26 files grade on repo tools exactly as staged: 26 of 26 RELOCATION_MATCH with the test
PASS under strict headers and strict leaf (`evidence/GRADE_eventunit63.log`), s_unit_check OK with DEF checked for all 26
(`evidence/S_UNIT_CHECK_eventunit63.log`), purity genuine, and with the table lines emulated every copy is EQ (673) or an unreachable
NOADDR (26, one `LHA::CVector` constructor per object). The owner uses `#pragma auto_inline(off)`, which 1,827 landed rows already use.

**There is no object-file record anywhere, and no name record either.**
- The three PDB name sets and the two PDB object tables hold no libpk compiland at all (0 hits for the class, its methods, `PKC*`,
  `PhysicalPlayer` / `VirtualPlayer`; the PDB files themselves hold no `libpk` path).
- GameCODA 2.10 is not the source: its libraries hold no such class (the only hits are the exports `_MigrateSoundEvents@0`), and
  EXTRA_RULES (2026-11-08) already records that libpk is Lionhead in-house code compiled with the game's own compiler.
- FSE and EgoCore: 0 hits. Retail `__FILE__` strings name `.\CInstance.cpp`, `.\CInstanceManager.cpp`, `.\CSystem.cpp`, `.\CFrame.cpp` and
  the `PKC*` files, but none is referenced from 0x00C20720..0x00C21D30 (`tools/strrefs.py`). So the class name `CSoundEvent` itself is
  descriptive.

**What the retail image does show (one source, structural). None of it proves one object; it is consistent with one.**
1. Callee-first order with no exception. In the window 0x00C20720..0x00C21D30 (49 manifest starts) there are 115 direct call edges between
   its functions and **none goes forward** (caller address below callee address). VC7.1 /O2 emits a translation unit's functions callee
   first: the two PDB-proven objects used as controls show the same (tc_look.obj 0 forward of 25; the allocator object 1 of 35, an inline
   base constructor), and the Ego_r object order of the allocator's tree methods is callee first while FableWin's is source order. The
   first forward edges out of the window are `Stop` -> 0x00C21F30 and `Play` -> 0x00C22100, and its calls into 0x00C25xxx / 0x00C34xxx all
   go forward, so the order is per object, not whole-program (`evidence/EVENT_CALL_DIRECTION.txt`). Limits: this bounds the top of the
   window only (a forward edge needs an object boundary between caller and callee; nothing marks the bottom, and 0x00C213B0 calls
   0x00C206E0 just below it), and two adjacent callee-first objects where the later only calls the earlier would look the same.
2. The class's vftable (12 slots at 0x012B3674, after 12 `_purecall` slots of its abstract base) is stored by the constructor
   0x00C21BA0 and the destructor 0x00C207F0, both in the window, and 11 of its slots point into the window (0x00C20FD0, 0x00C20FE0,
   0x00C20FF0, 0x00C21000, 0x00C21010, 0x00C212F0, 0x00C21310, 0x00C21330, 0x00C21360, 0x00C21380, 0x00C213B0). Slot 0 is a 4-byte
   accessor at 0x00C21D50, the first function after the window: the shape of an in-class inline, which the compiler emits after a unit's
   written functions.
3. Register knowledge inside the window. 34 landed rows in the window already carry their own `CheckState` body to reproduce their
   bytes (Codex's `CHECKSTATE_REPLACEMENTS.tsv`; a grep finds 31 that spell it `CSoundEvent::CheckState`, with comments such as
   "retail compiles it above its callers"), and Codex measures 0x00C213C0 at 415 B only with
   `GetMode` and `CheckState` in its unit (419 B with declarations only) and 25 of the 26 members changing when compiled alone
   (its `DECLARATION_ONLY.tsv`; not remeasured here). The staged unit's object defines only the 26 members as strong functions (pk_all) and still
   matches all 26, so nothing in them depends on the body of a function outside the window.
4. The method names can be anchored: `Describe` (0x00C21040) prints `EventId(`, `Priority=`, `State='`, `Waiting for data`,
   `Waiting for physical player`, `Waiting for memory`, `Playing using virtual player`, `Playing using physical player`, `offset(`,
   `loops(`, `Emitter ID = `, `3D(`, `2D(`, `base gain(`, `user gain(`. That supports the landed state names and one of Codex's renames
   directly: 0x00C20BE0 is called just before `offset(` and `loops(` are printed from its output, so `GetPlaybackPosition` fits better
   than the landed `GetLevel`.

**What blocks it.**
1. **The rule, and LTCG.** Condition (2) asks for two sources of same-object membership, and its fallback (retail-neighbour membership
   in the second PDB) still needs one PDB. libpk has none, so the rule cannot be met as written. The window also lies inside the range
   EXTRA_RULES line 28 gives for libpk (0xC08AE0..~0xC40000) with the note "LTCG static helpers with esi/edi/ebx register args", and
   landed rows in the window say so themselves ("as in retail's LTCG build" in 0x00C20CB0 and 0x00C21750; `ltcg_grade.py` exists for that
   gap class). If this code was built with /GL, a caller knowing what a callee preserves is whole-program knowledge and says nothing
   about object membership, and "one .obj" is not a claim the bytes can support. The 26 members do match as one ordinary /O2 unit with no
   /GL, and nothing in them needs a body outside the window, but that does not exclude /GL. So the question for the owner is not only
   "is structural evidence enough" but "for PDB-less libpk code that may be an LTCG build, is a co-compiled unit an accepted model".
2. **Names.** Codex renames or relabels 21 landed rows. Clear improvements over placeholders that CLAUDE.md does not allow in landed code:
   `CUnprovenStateObject_00C20720::IsState5_00C207A0` / `IsState6_00C20F20` / `IsState5_00C20F40`,
   `CThemeDisplay_00c21a20::ActivateThemeDensityDisplay`, `Thiscall_CreatureOpinionUpdate`, `SetParam70`, and the propagated game labels
   on callees (`CSteeringGroup::RemoveAgent` at 0x00C29EE0, `CTCInventoryAbilities::AddLearnedExpression` at 0x00C21F30). The vftable also
   backs the `U` (virtual) letter Codex gives 0x00C21330 and 0x00C21360. The descriptive-to-descriptive changes (`GetLevel`,
   `ResetLevel`, `GetRecordFlag`, `MarkIfMatches`, the `CSoundChannel` -> `CStreamBuffer` and `CSoundPlayer` -> `CEventPlayer` type names)
   each need their basis checked before they replace a landed name; only `GetLevel` -> `GetPlaybackPosition` was checked here.
3. **Fourteen more rows.** Once 0x00C20720 has a real row, every landed row that carries its own strong `CheckState` body holds a copy
   that is not equal to it (3-byte and 12-byte stand-ins, one 140-byte one, against the real 43 bytes). There are 34 such rows, all in
   the window; 20 of them join the unit (its 21st landed member, 0x00C21A20, carries no copy); the other 14 (0x00C20850, 0x00C20880, 0x00C20920, 0x00C20950, 0x00C209C0,
   0x00C20A20, 0x00C20B00, 0x00C20B50, 0x00C20BB0, 0x00C20CE0, 0x00C20E80, 0x00C21040, 0x00C21560, 0x00C21780) need their body replaced by
   the declaration in the same landing. Codex's replacements are `respell/<addr>/` in its return. **Not staged or graded here.** Its
   EDIT_SCOPE also respells callers outside the window (0x00C10CD0, 0x00C11950, 0x00C12270, 0x00C12300, 0x00C12680, 0x00C239B0, ...): not
   graded here either.
4. **A reader problem that would write a wrong table line.** Symptom: row 0x00C20720 grades RELOCATION_MATCH PASS but carries a false
   `RELOC_CONFLICT: ?CheckState@CSoundEvent@@QAEXJ@Z -> 00c20727 here, 00c20720 in landed 00c20750`, and the table step emulated on the
   sandbox records `?GetActivePlayer@CSoundEvent@@... -> 0f390e24`, witness 00c20720 (`units/eventunit63/TABLE_EDITS_EMULATED.tsv`), an
   address that does not exist. 0x00C21310 and 0x00C21750 read `RELOC_UNCHECKED: no object block of the retail length (multi-block TU)`.
   Likely cause, not confirmed: the relocation reader selects the object block by length, and the unit object holds two 43-byte
   functions (`CheckState`, which also has a jump table, and `ResetPlaybackState` 0x00C21010). Codex reports the same and worked around
   it with `objdump --disassemble-zeroes`. The reader has to be fixed or the lines corrected by hand before this unit lands.

**Cheapest path.** (a) Put one question to the owner: for libpk code with no PDB, which may be an LTCG build, is a co-compiled unit accepted
on retail-image structure (callee-first order with no forward edge, vftable containment, no dependence on a body outside the window) in
place of the two-PDB same-object rule? (b) If
yes: fix the reader (4), take Codex's 26 files as staged, keep every landed descriptive name except the placeholders listed in (2) plus
`GetPlaybackPosition`, regrade Codex's 14 provider replacements and its caller respells, and land them together. (c) If no: the two rows
stay parked and nothing else changes, since the 21 landed members keep grading as they are.

## Files here

- `NAME_FIXES.tsv`: landed spellings proven wrong (address, old, new, evidence), with which are applied inside a staged set.
- `units/<unit>/`: FILES.tsv (staged path, sha1, lines, scratch location), CATALOG.tsv, TABLE_EDITS.tsv, and where they apply
  MANIFEST.tsv, HEADER.diff, REMOVE.txt. For eventunit63 the table file is `TABLE_EDITS_EMULATED.tsv` (tool output, with the bogus line).
- `evidence/`: the logs and tables named above.
- `tools/`: the scripts used (sandbox root, staging, grading wrappers, address proof, name check, table emulation, call direction,
  string references, restage). They read the repo, the retail exe and the two PDB-build exes; none writes to the repo.

## Not done

- Nothing is landed, and the header batch and the regrade of touched rows were taken back by the coordinator.
- eventunit63: the 14 provider replacements and the out-of-window caller respells were not staged or graded; only one of Codex's
  descriptive renames was checked against the retail strings.
- The three follow-up caller respells at 0x00700780 and the one at 0x01375550 (NAME_FIXES.tsv) were not staged.
- The explicit instantiation `template void CThingSearchTools::GetAllThings<...>` at the end of the deed owner was left as Codex wrote it;
  whether the implicit instance alone gives the same object was not tried.
