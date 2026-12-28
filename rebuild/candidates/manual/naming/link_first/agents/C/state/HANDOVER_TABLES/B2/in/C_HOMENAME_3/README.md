# C_HOMENAME_3: five functions get their proven names, and the display manager's file is put together

Account C kit, made on C's second machine. 12 rows, 12 new tests, 4 shared headers, each with switches that are off by default. No own function changes a byte. Built with VC7.1 RTM (cl 13.10.3077) at facc33723d, gated at GATEDSHA.

**On top: what needs reading**

- **Two rows lose a compiler flag:** 0x009BF7E0 and 0x009BE340 are compiled without /EHsc from now on (CATALOG_EDITS.tsv). lib_display_manager.cpp was compiled without it; the reason stands in section 3. All functions of the file are equal with and without the flag.
- **Three homes change their selection, strong to pick-any:** 0x004FA860 and 0x004FA7F0 (HOME_CHANGE.tsv, MAY list of A), whose bodies stand in a header (FableWin.pdb: file_format_map.hpp, lines 201 to 211 and 173 to 182), and 0x0040F390, `std::vector<char>::erase`, which is a member of a class template.
- **0x0040F390 had a made-up name,** `Buffer_RellocateAndUpdateWritePointer`. 58 landed rows hold a pick-any copy of `vector<char>::erase`; each of the 58 equals the home (58 bytes, the same call of memmove).
- **One unit (Option S).** The file of 0x009BF7E0 holds five functions of lib_display_manager.cpp; 0x009BFB30, 0x009BE340 and 0x009BE380 include it. The fifth, `IsAntiAliasingModeValid` 0x009BE3C0, has no row; it stood in this file at HEAD as well. At HEAD 0x009BE340 and 0x009BE380 were defined strong in two objects each.
- **Three functions return bool as the PDBs say,** where the rows had int or a byte (section 3).
- **Never-called helpers, marked "Fidelity: scaffolding, not retail":** 0x004FA7F0 and 0x004FA860 call the inline function once, so that the compiler writes it.
- **The kit corrects names, classes and tests; it cures no fault in behaviour.**

## 1. What changes, and why

| Row | Name at HEAD | Name now | Evidence besides Ego_r.pdb and FableWin.pdb |
|---|---|---|---|
| 0x0040F390 | `?Buffer_RellocateAndUpdateWritePointer@@YIPAXPAUBufferRelocateOverlay@@PAX11@Z` | `?erase@?$vector@DV?$allocator@D@std@@@std@@QAEPADPAD0@Z` | 58 landed copies, one caller |
| 0x0042E3CE | `?InstallationComplete@@YIHXZ` | `?InstallationComplete@@YI_NXZ` | the caller binds this name |
| 0x004FA860 | `??4CTwoLayerPolyMap@@QAEAAU0@ABU0@@Z` | `?ConvertFromOld@CFileFormatMapHeader@@QAEXPBVCOldFileFormatMapHeader8@@@Z` | the caller binds this name |
| 0x00789AB0 | `?IsToUseFirstPersonTargetingMode@CTCHeroRangedAttacks@@QAEEXZ` | `?IsToUseFirstPersonTargetingMode@CTCHeroRangedAttacks@@QBE_NXZ` | the caller binds this name |
| 0x00AECF90 | `?ShouldSpawn@CParticleEmitter@@QBEJABVC3DVector@@@Z` | `?ShouldSpawn@CParticleEmitter@NParticleEngine@@QBE_NABVC3DVector@@@Z` | both callers bind this name |

- **0x009D9A30, the constructor of `CRenderManager2D`, is in EXPECTED_MOVES.tsv though it is no row of the kit:** 0x009C0E50 and 0x009C1050 were the two landed rows that called it by other names, so all callers agree on its PDB name now.
- **0x009C0E50 `Init` and 0x009C1050 `SetClientWindow`** had a class of their own and called `CreateDevice`, `CRenderManager2D` and `CRenderManagerCore::Init` under other spellings; now they stand on the shared classes.
- **0x004FA7F0, 0x009BE340, 0x009BE380, 0x009BF7E0 and 0x009BFB30** had the right name.
- **Shared headers:** engine/CFileFormatBrush.h (the versions 7 and 8 of the map header, and the two bodies behind a nested switch), engine/CAEnvironmentInteraction.h (`GetEnvironmentInteraction`), engine/CDisplayManager.h (`Init`, `SetClientWindow`, `ResizeWindowToBackBufferSize`, `GetCurrentWindowedSettings`), engine/CRenderManager.h (the body of the constructor, which FableWin.pdb has in lib_render_manager.hpp line 12; its static assert is pinned to its old number).

## 2. Evidence

