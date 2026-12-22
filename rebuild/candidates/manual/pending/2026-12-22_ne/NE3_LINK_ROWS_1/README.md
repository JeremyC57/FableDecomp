# NE3_LINK_ROWS_1: six variables of the PDBs are defined and used under their real names

19 rows, 5 tracker moves: 1 split_fixable -> agree_pdb, 2 split_unknown -> agree_pdb, 2 split_unknown -> split_fixable (0 descriptive lines, 0 placement lines).

**Problem.** Rows defined 1-byte stand-ins, private copies or second names for variables that other rows use at full size under their PDB names, so the linker could not join them (LINK_ROWS_TO_REPAIR.tsv).

**Names.** From the coordinator's list LINK_ROWS_TO_REPAIR.tsv, checked again for each row against the two PDB name sets and the retail bytes.
- **NBankFileManager::GBankFileManager** (0x013CA79C), **CTCBase::RegisteredTCs** (0x013BA89C), the font unit's **GFontTextureCache** (0x013C5A80), **NProgressDisplay::PProgressDisplay** (0x013CAA38), **CTCCreatureModeManager::CModeBase::BaseFilter** (0x01382438) and **CTCFireheartMinigame::BlockNames** (0x013BAEB0). Ego_r.pdb and FableWin.pdb have each of them; the access letters (private, protected) are the PDBs'.
- **NProgressDisplay::SetProgressDisplay** and **IsActive** take their names of both PDBs. The parameter of SetProgressDisplay is a non-const reference to the counted pointer, as the PDBs spell it.
- PProgressDisplay is only declared here; its definition belongs to the initializer 0x012241B0, which stays as it is. Until then the data object supplies it.

- Rows outside the kit that settle, because the kit respells their last wrong caller; their own names were right already: 0x009A7AC0 and the variable 0x01382438.
- Rows outside the kit whose callers now give the right name while their own is still wrong (`split_fixable`, for a later kit): 0x013BAEB0.
- 0x009E9FD0 ends as `split_fixable`, not `agree_pdb`: its own name is now the one of both PDBs, but its three callers 0x00413120, 0x0049E8C0 and 0x0049E7C0 still use three other spellings. NE3 respells them in a later kit. The first prediction (`agree_pdb`) had not counted these callers. The builder's simulation cannot show this row, because it is staged by hand; the move was measured with the pre-check, which applies the staged files and all tables before it runs the tracker (step 8).

