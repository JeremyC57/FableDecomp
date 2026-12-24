# C_CALLTARGETS_2: twenty-two rows that named PeekWorld, a CBoast copy, the log book transfer or AllocStringData by another function's name

Account C link-first kit, built from account B's hand-over (HANDOVER_2026-12-23, kit B_CALLTARGETS_2, 21 rows). 0x00A23F00 was added, and 0x006A9640 and 0x00662820 have another text than B's draft; "Changes against B's draft" says why. Three header edits, add-only.

**Problem.** Each row calls or defines a function under a name that belongs to another address or to none. A link binds the wrong function or finds none.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00662410, 0x00662430, 0x00693030 | call `GetWorld`, which is 0x004C7AA0 | `CThing::PeekWorld() const`, retail's target 0x004C7AB0 | Ego_r.pdb and FableWin.pdb |
| 0x00662820, 0x006929E0 | call 0x004C7AB0 by a stand-in | the same | the same |
| 0x00A23F00 | `C3DAnimationInfo_Methods::IsCombinationAnimation`, a made-up class | `C3DAnimationInfo::IsCombinationAnimation() const` | Ego_r.pdb and FableWin.pdb; the only caller 0x00662820 is in the kit |
| 0x006A9640 | the same; itself not const | the same; itself `CThingPlayerCreature::GetCurrentRelativeMovementAngleXY() const` | Ego_r.pdb and FableWin.pdb; six landed rows bind it |
| 0x0066FC90 | calls 0x006A9640 as a member of `CThing` | as a member of CThingPlayerCreature | the same |
| 0x00661EC0 | a free function that calls 0x004C7AB0 by a helper name | `CThingCreatureBase::GetCombatManager() const`, calls `PeekWorld`; strong, in one unit with 0x00662410 and 0x00662430 (thin rows), which have it expanded, as in retail (thing_creature_base.obj) | Ego_r.pdb and FableWin.pdb |
| 0x00778B30 | `CPointerListOwner_00778b30::Add` | `CTCFamilyMember::AddRelative` | Ego_r.pdb and FableWin.pdb; 0x00832260 binds it |
| 0x004B1720 | copies a global `CBoast`; its empty text is a literal of its own | `CQuestManager::CBoast` 0x004B73A0; the empty text at 0x0129AAF4 is `CCharString::NullChar`, as in the landed row 0x00AE8D50 | Ego_r.pdb |
| 0x0056CB60 | copies `SPairLongCSecond_004b73a0` | the converting copy constructor of `std::pair<CMenuEntry* const, CBoast>`, calls 0x004B73A0 | 0x0056AD40 binds it; FableWin.pdb has the pair |
| 0x006AEE40 | `GetFollowers(CRetailVector*)`, calls 0x00436AC0 as `InsertGrow` | `CTCRegionFollower::GetFollowers(vector<CThing*>&)` | Ego_r.pdb and FableWin.pdb; 0x004A3740 binds it |
| 0x00799FB0 | `GetAllThings` over a local vector of `CThingMarker*` | the instance of `CThingSearchTools` over `vector<CThing*>`, calls 0x00436AC0 | Ego_r.pdb and FableWin.pdb |
| 0x00619620 | `GFSerialiseVectorBinaryIn<long>`, which is 0x00466AA7 | the instance of `CHeroLogBook::CHeroLogBookEntry::ECategory` | FableWin.pdb; its callees are landed as this element already |
| 0x00619890 | `TransferVector` over a local vector and enum | `CPersistContext::TransferVector` of the same element | Ego_r.pdb and FableWin.pdb; 0x00606300 binds it |
| 0x00619470 | `Vec::Inner`, in a file named after EWeaponClass | `CPersistContext_TransferableVector::Resize(long)` of the same element | FableWin.pdb; slot 1 of the table 0x012571A0 |
| 0x00C73EA0, 0x00C88890 | share the stand-in `??1T@@QAE@XZ` | `~CTestToneAudioStream`, `~CNullAudioStream` | descriptive: each is called only by the deleting destructor in slot 0 of its class's table; libpk has no PDB |

