# B_FORWARD_1: 27 rows, the `_Forward` stubs take their own names

Account B link-first kit (B6). Built at c784639816. Gated at 7e725aba0f. The builder takes no new file, so its clone held the new header libpk/SRegionLookupKey.h as a throwaway commit; FILES.tsv adds it. Six header opt-ins, off by default, and one new shared header.

**Problem.** Thirteen rows of this kit define the C symbol `_Forward`, and other landed rows do too, so the link sees one function where retail has many. Their callers bind the real names or private stand-ins and find no body.

**Fix.** Each stub becomes the function it is, on the shared headers. The functions that two of them jump to (0x005BCA05, 0x00C363E0) and a third one's callee 0x00C3AA40 take their names too, and the three navigator rows that call 0x00A155C0 through a private copy or a stand-in call it by name. 0x009C3510 leaves the made-up global class CActiveFile.

**Names.**

| Row | Function | Source of the name |
|---|---|---|
| 0x00558B00 | `std::list<EGameAction>::~list` | FableWin.pdb (one PDB) |
| 0x008FE93B | CAIStateGroupInfo::~CAIStateGroupInfo | FableWin.pdb (one PDB) |
| 0x0058A724 | CTCInventory::ConstructStyleCardsScreen | Ego_r.pdb, FableWin.pdb |
| 0x005BCF4C | NInventory::CTCInventoryBase::SetQuestPersistFlagForAllItems | Ego_r.pdb, FableWin.pdb |
| 0x005BCA05 | NInventory::CTCInventoryBase::SetQuestPersistentFlagForItems (protected) | Ego_r.pdb, FableWin.pdb |
| 0x00661A60 | CThingCreatureBase::Save | Ego_r.pdb, FableWin.pdb |
| 0x00815870 | CTCHitLocations::GetPCombatFirstHitLocationPosInside, the const overload | Ego_r.pdb, FableWin.pdb |
| 0x009C3510 | CFileInstaller::CActiveFile::OnReadFinished | Ego_r.pdb, FableWin.pdb |
| 0x00A155C0 | CNavigatorQueueManager::RemoveNavigatorFromQueue | Ego_r.pdb, FableWin.pdb |
| 0x00A44610 | CASuspendableProcess::~CASuspendableProcess | Ego_r.pdb, FableWin.pdb |
| 0x00C2DA10 | CSegmentFile::GetPosition | descriptive, the callers' name |
| 0x00C36490 | CSequenceTrack::Finish | descriptive, the caller's name |
| 0x00C363E0 | CSequenceTrack::PostFinish | descriptive |
| 0x00C3A9D0, 0x00C3AA30, 0x00C3AA40 | CBufferedRangeReader's destructor, GetCount and GetPosition | descriptive, shared header |
| 0x00C466B0 | `operator==(const SRegionLookupKey&, const SRegionLookupKey&)` | descriptive, the key class of landed 0x00C466C0 |

libpk has no PDB. The seven descriptive names are in descriptive_names.tsv with the basis "style".
0x00A155C0 is not `list::remove_if`: that forwarder is the separate 0x00A17090.

**The compiler-generated destructor 0x00A44610.** The owner's four conditions (EXTRA_RULES, 2026-12-19):
1. PDB flag: `tpi_flags.py '^CASuspendableProcess$'` prints the destructor with [COMPGEN] in Ego_r.pdb, FableWin.pdb and Ego_d.pdb.
2. Retail bytes: a 5-byte jump to ~CBaseClassNonCopyable 0x0099A300. No vtable pointer is stored.
3. Match: the row grades RELOCATION_MATCH on engine/CASuspendableProcess.h.
4. Name: `??1CASuspendableProcess@@UAE@XZ`, the PDB spelling, which its caller 0x00A44620 binds already.
It has the emission helper of the landed 0x00458C66 (scaffolding, never called). 0x00A44620 is not edited.

**Header opt-ins (new).** All are off by default.

| Header | Opt-in | Text |
|---|---|---|
| engine/CNavigatorQueueManager.h | FABLE_RETAIL_CNAVIGATORQUEUEMANAGER_REMOVE_DECL | RemoveNavigatorFromQueue declared, not inline |
| engine/NInventory_CTCInventoryBase.h | FABLE_RETAIL_CTCINVENTORYBASE_SETQUESTPERSISTENT | two declarations |
| engine/CCategory.h | FABLE_RETAIL_CCATEGORY_SETQUESTPERSISTENT | one declaration |
| engine/CASuspendableProcess.h | FABLE_RETAIL_CASUSPENDABLEPROCESS_IMPLICIT_DTOR | the declared destructor goes |
| libpk/CSegmentFile.h | FABLE_RETAIL_CBUFFEREDRANGEREADER_GETPOSITION | one declaration |
| libpk/CGridCursorOwners.h | FABLE_RETAIL_CSEQUENCETRACK_POSTFINISH | one declaration |

