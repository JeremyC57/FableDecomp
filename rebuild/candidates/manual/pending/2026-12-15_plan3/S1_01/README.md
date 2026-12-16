# Plan 3 kit S1_01: the S1 pilot, sixteen owner rows below 0x00840000 take their PDB spellings (rows 0x0040135C..0x0041E61B)

Staged and gated; nothing landed. This is the PLAN3 S1 sweep pilot (N3, round 1; PLAN3 2026-12-16 addendum item 2). Built with
`naming_batch/respell_batch.py` (prep / build `--headers`) and gated by the shared kit gate (stub `land_check.sh`).
- **16 landed rows change** (all below 0x00840000), plus 3 tests and one shared header, `fable_language.h`.
- **Tables:** 16 `reloc_bindings.tsv` lines (10 delete, 1 rewitness, 5 add) and 7 `self_symbols.tsv` lines. Catalog, manifest and label edits
  for 2 rows.
- **16 tracker moves** (`EXPECTED_MOVES.tsv`): 15 kit addresses plus 0x012288B0.
- No row at or above 0x00840000, no K02 / K02b / n13 row, no K04-K07 row, no `N1_*` kit row, no excl10 / identity-screen / two-homes address.
- Gated on origin/FullDecomp (`logs/GATED_AT.txt`). The run ends with `KIT_S1_01_GATES_PASS` (`logs/land_check.log`).

## Pilot rate (PILOT.tsv: one line per kit address, 57 addresses)
Scope first. **39 of the 57 addresses are in N3's scope.** The other 18 are scoped out:

| scoped out to | addresses |
|---|---|
| N1 vftable family (B7 vft) | 6: 0x0122D06C, 0x0122E0FC, 0x0122E638, 0x0122F5A4, 0x0122F5AC, 0x0122F5D4 |
| N1 STLport | 5: 0x00411980, 0x004121D0, 0x0041971E, 0x00412D20, and 0x0040FEF0 (in the same file as 0x00412D20) |
| K06 (N1 groups; by owner row) | 3: 0x004082D0 (0x0040D350), 0x0099A920 (0x004016B0), 0x009E9390 (0x00412020 / 0x004120C0) |
| K07 (by owner row) | 1: 0x00406E30 (0x00406F70) |
| N2 GetDef family | 1: 0x00415890 |
| vft_coupled | 2: 0x00414F30 (class rename moves its `??_7`), 0x0041C760 (the self is a `??_G`) |

Over the 39 in-scope addresses:
- **15 PASS** (38 %).
- 8 FAIL after one build round: 0x00401296, 0x004012BC, 0x00403E40, 0x0041956C, the three 0x00414CE0 addresses (0x00414CE0, 0x00413590,
  0x013CAA68), and 0x0041DB84.
- 14 HELD, not built (each needs a header round, a port or a ruling).
- 2 not attempted.

Over the 23 attempted addresses, the rate is **15 / 23 = 65 %**. The 30 % tripwire reads the in-scope rate (38 %), so the pilot is above it.

| kind | pass / in scope | attempted | fail | held | not attempted |
|---|---|---|---|---|---|
| signature | 4 / 6 | 5 | 1 (0x0041DB84) | 1 | 0 |
| alias | 3 / 8 | 4 | 1 (0x0041956C, 6b) | 2 | 2 |
| classmove | 0 / 3 | 3 | 3 (0x00403E40 at 6b; 0x00414CE0 / 0x00413590 at objeq) | 0 | 0 |
| other | 6 / 19 | 8 | 2 (0x00401296, 0x004012BC) | 11 | 0 |
| data_other | 1 / 2 | 2 | 1 (0x013CAA68, with 0x00414CE0) | 0 | 0 |
| std_key_letters | 1 / 1 | 1 | 0 | 0 | 0 |

| route | pass / in scope | pass / attempted |
|---|---|---|
| respell_existing_model | 11 / 17 | 11 / 14 |
| header_test_first | 4 / 22 | 4 / 9 |

The respell route is cheap when the row's model already has the class: binder signatures, an enum through an MS forward enum, a free
function moved into its namespace, and a stand-in data name moved to the PDB datum. The failures come from four causes:
- CRT rows whose names collide with the CRT's own members (atonexit.obj);
- `CCountedPointer<T>` self ports whose caller units emit DIFFERENT referenced copies (step 6b, fix-at-once);
- an explicit instantiation that emits extra unreferenced COMDATs (objeq);
- a same-TU stand-in body elsewhere that keeps an old spelling alive.

The header_test_first lines mostly need an add-only declaration first, or an out-of-line copy of a header inline.