**Edit.** The definitions are the retail form: VC7.1 emits the initializer and the atexit destructor from the one line that defines the variable. 0x01223EE0 now only includes the source of 0x0122A600 (Option S). Both functions belong to one definition; the variable is in an anonymous namespace, so the two objects do not clash.
engine/CBankFileManager.h gets the constructor and destructor declarations under FABLE_RETAIL_CBANKFILEMANAGER_LIFETIME, engine/CTCCreatureModeManager.h the static member under FABLE_RETAIL_CMODEBASE_BASEFILTER. No other row sees them.
0x01229A10 uses the shared filter classes with their landed size options; its two class tables now have the retail slots (HEAD's local model had the destructor in slot 0). 0x0121E000 declares the destructor of the registry's vector, the landed row 0x00687180, instead of emitting it a second time (the form landed rows such as 0x00D67890 use). The Leaf line of 0x009D9A30 gets its full name.
0x009E9FD0 no longer uses fable_boot.h. That header still declares the two old pointers; its last user is tests/integration/GFInitialise_ProgressPhase_test.cpp, which did not fit the landed rows before this kit either (it calls a global GetProgressDisplay that the row 0x009EA060 has in the namespace).
0x009E9FD0 is staged by hand with a DATA_ADDEND.tsv line: HEAD read the count block through a second symbol at 0x013CAA3C, the row now reads it as member Info (+4) of PProgressDisplay at 0x013CAA38, an 8-byte variable in both PDBs. The addresses and all other bytes are equal.
Ten rows go beyond the list (0x009E9FB0 0x009E9EF0 0x009E9F40 0x0122A890 0x00B3B8E0 0x00401B80 0x009D06F0 0x009CB960 0x009D9A30, and 0x004162B5 which calls IsActive): they used the old names and were not claimed. The three callers of SetProgressDisplay (0x0049E7C0 0x00413120 0x0049E8C0) keep their own spellings for now.

**Tests.** Four tests are replaced; they now run the row's own source.

| test | checks at HEAD | new checks |
|---|---|---|
| 009e9fd0 | three cases on the two old pointers: replace, clear, a count block without an object | the same three cases with every condition on PProgressDisplay; also: the caller's pointer is not changed |
| 009e9f20 | a copy of the function: null, and two flag pairs with their call counts | the same with the row's own source; slot 2 is called and no other slot |
| 009e9fb0 | a copy of the function: active display, and null | the same with the row's own source; also a display that is not active; slot 6 and no other slot |
| 0122a890 | a copy of the function: last reference destroyed, both words cleared | the same with the row's own source; the count block is freed; also a remaining reference and an empty pointer |

The other tests are unchanged. All pass against the new objects.

| address | verdict | name | evidence |
|---|---|---|---|
| 0x00401B80 | caller | `?GFUninitialise@@YAXXZ` | uses NBankFileManager::GBankFileManager (was g_BankFileManager) |
| 0x004162B5 | caller | `?UpdateRegular@CMainGameComponent@@QAEXXZ` | calls NProgressDisplay::IsActive (was a global IsActive) |
| 0x00739E50 | caller | `?GetAnimFilter@CModeBase@CTCCreatureModeManager@@UBEABVCAnimFilterBase@@XZ` | returns BaseFilter (was an extern of a file static) |
| 0x007E78E0 | caller | `?PlayGame@CTCFireheartMinigame@@QAEXXZ` | reads CTCFireheartMinigame::BlockNames (was g_FireheartMarkerNames) |
| 0x009CB960 | caller | `?OpenReadWrite@CBankFile@@UAEXABVCCharString@@KK@Z` | uses NBankFileManager::GBankFileManager (was g_bankFileManager) |
| 0x009D06F0 | caller | `?OpenReadOnly@CBankFile@@UAE_NABVCCharString@@K@Z` | uses NBankFileManager::GBankFileManager (was g_BankFileManager) |
| 0x009D9A30 | caller | `??0CRenderManager2D@@QAE@AAVCDisplayManager@@ABVCWideString@@K@Z` | uses NBankFileManager::GBankFileManager (was g_bankFileManager) |
| 0x009E9EF0 | caller | `?StartProgress@NProgressDisplay@@YIX_N00000@Z` | uses NProgressDisplay::PProgressDisplay (was ::g_ProgressDisplay) |
| 0x009E9F20 | caller | `?StopProgress@NProgressDisplay@@YIX_N0@Z` | uses NProgressDisplay::PProgressDisplay, which it no longer defines; slot 2 is CAProgressDisplay::StopProgress |
| 0x009E9F40 | caller | `?DisplayProgress@NProgressDisplay@@YIXABVCCharString@@M_N1@Z` | uses NProgressDisplay::PProgressDisplay (was ::g_ProgressDisplay) |
| 0x009E9FB0 | proven | `?IsActive@NProgressDisplay@@YI_NXZ` | Ego_r.pdb and FableWin.pdb ?IsActive@NProgressDisplay@@YI_NXZ; asks slot 6 (IsActive) of the installed display; the row stands between StopProgress 0x009E9F20 and SetProgressDisplay 0x009E9FD0 |
| 0x009E9FD0 | proven | `?SetProgressDisplay@NProgressDisplay@@YIXAAV?$CCountedPointer@VCAProgressDisplay@@@@@Z` | Ego_r.pdb and FableWin.pdb have this name; resets PProgressDisplay when Data is set, then assigns; was a global SetProgressDisplay on a local pointer class |
| 0x00B3B8E0 | caller | `??1CEngineResourceManager@@UAE@XZ` | uses NBankFileManager::GBankFileManager (was g_BankFileManager) |
| 0x0121E000 | caller | `_$E1` | defines CTCBase::RegisteredTCs (0x013BA89C, 0x10 bytes); atexit thunk 0x01229270 calls the vector destructor 0x00687180 |
| 0x0121F2D0 | caller | `_$E1` | defines BlockNames; private as in both PDBs (was public) |
| 0x01223EE0 | caller | `_$E1` | includes the source of 0x0122A600: one definition of GFontTextureCache for the initializer and its atexit destructor |
| 0x01224010 | caller | `_$E1` | defines NBankFileManager::GBankFileManager (0x013CA79C, 0x38 bytes); constructor 0x009A7AC0, atexit thunk 0x0122A6A0 |
| 0x01229A10 | caller | `_$E2` | defines CTCCreatureModeManager::CModeBase::BaseFilter (0x01382438), protected static |
| 0x0122A890 | caller | `?Release_013caa38@@YAXXZ` | releases NProgressDisplay::PProgressDisplay (was g_pointer_013caa38); its own name stays until 0x012241B0 defines the variable |

**Copies.** Every draft object was checked for pick-any copies that differ from their retail home, with the corrected check (pk.sh from 2026-12-22 02:40 UTC on, which names the row's own function): 19 rows, none new.

## Landing
- Queue subject: `land: six variables of the PDBs are defined and used under their real names, 4 tracker moves (kit NE3_LINK_ROWS_1)`
- Body: `GBankFileManager, RegisteredTCs, GFontTextureCache, PProgressDisplay, BaseFilter and BlockNames, all from Ego_r.pdb and FableWin.pdb.`