2,534 landed rows include one of the six headers, directly or through another header. Outside this kit none defines an opt-in, so each sees the text it saw before; the size assert in engine/CNavigatorQueueManager.h is pinned to its old line number for that (FABLE_STATIC_ASSERT_AT).
New header: libpk/SRegionLookupKey.h, the 12-byte key of landed 0x00C466C0 and 0x00C46550. If GEN_LIST_6 lands one for this struct first, that one stays.

**Home changes.** Strong to pick-any, bytes unchanged: 0x00558B00 (an STLport instance), 0x008FE93B and 0x009C3510 (inline in the shared class or its owner's file) and 0x00A44610 (implicit). The other homes stay strong.
Every landed row that defines one of the names was compiled and compared with its home (`logs/DEFINERS.tsv`, 16 pairs). The nine copies of the four pick-any homes are identical. The other seven pairs are the include rows below, whose copies of 0x00A155C0 go.

**Include rows.** 0x00A1A0A0, 0x00A1A7E0, 0x00A1CEB0, 0x00A1D290, 0x00A1E370 and 0x00A21640 include 0x00A1CC30's source, and 0x00A224D0 includes 0x00A1CB40's. The header text they see changes with their parent, so they are rows of the kit; the edit is one comment line each. They grade as before, and their copies of RemoveNavigatorFromQueue go. 0x00A224D0 has an identity line in LEAFEQ.tsv: the object of the source it includes loses the copy of 0x00A155C0, so the whole object differs from HEAD, while the row's own function is equal (30 bytes, 2 relocations).
0x0121445B, the unwind funclet of 0x00C363E0, includes its source and is not edited; its test passes.

**Tests.** 0x009C3510's test calls the member of the shared class now. 0x00A1CC30's test defines RemoveNavigatorFromQueue, which the row only calls now; 0x00A21640's test includes it. The other tests are unchanged.

**Proof.** Every edited row grades MATCH or RELOCATION_MATCH, and its graded function equals HEAD's under the respelt names (LEAFEQ.tsv).

**Debt.** None.

**Census.** The residual-text census was run for rows without a cache entry at HEAD: 0x00472C2A 0x00476212 0x004AC940 0x004E1B5D 0x004E26F1 0x004E4045 0x004E769F 0x004EA57F 0x00526D70 0x00527CD0 0x00562FF0 0x0057FDBD 0x005814E5 0x006149B0 0x00630DD0 0x0065B598 0x0066A1C0 0x00672EB0 0x00674300 0x00675310 0x00693EF0 0x006B6610 0x006B7920 0x006C3E80 0x006E2200 0x006E49D0 0x00708BA0 0x0074D600 0x00770D60 0x007891F8 0x00799CD0 0x007AF940 0x007AFD10 0x007B6EF0 0x007B99E0 0x007F47F0 0x00819670 0x0086ECA0 0x008ACD30 0x008AD5F0 0x009C8660 0x009F5C80 0x009FFFC0 0x00A2BBB0 0x00A37A80 0x00A520B0 0x00A54BB0 0x00A74940 0x00A74AC0 0x00A74EA0 0x00A81690 0x00AB2E40 0x00AE95E0 0x00AF6F90 0x00B7CAB0 0x00BDB9F0 0x00CD3211 0x00CE1AF0.

**Left.**
- The four comparators 0x00C46C40, 0x00C46C60, 0x00C46C80 and 0x00C46CA0 are account A's (GEN_LIST_6). They call 0x00C466B0 under an old name until then; their table lines are left as they are.
- 0x00A44620 keeps its present form.
- Other rows keep `_Forward`. They are account A's or stand on other sheets (MEMBERHOMES_1, REVERB_DSPMODULE, SAL_SYSMIXERCTRL).
- 0x004DA6F7, ~CCountedPointer<CTCLightningNode::CLightningBranch>, is one of them, and its callee 0x004D799A keeps an old name. Both have matching sources, but 0x007F2DC0 calls a 53-byte copy of 0x004DA6F7 where the home is a 5-byte jump.
- For the alias table: 0x00558B30 binds 0x00558AA0 and 0x0083D800 binds 0x006A4BA0 under other spellings; 0x00A44A40 and 0x006C2E90 do so for 0x00A44620.
- 0x005BC7A6's self names a class CCategory_Retail; the kit binds NInventory::CCategory::SetQuestPersistentFlagForItems by a table line.
- 0x00711B50, 0x004B9E60 and 0x00A17090 are 5-byte jumps to bodies landed as `list::remove_if`. The bodies look like STLport's `_S_remove_if`. That is a question for the whole family, 0x00A16EB0 included.
- 0x00C3B650 (the other old `OnReadFinished` of the global CActiveFile) is account A's.

**Moves.** EXPECTED_MOVES.tsv (24).

## Landing
- Queue subject: `land: 20 rows, the _Forward stubs and what they call, take their own names, with seven include rows, 24 tracker moves`
- Body: `Link-first (account B, B6, kit B_FORWARD_1): thirteen tail-jump stubs that defined _Forward become the PDB functions they are (inventory, creature, hit location, navigator queue, suspendable process) or the descriptive libpk names their callers use, with four callees and callers. Leaves unchanged; six new header opt-ins, off by default, and libpk/SRegionLookupKey.h. Built at c784639816.`