**Scope over all 46 S1 kit files** (from the TSV columns, no builds; `SCOPE_S1.tsv`): 1,759 addresses.
- **1,197 in scope (68 %)**.
- Scoped out: N1 STLport 272, N1 vftable 111, N2 GetDef 95, K06 31, vft_coupled 28 (by `??_G` / `??_E` target or a B7 owner row), K07 9,
  K05 6, K04 5, two-homes 5, identity 0 (the identity screen was already held out of the kit files).
- S1_01 scores 39 / 57 in scope on the same reading. The sweep stays mostly N3's own work, above the half-way tripwire.
- Caveat: many in-scope header_test_first lines will, like S1_01's, need a header round first.

## Changes
| row | was | now | proof |
|---|---|---|---|
| 0x0040135C (self) | `___setdefaultprecision` (C `__setdefaultprecision`) | `__setdefaultprecision` (Ego_r + FableWin; msvcrt.lib fp8.obj, which defines only that symbol, so a link that has the row never pulls the member); the test calls the new name | OBJEQ_RENAME |
| 0x00403DB0 (self) | `?Reset@CCountedPointer_00403630@@QAEXPAX@Z` (local count-block model) | `?Reset@?$CCountedPointer@VCFileInstaller@@@@QAEXPAVCFileInstaller@@@Z` (FableWin, one PDB): engine/CCountedPointer.h's Reset explicitly instantiated, the S2_CVR recipe (RELEASEDATA + DELETEDATA_DECL_ONLY) | LEAFEQ |
| 0x004067B0 (self) | `CEngineInternalPrimitiveBase_AddChildPrimitive` (propagated) | `?GetMaxSaveSlots@CUserProfileManager@@QBEJXZ` (Ego_r + FableWin), on engine/CUserProfileManager.h (SAVELIST): `return 0x32;` | OBJEQ_RENAME |
| 0x0040F4A0 (self) | `QAE` | `protected:` on the row-local STLport `_Deque_base::_M_initialize_map` (`IAE`; STLport 4.6.2 declares it protected). Ends agree_std | LEAFEQ |
| 0x004131D0 (self) | free `?Dest_val@@YIXPAUCStringRecord_004131d0@@@Z` on a local record | `??1CMainGameComponentInit@@QAE@XZ` (Ego_r + FableWin): the out-of-line destructor on engine/CMainGameComponentInit.h (both PDBs out of line at 0x004131D0) | LEAFEQ |
| 0x00415530 (self) | `?FableGetDefaultLanguageName_00415530@@YI?AVCCharString@@XZ` | `?GetLanguageFolder@NLocalisation@@YI?AVCCharString@@XZ` (Ego_r + FableWin; 0x0041A120 and its siblings already bind it). The declaration in `fable_language.h` moves into `namespace NLocalisation` (the row is its only landed includer; 4b: only kit rows differ). The test calls the new name | OBJEQ_RENAME |
| 0x00419270 (self) | free `CDisplayEngineInit(DisplayEngineState*)` | `??0CDisplayEngineInit@@QAE@XZ` (Ego_r + FableWin): the row-local model becomes the class with its constructor (no shared header defines CDisplayEngineInit) | OBJEQ_RENAME |
| 0x00412C70 (binder of 0x00410120) | `TransferBinaryIn(CMemoryDataInputStreamReader&)` | `?TransferBinaryIn@CActionInputControl@@QAEXAAVCMemoryDataInputStream@@@Z` (Ego_r + FableWin); the local reader converts to its base reference | OBJEQ_RENAME |
| 0x00418C3B (binder of 0x0041A2B0, 0x009E97B0) | `GetSoundDirectory()`; `CMemoryFile(path, long, ulong)` | `NResourceDirectoryNames::GetSoundDir()`; `CMemoryFile(path, FileAccessType, ulong)`, call `(FileAccessType)3` (Ego_r + FableWin) | OBJEQ_RENAME |
| 0x004175E5 (binder of 0x009ED190, 0x00AEBEA0) | `CConsole::Initialise(long, long, void*)`; `UninitialiseParticles()` (cdecl) | `Initialise(char, EInputKey, const CFontBank*)` with MS forward enum `EInputKey`; `NParticleEngine::Uninitialise()` (__fastcall; no arguments, same call). The bare second `// Leaf: Shutdown` line is removed | OBJEQ_RENAME |
| 0x00406E30 (binder of 0x009E4DA0) | `long CDriveManager::CreateDirectoryW(const CWideString&)` | `EDriveReturn` (MS forward enum), the `!= 1` compare on a `(long)` cast (Ego_r + FableWin) | OBJEQ_RENAME |
| 0x0041E61B (binder of 0x0041DB84) | `CManager::ShowErrorMessage(long)` | `ShowErrorMessage(ERRORMESSAGE_TYPE)` (global MS forward enum), the call casts its argument (Ego_r + FableWin). The address stays open: see 0x0041CFB2 below | OBJEQ_RENAME |
| 0x00413230, 0x00415E67 (binders of 0x0099A410) | stand-ins `?Dtor@CGame@@QAEXXZ` / `?Dtor@CNetworkServer@@QAEXXZ` | `CInitBaseClass::~CInitBaseClass()` by qualified name on engine/CInitBaseClass.h (`??1CInitBaseClass@@UAE@XZ`, Ego_r + FableWin; virtual through CBaseClass's virtual destructor) | OBJEQ_RENAME |
| 0x00404A80, 0x00405350 (binders of 0x013B7CD8) | stand-in data `?g_primitiveVTableOrData@@3PAEA` / `_g_FableImeEnabled_013B7CD8` | `extern NUISystem::CIME gIME;` (`?gIME@@3VCIME@NUISystem@@A`, Ego_d, **one PDB**); 0x00405350 reads its first member `enableIme_` (LoadIMESettings is a CIME static, so private access is allowed). Declaration only: neither object defines gIME or gains an initializer (Q1 condition). The 0x00404A80 test defines `gIME` | OBJEQ_RENAME |

Evidence: every target spelling was read from the PDB name sets through `naming_status.pdb_sets()`. It is Ego_r + FableWin unless marked:
FableWin only for 0x00403DB0 (one PDB), Ego_d only for 0x013B7CD8 (one PDB), and none for 0x0040F4A0 (an STLport name, agree_std).

Catalog / manifest / labels: 0x004131D0 becomes `CMainGameComponentInit::~CMainGameComponentInit` and 0x00415530 becomes
`NLocalisation::GetLanguageFolder` (CATALOG_EDITS Module, MANIFEST_RELABEL, LABELS). Their catalog names were stand-ins
(`Dtor_CCharStringBase_004131d0`, `MakeCCharString_English_00415530`), so without the relabel the tracker reads them catalog_standin.

## Gates (`logs/land_check.log`, run 5; runs 1-3 stopped or were changed as described, run 4 was stopped by me while 6b recompiled every row during a census-cache refresh)
| gate | result |
|---|---|
| header policy | 19 staged sources / tests, 0 gained warnings; HDR_AS_HEAD 7 rows (their row-local models are HEAD debt, unchanged in kind) |
| tables | 10 delete, 1 rewitness, 5 add, misses 0; multi-target symbols 44 -> 44, none new; self_symbols at 2+ addresses 1027 -> 1027 |
| 3d orphans | 13 symbols lose their last address; 2,129 landed candidate objects, all from the shared orphan cache; 0 orphans (run 1 found one, see Findings) |
| regrade | 16 / 16 MATCH or RELOCATION_MATCH with test PASS (strict headers + strict leaf) |
| 4b | 1 header includer, only kit rows differ |
| pk_all (step 5) | NEQ 0 gained (NEQ_AMBIG included); debt copies changed 0 |
| vtgate2 | 1 object with a vftable, 1 OK (no VT_ACCEPT) |
| 6b | strong-definition pre-check 0 clashes, 0 HEAD debt; selection changes 0; new-self check: 7 new selves, 118 candidate objects (13 compiled), 1 defines a self: 1 identical pick-any copy, 0 debt |
| rename / leaf equality | OBJEQ_RENAME for 13 rows; LEAFEQ for 0x00403DB0, 0x0040F4A0, 0x004131D0 |
| owner link 7b | 16 owner objects: rc 0, 0 LNK2005 / LNK1169 lines (HEAD 0) |
| tracker | 16 moves = EXPECTED_MOVES; no address gains a spelling outside it |

**LNK2005, kept apart from LNK1169.** The final owner link has 0 LNK2005 and 0 LNK1169 (HEAD 0 / 0). Run 3 still had 0x004012BC (`_atexit`) in the kit. That link logged
one LNK2005, `LIBC.lib(onexit.obj) : error LNK2005: _atexit already defined in 004012bc.obj`, plus its LNK1169, rc 145, against HEAD's
0 / rc 0. The gate did not count it as gained (it is a row-v-library clash, not a landed-object definer), but it is a real new clash, so
0x004012BC left the kit (T3_ADD).

**N1_TOOLS3 lines:**
- Debt copies changed: 0.
- No-home pick-any copies: 2 listed (unbooked, unreached: `logs/NOHOME_gained.txt`), 0 booked (no NOHOME_BOOK.tsv), 0 stopping.
- Orphan census: 13 symbols, 2,129 candidate objects (all cache hits), 0 orphans.

## Tracker moves (16)
- 13 split_fixable -> agree_pdb: 0x0040135C, 0x00403DB0, 0x004067B0, 0x00410120, 0x004131D0, 0x00415530, 0x00419270, 0x0041A2B0,
  0x0099A410, 0x009E4DA0, 0x009E97B0, 0x009ED190, 0x00AEBEA0.
- 0x013B7CD8 split_fixable -> agree_pdb (one PDB, Ego_d).
- 0x0040F4A0 split_unknown -> agree_std.
- 0x012288B0 standin -> agree_std. This is the `_$E2` atexit destructor of gIME. It was not in the kit. The build's tracker check measured
  the move (`FINDINGS.tsv` S1_01-4) once 0x013B7CD8's two stand-in data spellings left the table.

## T3
- **Fixed:** these lines can be struck once the kit lands (coordinator):
  - nf297 0x009E4DA0 (EDriveReturn);
  - nf293 0x009ED190 (CConsole::Initialise);
  - nf300 0x009E97B0 (CMemoryFile FileAccessType);
  - nf303 0x0041A2B0 and nf303 0x00AEBEA0 (the census "port" lines for those binders);
  - nf300 0x0041DB84, binder half only: 0x0041E61B now binds the PDB spelling, and the address stays open on the new line below.
- **Added (`T3_ADD.tsv`, 16 lines; gate step 8: T3_PORT_QUEUE lines added 16):**
  - FAIL: 0x00401296, 0x004012BC, 0x00403E40, 0x0041956C, 0x00414CE0, 0x0041DB84;
  - HELD: 0x00401400, 0x004048E0, 0x00404F40, 0x00406770, 0x00406880, 0x00407360, 0x0040E1E0, 0x004159A0, 0x0041CE6A;
  - not attempted: 0x0099F600.
  - Already booked and not re-added: 0x004051C0 (nf303), 0x00407370 / 0x00408360 (flatten1 identity), 0x0041915A (nf303), 0x009F4CF0
    (nf374), 0x009F5E10 (nf372), 0x00413590 (nf294).
- I grepped T3_PORT_QUEUE.tsv for every owner row and target.

## Multi-target before / after
`reloc_bindings.tsv` symbols at 2+ targets: 44 before, 44 after, none new.

## S kit
No S kit follows. No row's COMDAT selection changes (6b: 0 selection changes, 0 NODUPLICATES homes fixed next).

## Copies
No GetDef / GetSubDef copy changes. 6b's new-self check read 118 candidate objects for the 7 new selves; the one copy it found is an
identical pick-any copy. 0x00403E40 and 0x0041956C, which had DIFFERENT referenced copies (run 2), are out of the kit.

## Findings (`FINDINGS.tsv`)
- S1_01-1: respell_batch wrote a `delete` for `?ShowErrorMessage@CManager@NUISystem@@QAEXJ@Z` (0x0041DB84) while 0x0041CFB2 still defines it as
  a same-TU stand-in body, because the delete test counts binders but not definers. Gate step 3d stopped run 1. Here the line is
  re-witnessed to 0x0041CFB2 and 0x0041DB84 leaves EXPECTED_MOVES. Tool fix (N1): count census definers in the residual test.
- S1_01-2: CCountedPointer self ports by explicit instantiation pass LEAFEQ, but caller units emit DIFFERENT referenced copies of the same
  name for 2 of 3 rows (0x00403E40 v 0x00416832 / 0x0042E98F, 0x0041956C v 0x004174F1; run 2, 6b). Before choosing such a port, run the
  copy census.
- S1_01-3: CRT selves. msvcrt.lib's atonexit.obj defines `__onexit` and `_atexit` together, so 0x00401296 / 0x004012BC must move together.
  0x00401296's test exe links LIBC and its start-up reaches the row's `_onexit`. fp8.obj defines only `__setdefaultprecision`
  (0x0040135C lands).
- S1_01-4: the unpredicted tracker move 0x012288B0 standin -> agree_std, measured in the build's tracker check, is in EXPECTED_MOVES.
- S1_01-5: an explicit instantiation of the header `CTBaseSingleton<T>::Get` also emits unreferenced IsNull / operator* COMDATs, so
  objeq_rename fails. The leaf is equal, but LEAFEQ.tsv takes at most one callee pair (0x00414CE0 has 2).
- S1_01-6: scope split (above).

## Overlaps
`fable_language.h` (staged) appears in no other pending kit's FILES.tsv. No other pending kit names these rows.

## Landing
    KIT_DIR=rebuild/candidates/manual/pending/2026-12-15_plan3 TAG=adv \
      bash tools/decomp_pipeline/linux_lane/lane_tools/coordinator/c32/land_followon.sh S1_01 \
      "land: sixteen front-end, start-up and profile rows take their PDB spellings in place, the language folder and display-engine init among them (PLAN3 kit S1_01)" \
      "PLAN3 N3 S1 pilot: objeq_rename 13 + leafeq 3, 0 LNK2005 gained, 16 tracker moves, 10 table deletes + 5 adds + 1 rewitness; 16 T3 lines added."
