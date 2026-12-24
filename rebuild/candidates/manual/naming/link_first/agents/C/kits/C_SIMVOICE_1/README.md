# C_SIMVOICE_1: five deleting destructors come from their classes, and four constructors stand on the shared classes

Account C link-first kit, 9 rows and three add-only opt-ins in shared headers. It finishes the callers of the destructors that C_IPTR_1 named.

## What changes

| Row | Was | Is | Basis |
|---|---|---|---|
| 0x00419365 | `CNetworkClient::ScalarDeletingDestructor`, calls `Dtor` | ``CNetworkClient::`scalar deleting destructor'`` | slot 0 of the class table 0x0122EDAC (RTTI) |
| 0x00415E67 | `CNetworkServer::ScalarDeletingDestructor`, with a cast | ``CNetworkServer::`scalar deleting destructor'`` | slot 0 of 0x0122ED30 (RTTI) |
| 0x0041977D | `CFrameRateSmoother::ScalarDeletingDestructor`, calls `Dtor` | ``CFrameRateSmoother::`scalar deleting destructor'`` | slot 0 of 0x0122F168 (RTTI) |
| 0x00455E90 | a free function that calls `CSimVoice_dtor` | ``CSimVoice::`scalar deleting destructor'`` | slot 0 of 0x012337AC (RTTI) |
| 0x0045C523 | a free function that calls `DestructMember_00455e59` | ``CSimVoicesDef::`scalar deleting destructor'`` | slot 0 of 0x012337BC (RTTI) |
| 0x00419323 | constructor on local classes | the same constructor on engine/CNetworkClient.h | name unchanged, both PDBs |
| 0x00419747 | constructor on local classes | the same on engine/CFrameRateSmoother.h | name unchanged, both PDBs |
| 0x00455E39 | constructor on local classes | the same on engine/CSimVoice.h | name unchanged, both PDBs |
| 0x00455E72 | constructor with a local CSimVoice | the same with engine/CSimVoice.h | name unchanged, both PDBs |

**Deleting destructors are the compiler's own functions.** So the five rows are Option S thin rows of the constructor that stores the class table: 0x00415E67 and 0x00419365 of 0x00419323, 0x0041977D of 0x00419747, 0x00455E90 of 0x00455E39, 0x0045C523 of 0x00455E72. CNetworkServer's stands in the client's unit because the server's constructor is expanded there, which stores the table 0x0122ED30.

**What was wrong in the units.** In 0x00419323 and 0x00419747 the local classes had a plain virtual function in slot 0, so the objects had no deleting destructor. The tables of 0x00419323, 0x00419747 and 0x00455E39 had one slot; Fable.exe has two, the second is `CInitBaseClass::Validate` 0x0099A340. In 0x00455E72 the deleting destructor was 40 bytes long, not 38: the unit was not compiled for size at that place. All four now have `#pragma optimize("s",on)` behind the includes, as the landed destructors 0x00419352, 0x00419764 and 0x00455E59 do. **Reason for the pragma, per row:** the deleting destructors drop the argument of `operator delete` with `pop ecx` (0x0041937A, 0x00419792, 0x00455EA5, 0x0045C542), which VC7.1 writes only under size optimisation.

**The destructors.** ~CFrameRateSmoother and ~CSimVoice are left to the compiler, as both PDBs have them; the copies in the objects equal 0x00419764 and 0x00455E59. ~CNetworkClient is declared without a body, by the existing opt-in FABLE_RETAIL_CNETWORKCLIENT_CTOR: left to the compiler, VC7.1 writes it out in the deleting destructor (38 bytes), where Fable.exe calls 0x00419352.

**Headers.** All three opt-ins are off by default.
- engine/CNetworkClient.h: `FABLE_RETAIL_CNETWORKCLIENT_EVENTPACKAGE_MEMBER` gives LocalEventPackage its type (Ego_r.pdb) in place of 0x648 bytes.
- engine/CGameEventPackage.h: `FABLE_RETAIL_CGAMEEVENTPACKAGE_CTOR` declares the constructor 0x00419220.
- engine/CSimVoice.h: `FABLE_RETAIL_CSIMVOICE_CTOR` declares the constructor 0x00455E39.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All 9 are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class tables.** vtgate2.py compares every slot with Fable.exe: the five tables are complete and right (2, 2, 2, 2 and 25 slots).
- **Copies.** usedcopies.py finds no copy in the nine objects that differs from its home, the deleting destructors that only a class table uses included. An unused 5-byte `~CNetworkServer` in 0x00419323 has no home in Fable.exe; nothing refers to it.
- **Copies outside the kit (step 6b).** None listed.
- **Selection change (step 7d).** The homes 0x00415E67, 0x00419365, 0x0041977D, 0x00455E90 and 0x0045C523, the five deleting destructors, go from strong to pick-any: the compiler writes them with the class table. No other landed object defines one of them.
- **Tests.** Four tests are new: 0x00415E67, 0x00419365, 0x0041977D and 0x00455E90 delete an object through the class table and check the order (destructor, then free). The first three only printed a line before, the fourth ran a model of its own. The other five are unchanged. All 9 pass, and so do the three of the including rows (logs/kit_tests.log, 12 rows).
- **Including rows (--headers).** 2621 rows and tests include one of the changed headers or units, directly or through other headers. For 10 the text after the preprocessor differs, because CSimVoice.h and the two others have more lines: rows and tests of this kit, and 0x00455E59, 0x0045C50D and 0x00680910. The kit does not edit these three; their objects are the same as at HEAD and their tests pass, so rows.txt has 12 rows.
- **Local models.** None is new (local_models.py).

**Names closed.** EXPECTED_MOVES.tsv: 8 moves to agree_pdb: the five deleting destructors and the destructors 0x00419352, 0x00419764 and 0x00455E59, whose last stand-in callers go with this kit. No name of A's wait list.

**LEFT.tsv.** Empty.

**Still open.** 0x00415E50 `CNetworkServer::CNetworkServer` stands on local classes; its name and bytes are right.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C ee6a18fe6c; stage sha 0eba8147aa21bc92e14349ad4257bdf46ccc93c7.

## Landing

- Queue subject: land: five deleting destructors come from their classes, four constructors stand on the shared classes
- Body: CNetworkClient, CNetworkServer, CFrameRateSmoother, CSimVoice and CSimVoicesDef. The deleting destructors had stand-in names and called their destructors by stand-ins; they are the compiler's own functions now, as thin rows of the constructors. Those four constructors leave their local classes, and their class tables get all slots. Every own function still equals Fable.exe. Three add-only opt-ins.