**Wide strings (3 rows).** 0x0099CC40, 0x0099B940 and 0x0099B9A0 (`CWideStringData`'s constructor from text and length, `CWideString::operator+=` for text and for one character) keep their names and stay strong; their callees take their names: 0x0099C670, 0x0099C7E0, 0x0099C550, 0x0099C990, 0x005123A0, and `CWideString::AllocStringData` 0x0099B3C0, which 0x0099B9A0 called as a public member (both PDBs: protected). That name closes. 0x0099B940 and 0x0099B9A0 use the shared fable_string.h and call `MakeOwnCopyOfData` 0x0099B560 (at 0x0099B9B1 and 0x0099B948) and `AllocStringData` 0x0099B3C0 (at 0x0099BA59 and 0x0099B992) from outside, as Fable.exe does; the header has no body for the two in view, so no pragma is needed and no copy comes along. 0x0099CC40 keeps its local string model; only the declaration of the callee changes.

**Flags.** 0x0099B9A0 gets `/Gr`, as its neighbour 0x0099C120 has. Retail evidence: the call to `uninitialized_fill_n<wchar_t*, unsigned, wchar_t>` 0x005123A0 at 0x0099BA11 takes the destination in ecx (`add ecx,2` at 0x0099BA0C), the count in edx (`xor edx,edx` at 0x0099BA0F) and only the value's address on the stack (`push eax` at 0x0099BA0B), and no `add esp` follows for it: `__fastcall`. The template has no calling convention of its own in the shared header, so the unit's `/Gr` gives it.

**One stand-in name for two functions.** 0x00778B30 called 0x0049C370 as `CRetailVector<CListItem*>::InsertGrow`. 0x007F7810 has the same name for another function, 0x00436AC0; that row is open work. 0x00778B30 uses the shared STLport vector now.

**Callers of the three log book names.** Of all landed rows only 0x00619890 binds 0x00619620; it is in the kit and changes with it. Only 0x00606300 binds 0x00619890, by the right name already. Nothing binds 0x00619470 but the class table, which 0x00619890 emits. After the kit no landed row has an old spelling of the three.

**Still open.** 0x00877C40 calls 0x0049C370 by a private name; it needs the body of 0x00877840 in the same file. 0x00857B70 still calls 0x006A9640 as a member of its local `Creature`; the shared CThingPlayerCreature does not fit beside its local models.

**Headers.** All add-only, off by default; declarations only and no layout change where not said:
- engine/CCombatManager.h: `FABLE_RETAIL_CCOMBATMANAGER_ISATTACKED`, the declaration of `IsAttacked` 0x006E9270 (public const in Ego_r.pdb and FableWin.pdb), for the unit of 0x00661EC0.
- engine/CTCRegionFollower.h: `FABLE_RETAIL_CTCREGIONFOLLOWER_FOLLOWERLIST`, `CullNullFollowers` and the list `Followers` at +0x0C (Ego_r.pdb and FableWin.pdb), for 0x006AEE40. This one adds a member at the end of the class.
- libpk/IAudioStream.h: `FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS`, the two destructors, declared only, for 0x00C73EA0 and 0x00C88890. No PDB has these classes. What proves the two functions: each is called only by one deleting destructor (0x00C73F80, 0x00C88900), and that stands in slot 0 of the class table of its stream (0x012BF014, 0x012BF1DC). Its asserts below the insertion keep their line numbers (`FABLE_STATIC_ASSERT_AT`).

**Proof.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 22 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe. The builder reads flags from the catalog, so the one CompilerFlags line (0x0099B9A0) stood in a local commit, never pushed, while the kit was built; it was dropped afterwards. Pre-check and gate ran on plain FullDecomp.

**Rows that include the headers (--headers).** 102 rows and tests include one of the three headers. 6 of them compile to another object, and all 6 are rows of this kit: 0x00661EC0, 0x00662410, 0x00662430, 0x006AEE40, 0x00C73EA0, 0x00C88890.

**Link (step 7b).** The kit's objects link without LNK2005 (HEAD: two lines).

**Copies.** One copy in the kit rows differs from its home, and nothing uses it: 0x006929E0 has a 5-byte `CIntelligentPointer<CThing>::GetPItem` (home 0x00A01B50, 54 bytes). The row had the same copy at HEAD under the name of its local class. PK_DEBT.tsv names the landed emitter 0x00692B30, whose copy is identical; 0x00938DB0 and 0x009438F0 hold it too. All other copies equal their homes.

**Copies outside the kit (step 6b).** None that differs. One landed object outside the kit, 0x0056AD40, has a copy of a new name (the pair constructor 0x0056CB60), and it is identical.

**Signatures.** pdb_sig_check.py on all new names: three hits. `vector<ECategory>::resize` 0x00619000: the PDBs have the member of a newer library. `CPersistTraits<ECategory>::TransferBinaryIn` 0x006148A0: that name is landed, only its caller changes here; FableWin.pdb returns the value, Fable.exe writes it through a reference. `CWideString::AllocStringData` 0x0099B3C0: landed name too; it differs from the PDBs only by the wchar_t letter (owner's decision, FINDINGS_LOG.md).

**Selection change (gate step 7d).** Strong before and pick-any now: 0x0056CB60, 0x00619470. Both are template functions or members of a class template.

**Names.** One PDB: 0x00619470 and 0x00619620 (FableWin.pdb). Descriptive (DESCRIPTIVE.tsv): 0x00C73EA0 and 0x00C88890, after the descriptive classes of libpk/IAudioStream.h.

**Class tables.** 0x00619890 emits the table 0x012571A0 under its real name, four slots; at HEAD it had one slot of a local class. Its base table 0x0122DEE8 has four slots now too, all `_purecall`.

**Names closed.** EXPECTED_MOVES.tsv: 22. 0x00799FB0 stays open: 0x00799790 binds it as `GetAllThings(..., vector<CThing*>&)` with a vector of one template argument; that row belongs to the coming kit for CThingSearchTools. 0x006148A0 and 0x0099C670 now have one name each; the first is not in the PDBs with this signature. No name of A's wait list (0x0099B510, 0x0099EAE0 and so on) is in the kit.

**LEFT.tsv.** Empty. One call target keeps two names: 0x00693030 calls 0x00696830 as `CAnimationEntryPointer::Reset`, and that row itself has the stand-in name `CCountedPointer_00696560::Reset`, as at HEAD.

**Tests.** 0x00661EC0: the old test called the free function; the new one calls the member and checks the reference returned, that the world is asked once, and for which creature. 0x00662410 and 0x00662430: on the shared headers, with PeekWorld as the stub; the checks of the old tests, and also that the right manager is asked and the other question never. 0x00619470: at HEAD the test only printed its line; now it calls Resize through the class table and checks the vector, the count and the zero value. The others are unchanged. None includes its row. All 22 pass (logs/kit_tests.log).

**Local classes.** No row brings a new class of its own (local_models.py: 0 new).

## Changes against B's draft

- 0x006A9640 stands on the shared CWorld, CPlayer, CCamera, CAIGameCameraBase and CThingPlayerCreature. The draft kept four local classes and casts of the world to two of them. The code reads now: the render camera's angle while the player uses the free camera, else the game camera's control angle.
- 0x00662820 calls `IsCombinationAnimation` on the shared C3DAnimationInfo and not on a local struct. For that the callee 0x00A23F00 takes its PDB name in the same kit.

**Gate.** Passed on ae8941703b with stage 9293c9266d2a252ae1a10447caf01834cf576bc0 (logs/land_check.log).

**Not checked.** The game was not run.

## Landing

- Queue subject: land: 22 rows call PeekWorld, the log book transfer, AllocStringData and others by their real names
- Body: rows that called CThing::PeekWorld, CBoast's copy constructor, CTCFamilyMember::AddRelative, the transfer of the log book categories, CWideString::AllocStringData or C3DAnimationInfo::IsCombinationAnimation under made-up or wrong names take the real ones, and so do the functions themselves. The function of every row equals Fable.exe. Three add-only opt-ins (engine/CCombatManager.h, engine/CTCRegionFollower.h, libpk/IAudioStream.h), one compiler flag. Built from account B's hand-over.
