# B_CALLTARGETS_2: nineteen rows that named PeekWorld, AddTrigger, the holy site list, a CBoast copy or the log book transfer by another function's name

Account B link-first kit (B7), from sheets THING_PEEKWORLD, HOLYSITE, POINTER_OWNERS and QUESTBOAST_COPY, with two empty libpk destructors and the transfer of the log book categories. Built with `respell_batch.py prep / build --headers` (hand row edits; `logs/B_CALLTARGETS_2.tsv`, `logs/HAND.tsv`, `logs/edits.patch`).
Built at __BASE__. Gated at __GATED__.

**Problem.** Each row calls or defines a function under a name that belongs to another address or to none. A link binds the wrong function or finds none.

| Row | At HEAD | Kit | Source |
|---|---|---|---|
| 0x00662410, 0x00662430, 0x00693030 | call `GetWorld`, which is 0x004C7AA0 | `CThing::PeekWorld() const`, retail's target 0x004C7AB0 | Ego_r.pdb and FableWin.pdb |
| 0x00662820, 0x006929E0 | call 0x004C7AB0 by a stand-in | the same | the same |
| 0x006A9640 | the same; itself not const | the same; itself `CThingPlayerCreature::GetCurrentRelativeMovementAngleXY() const` | Ego_r.pdb and FableWin.pdb; six landed rows bind it |
| 0x0066FC90 | calls 0x006A9640 as a member of `CThing` | as a member of CThingPlayerCreature | the same |
| 0x007F7810 | `CPointerListOwner_007f7810::AddRecordItem` | `CTCActivationReceptorBase::AddTrigger` | Ego_r.pdb and FableWin.pdb |
| 0x0077B1C0 | calls it as `RegisterTrigger(pointer)` | `AddTrigger(reference)` | the same |
| 0x00778B30 | `CPointerListOwner_00778b30::Add` | `CTCFamilyMember::AddRelative` | Ego_r.pdb and FableWin.pdb; 0x00832260 binds it |
| 0x0048D0D0 | `_M_insert_overflow` over a placeholder element | over `CThingHolySite*` | both callers; Ego_r.pdb member `Sites` |
| 0x0048D5C0 | `CopyFlaggedThings` | `std::for_each` over `list<CClass*>` with `CFillListIfPlayerStart` | FableWin.pdb and Ego_r.pdb |
| 0x004ADCB0 | `CopyIfFlagSet` | the same, with the functor of the CWorld file's unnamed namespace | FableWin.pdb |
| 0x004B1720 | copies a global `CBoast` | `CQuestManager::CBoast` 0x004B73A0 | Ego_r.pdb |
| 0x00619620 | `GFSerialiseVectorBinaryIn<long>`, which is 0x00466AA7 | the instance of `CHeroLogBook::CHeroLogBookEntry::ECategory` | FableWin.pdb; its callees are landed as this element already |
| 0x00619890 | `TransferVector` over a local vector and enum | `CPersistContext::TransferVector` of the same element | Ego_r.pdb and FableWin.pdb; 0x00606300 binds it |
| 0x00619470 | `Vec::Inner`, in a file named after EWeaponClass | `CPersistContext_TransferableVector::Resize(long)` of the same element | FableWin.pdb; slot 1 of the table 0x012571A0 |
| 0x00C73EA0, 0x00C88890 | share the stand-in `??1T@@QAE@XZ` | `~CTestToneAudioStream`, `~CNullAudioStream` | descriptive: each is called only by the deleting destructor in slot 0 of its class's table; libpk has no PDB |

**Wrong code in linked copies.** 0x007F7810 and 0x00778B30 both define `CRetailVector<CListItem*>::InsertGrow`, a stand-in for two different functions (0x00436AC0 and 0x0049C370). 0x0048D5C0 and 0x004ADCB0 define stand-in bodies of 0x0048D0D0. All four now use the shared STLport vector.

**Callers of the three log book names.** Of all landed rows only 0x00619890 binds 0x00619620; it is in the kit and changes with it. Only 0x00606300 binds 0x00619890, by the right name already. Nothing binds 0x00619470 but the class table, which 0x00619890 emits. After the kit no landed row has an old spelling of the three.

**Still open.** 0x00488B20 calls 0x0048D5C0, and 0x004A0940 calls 0x004ADCB0, under the private name `CopyHolySites`. They need a whole port to the shared headers; a later unit. 0x00857B70 still calls 0x006A9640 as a member of its local `Creature`; the shared CThingPlayerCreature does not fit beside its local models.

**Headers.** All add-only, off by default, declarations only, no layout change:
- engine/CTCActivationReceptorBase.h: `FABLE_RETAIL_CTCACTIVATIONRECEPTORBASE_ADDTRIGGER`, `AddTrigger`, for 0x007F7810 and 0x0077B1C0.
- libpk/IAudioStream.h: `FABLE_RETAIL_LIBPK_AUDIOSTREAM_DTOR_DECLS`, the two destructors, for 0x00C73EA0 and 0x00C88890. Its asserts below the insertion keep their line numbers (`FABLE_STATIC_ASSERT_AT`).

**Copies.** `logs/ALLCOPIES.txt`: the copies that the kit adds are IDENTICAL to their homes, but for one. __OUTSIDE__
Copies in kit rows that differ from retail's home (one.py's NEQ lines of every row): 0x006929E0 has a 5-byte `CIntelligentPointer<CThing>::GetPItem` (home 0x00A01B50, 54 bytes), unreferenced. The row had the same copy at HEAD for its local class; it has the name `CThing` now. The landed 0x00938DB0 and 0x009438F0 hold the same copy.

**Home changes, strong -> pick-any (rule 3).** One template instance. Homes: 0x00619470 (1).

**Names.** One PDB: 0x00619470 and 0x00619620 (FableWin.pdb). DESCRIPTIVE.tsv: 0x0048D0D0, 0x0048D5C0 (function and functor from the PDBs, STLport's iterator), 0x00C73EA0, 0x00C88890. The hash in 0x004ADCB0's name follows the build path.

**Class tables.** 0x00619890 emits the table 0x012571A0 under its real name, four slots; at HEAD it had one slot of a local class. Its base table 0x0122DEE8 has four slots now too, all `_purecall`.

**Table.** TABLE_CHANGES.tsv: the old spellings go with their last binder.

**EXPECTED_MOVES (__NM__).** __MOVES__

**Tests.** 0x00662410 and 0x00662430: the stub that stands for the callee is now PeekWorld, checks unchanged. 0x00619470: at HEAD the test only printed its line; now it calls Resize through the class table and checks the vector, the count and the zero value. The others are unchanged. None includes its row.

## Landing

- Queue subject: land: B_CALLTARGETS_2, PeekWorld, AddTrigger, AddRelative and the holy site for_each take their real names, 19 rows
- Body: 19 rows, two add-only opt-ins (engine/CTCActivationReceptorBase.h, libpk/IAudioStream.h). Two stand-in vector bodies shared by different functions are gone. No order with other kits.
