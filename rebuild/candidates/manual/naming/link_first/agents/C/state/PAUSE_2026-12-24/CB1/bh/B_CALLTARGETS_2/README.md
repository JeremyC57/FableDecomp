# B_CALLTARGETS_2: twenty-one rows that named PeekWorld, a CBoast copy or the log book transfer by another function's name

Account B link-first kit (B7), from sheets THING_PEEKWORLD, POINTER_OWNERS and QUESTBOAST_COPY, with two empty libpk destructors, the transfer of the log book categories and plan WIDESTR (three of its rows of lib_wide_string). Built with `respell_batch.py prep / build --headers --pk-debt` (hand row edits; `logs/B_CALLTARGETS_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__, on one throwaway commit that held only the CompilerFlags entry of `CATALOG_EDITS.tsv` (never pushed, dropped after the build). Gated at __GATED__.

**Problem.** Each row calls or defines a function under a name that belongs to another address or to none. A link binds the wrong function or finds none.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00662410, 0x00662430, 0x00693030 | call `GetWorld`, which is 0x004C7AA0 | `CThing::PeekWorld() const`, retail's target 0x004C7AB0 | Ego_r.pdb and FableWin.pdb |
| 0x00662820, 0x006929E0 | call 0x004C7AB0 by a stand-in | the same | the same |
| 0x006A9640 | the same; itself not const | the same; itself `CThingPlayerCreature::GetCurrentRelativeMovementAngleXY() const` | Ego_r.pdb and FableWin.pdb; six landed rows bind it |
| 0x0066FC90 | calls 0x006A9640 as a member of `CThing` | as a member of CThingPlayerCreature | the same |
| 0x00661EC0 | a free function that calls 0x004C7AB0 by a helper name | `CThingCreatureBase::GetCombatManager() const`, calls `PeekWorld`; strong, in one unit with 0x00662410 and 0x00662430 (thin rows), which have it expanded, as in retail (thing_creature_base.obj) | Ego_r.pdb and FableWin.pdb |
| 0x00778B30 | `CPointerListOwner_00778b30::Add` | `CTCFamilyMember::AddRelative` | Ego_r.pdb and FableWin.pdb; 0x00832260 binds it |
| 0x004B1720 | copies a global `CBoast` | `CQuestManager::CBoast` 0x004B73A0 | Ego_r.pdb |
| 0x0056CB60 | copies `SPairLongCSecond_004b73a0` | the converting copy constructor of `std::pair<CMenuEntry* const, CBoast>`, calls 0x004B73A0 | 0x0056AD40 binds it; FableWin.pdb has the pair |
| 0x006AEE40 | `GetFollowers(CRetailVector*)`, calls 0x00436AC0 as `InsertGrow` | `CTCRegionFollower::GetFollowers(vector<CThing*>&)` | Ego_r.pdb and FableWin.pdb; 0x004A3740 binds it |
| 0x00799FB0 | `GetAllThings` over a local vector of `CThingMarker*` | the instance of `CThingSearchTools` over `vector<CThing*>`, calls 0x00436AC0 | Ego_r.pdb and FableWin.pdb |
| 0x00619620 | `GFSerialiseVectorBinaryIn<long>`, which is 0x00466AA7 | the instance of `CHeroLogBook::CHeroLogBookEntry::ECategory` | FableWin.pdb; its callees are landed as this element already |
| 0x00619890 | `TransferVector` over a local vector and enum | `CPersistContext::TransferVector` of the same element | Ego_r.pdb and FableWin.pdb; 0x00606300 binds it |
| 0x00619470 | `Vec::Inner`, in a file named after EWeaponClass | `CPersistContext_TransferableVector::Resize(long)` of the same element | FableWin.pdb; slot 1 of the table 0x012571A0 |
| 0x00C73EA0, 0x00C88890 | share the stand-in `??1T@@QAE@XZ` | `~CTestToneAudioStream`, `~CNullAudioStream` | descriptive: each is called only by the deleting destructor in slot 0 of its class's table; libpk has no PDB |

**Wide strings (3 rows).** 0x0099CC40, 0x0099B940 and 0x0099B9A0 (`CWideStringData`'s constructor from text and length, `CWideString::operator+=` for text and for one character) keep their names and stay strong; their callees take their names: 0x0099C670, 0x0099C7E0, 0x0099C550, 0x0099C990, 0x005123A0, and `CWideString::AllocStringData` 0x0099B3C0, which 0x0099B9A0 called as a public member (both PDBs: protected). That name closes. 0x0099B940 and 0x0099B9A0 use the shared fable_string.h and call `AllocStringData` and `MakeOwnCopyOfData` from outside, so they bring no copy of them. 0x0099CC40 keeps its local string model; only the declaration of the callee changes.

**Flags.** 0x0099B9A0 gets `/Gr`, as its neighbour 0x0099C120 has. Retail evidence: the call to `uninitialized_fill_n<wchar_t*, unsigned, wchar_t>` 0x005123A0 at 0x0099BA11 takes the destination in ecx (`add ecx,2` at 0x0099BA0C), the count in edx (`xor edx,edx` at 0x0099BA0F) and only the value's address on the stack (`push eax` at 0x0099BA0B), and no `add esp` follows for it: `__fastcall`. The template has no calling convention of its own in the shared header, so the unit's `/Gr` gives it.

**Wrong code in linked copies.** 0x00778B30 defines `CRetailVector<CListItem*>::InsertGrow`, a stand-in that 0x007F7810 used for another function (0x00436AC0 there, 0x0049C370 here; 0x007F7810 lost it in B_CALLERNAMES_10). It now uses the shared STLport vector.

**Callers of the three log book names.** Of all landed rows only 0x00619890 binds 0x00619620; it is in the kit and changes with it. Only 0x00606300 binds 0x00619890, by the right name already. Nothing binds 0x00619470 but the class table, which 0x00619890 emits. After the kit no landed row has an old spelling of the three.

**Still open.** 0x00877C40 calls 0x0049C370 by a private name; it needs the body of 0x00877840 in the same file. 0x00857B70 still calls 0x006A9640 as a member of its local `Creature`; the shared CThingPlayerCreature does not fit beside its local models.

**Headers.** All add-only, off by default; declarations only and no layout change where not said:
- engine/CCombatManager.h: `FABLE_RETAIL_CCOMBATMANAGER_ISATTACKED`, the declaration of `IsAttacked` 0x006E9270 (Ego_r.pdb), for the unit of 0x00661EC0.
- engine/CTCRegionFollower.h: `FABLE_RETAIL_CTCREGIONFOLLOWER_FOLLOWERLIST`, `CullNullFollowers` and the list `Followers` at +0x0C (Ego_r.pdb and FableWin.pdb), for 0x006AEE40. This one adds a member at the end of the class.
- libpk/IAudioStream.h: `FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS`, the two destructors, for 0x00C73EA0 and 0x00C88890. Its asserts below the insertion keep their line numbers (`FABLE_STATIC_ASSERT_AT`).

**Copies.** `logs/ALLCOPIES.txt`: the copies that the kit adds are IDENTICAL to their homes, but for one. __OUTSIDE__
Copies in kit rows that differ from retail's home (one.py's NEQ lines of every row): 0x006929E0 has a 5-byte `CIntelligentPointer<CThing>::GetPItem` (home 0x00A01B50, 54 bytes), unreferenced. The row had the same copy at HEAD for its local class; it has the name `CThing` now. PK_DEBT.tsv names the landed emitter 0x00692B30 (comdat_cmp: IDENTICAL, all 5 bytes and the one relocation name are the same); 0x00938DB0 and 0x009438F0 hold it too.

**Home changes, strong -> pick-any (rule 3).** Homes: 0x0056CB60, 0x00619470 (2). Both are template functions or members of a class template.

**Names.** One PDB: 0x00619470 and 0x00619620 (FableWin.pdb). DESCRIPTIVE.tsv: 0x0056CB60 (its caller's name for STLport's converting copy constructor), 0x00C73EA0, 0x00C88890.

**Class tables.** 0x00619890 emits the table 0x012571A0 under its real name, four slots; at HEAD it had one slot of a local class. Its base table 0x0122DEE8 has four slots now too, all `_purecall`.

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** 0x00661EC0: the old test called the free function; the new one calls the member and checks the reference returned, that the world is asked once, and for which creature. 0x00662410 and 0x00662430: on the shared headers, with PeekWorld as the stub; the checks of the old tests, and also that the right manager is asked and the other question never. 0x00619470: at HEAD the test only printed its line; now it calls Resize through the class table and checks the vector, the count and the zero value. The others are unchanged. None includes its row.

**Local classes.** `logs/LOCAL_MODELS.tsv` lists every class model that a row of the kit writes itself: __LOCALCOUNT__. 

## Landing

- Queue subject: land: B_CALLTARGETS_2, PeekWorld, AddRelative, the log book transfer and AllocStringData take their real names, 21 rows
- Body: 21 rows, three add-only opt-ins (engine/CCombatManager.h, engine/CTCRegionFollower.h, libpk/IAudioStream.h). Two stand-in vector bodies shared by different functions are gone. No order with other kits.