- **Before the build:** own functions equal in 12 of 12 rows. Strong-definition check 0 clashes; 0 new local class models.
- **localmodel.py:** 0 hits in 12 rows.
- **No row gets a new `__declspec(noinline)` switch.** Two rows now see `CVectorMap::LowerBound`, whose noinline body stands in engine/CVectorMap.h without a switch: 0x00789AB0 and 0x00AECF90.
- **One name has the wrong access letter, as at HEAD:** 0x009C0E50 calls `CDisplayManager::InitVirtualPixels` as its home spells it, public (section 5).
- **Callers of the renamed homes:** every direct call, jump and address of the five homes in Fable.exe was looked up; all of them stand in landed rows, and each of these binds the new name already.
- **With the new switches off, the 4 headers change no reader:** the preprocessed text of every row that reads one of them is the same as at HEAD.
- **Used copies that differ** (uc_count.py): 0 in total, 0 of them new; the same on the built objects.
- **LEAFHOME_COPIES.tsv:** none of the 12 rows stands there, as row or as home.
- **`CRenderManager`'s constructor** is expanded in both rows. Their objects each keep a pick-any copy of it (37 bytes), as the landed 0x009C3100 does; the three are equal. It has no row and no home: nothing in Fable.exe calls it. Their copies of its deleting destructor equal the home 0x009C3100.
- **On the built objects:** access letters of every name in the objects against the PDBs (access_def.py): objects 12 of 12 missing none | names with another letter 1. The used copies are the same as above.
- **Tests.** Each row has a new test that runs the row's own function from the row's object; none links without it. They check every call in its order, every byte that is written and every byte that must stay, and each step that can fail in 0x009BF7E0, 0x009BFB30, 0x009C0E50 and 0x009C1050. No test asks anything of freed memory. No test outside the kit takes in one of its files (testinc.py: 0).
- **Control:** 79 errors, one at a time, in the own functions of the rows: jumps turned round, members and numbers moved. The tests notice all of them. In 0x009BE380 there is nothing of the kind to break.

## 3. What needs a word

- **No /EHsc in lib_display_manager.cpp.** Fable.exe has no `mov eax, fs:[0]` and no write to fs:[0] from 0x009BD800 to 0x009C1400. The functions of the display manager run from 0x009BE2D0 to 0x009C11A0. Two controls. The scan does see frames: 838 in the program, for example in 0x009CEC60 `CBankFile::Update`, 0x009D8650 `MicroThreadSleep` and 0x009F5D70 `LoadAllEventPackages`. And the compiler does write one here with the flag: the landed constructor 0x009C0880 and destructor 0x009C01C0 have 1475 and 268 bytes without it and no frame, 1528 and 371 bytes with it and a frame each; in Fable.exe the next functions begin 1488 and 272 bytes on.
- **0x00789AB0:** `if (x != -1) return true; return false;` gives the 8 bytes of Fable.exe, `return x != -1;` gives 12.
- **0x0042E3CE and 0x00AECF90:** one `||` expression as the return value. VC7.1 then builds the bool in the whole register, which had been read as int.
- **0x00AECF90** asks slot 6 of the environment, `CAEnvironmentInteraction::GetCameraPos`.
- **0x004FA860, `CFileFormatMapHeader::ConvertFromOld`,** returns nothing; the row had an operator= of a made-up class. eax holds the object by chance.

- **0x0040F390 is `vector<char>::erase(first, last)`; the bytes alone do not say so.** Fable.exe has 42 functions of these 58 bytes, one for each plain element type. What decides: the row 0x008F8440 calls 0x0040F390 at 0x008F8491, its only call in Fable.exe, for `LSocket::SendOutputQueue`, a `vector<char>` in Ego_r.pdb. FableWin.pdb has the function in user_profile_manager.obj, and 0x0040F390 stands among that object's functions (0x0040F170 `CCountedPointer<CUserProfileManager>`, 0x0040F6B0 `vector<char>::_M_insert_overflow`).
- **Overloads:** STLport's `erase` has two, `erase(first, last)` with the home 0x0040F390 and `erase(position)`, which has no home and no copy in a landed object. No other address has the name.
- **The 58 landed copies of it:** Fable.exe calls 0x0040F390 where 0x008F8440 calls it. In the other 57 rows nothing in the object calls the copy, so there is no call to compare; they are equal to the home and stay as they are.
- **0x009BE340 `ReadDeviceRefreshRate` and 0x009BE380 `CalcPresentationIntervalTime`** were defined twice at HEAD, in their own object and in that of 0x009BF7E0. Each name stands once in the PDBs, without overloads, and has one home. Fable.exe calls neither of them anywhere: `CreateDevice` and `ResetDevice` expand both, and so do the rows. The second definition was the same function; it goes because the rows now share one file.

## 4. Counts by list entry

- **5 homes get their proven names,** 7 rows had theirs; 0x009C0E50 and 0x009C1050 lose three wrong names of what they call.

## 5. Open work, and not checked

- **0x009BE980 `InitVirtualPixels`** is private in Ego_r.pdb and FableWin.pdb (Ego_d.pdb has the name only); its home, engine/CDisplayManager.h and three callers (0x009BF160, 0x009BF220, 0x009C0E50) spell it public. For a later kit.
- **0x007FC800 `CTCKraken::EndAttackBeam`** belongs in the file of 0x007FC730 as `SetMode(3)`; so written it is equal (23 bytes). It stays out of this kit, and 0x007FC730 with it, whose file would change only to take it in: at HEAD the row is compiled for size, and leafeq.py does not accept the change of the section's alignment from 1 to 16.
- **0x0040F390's caller 0x008F8440** already uses the proven name.
- The order of functions in a linked image was not checked.

## Used copies that call a name without a home (NONAME, `usedcopies.py`)

None in the rows of this kit.

## Copies that differ from their landed function at HEAD already

None in the rows of this kit.

## Landing
- Order pairs: none needed.
- Queue subject: `land: five functions get their proven names, and the display manager's file is put together (C_HOMENAME_3)`
- Body: `The names stand in the PDBs. Two rows lose /EHsc, which the original file did not have. No own function changes a byte.`
