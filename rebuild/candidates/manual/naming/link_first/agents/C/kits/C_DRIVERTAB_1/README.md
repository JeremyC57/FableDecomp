# C_DRIVERTAB_1: the five slots of the custom driver's class table get the names of the interface, and the wave data reader its signature

Account C link-first kit, 11 rows. 8 are edited. 3 are unwind rows that include an edited file; only comment lines change in them: the first names the parent function by its present name, or a sentence says which object the code destroys.

## Why

The table 0x012B33F0 is written by the constructor and the destructor of `CDriver` (libpk/CCustomDriver.h). Its five functions were landed one by one, on local classes with names that say something else (`CPathFinding_00c1e280::QueryDistance`, `CAtmosOwner_00c1e570::GetAtmosOwnerId`, ...). So every object that writes the table bound five wrong names. `CWaveDataReader::OnRecord` 0x00C31230 had another signature than the unit that stores its table.

The rows that write the table 0x012B33F0 bind it by its class name already: the constructor 0x00C1E5A0 and the destructor 0x00C1E260. Their class is whole at HEAD; with this kit its five slots have the right names.

## Table 0x012B33F0, `CDriver`, five slots

| Slot | Address | Name at HEAD | Name now | Source of the name |
|---|---|---|---|---|
| 0 | 0x00C1E280 | `CPathFinding_00c1e280::QueryDistance()` | `CDriver::CalculateNumBytesToHold16BitData()` | class record of `LHA::CDriver`, first virtual function (Ego_r.pdb type 0x62D64, FableWin.pdb type 0x70C90) |
| 1 | 0x00C1E300 | `CVtable_012b33f0::Read(void*, long*, long*)` | `CDriver::SyncLoad16BitData(void*, unsigned int&, unsigned int&)` | the same two records, second function |
| 2 | 0x00C1E4D0 | `CAudioOwner_00c1e4d0::GetShortValue()` | `CDriver::GetNumChannels()` | the same two records, third function |
| 3 | 0x00C1E570 | `CAtmosOwner_00c1e570::GetAtmosOwnerId()` | `CDriver::GetSampleRate()` | the same two records, fourth function |
| 4 | 0x00C1E500 | `CReactionFrequency_00c1e500::GetValue()` | `CDriver::GetApproxDurationInSecs()` | the same two records, fifth function |

**Where the table ends.** After slot 4. The next word, 0x012B3404, is the start of another table: Fable.exe stores that address at 0x00C1EAB0 and 0x00C1EB12 (the constructor 0x00C1EAA0 of the base sample class and its destructor). The `_purecall` words that follow at index 7 to 9 and from 12 on belong to that table and the ones behind it.

**Why the interface.** `CDriver` implements `LHA::CDriver` of the vendor's engine interface: the custom driver functions of `CSoundSystem` hand the object out as `LHA::CDriver*`. Each function does what its interface name says: the size of the sample as 16-bit PCM, the load with offset and size, the channel word, the sample rate and the length in seconds of the sample's format. `CDriver` itself has no PDB record; its landed class name is descriptive, and so each function has a line in rebuild/oracles/descriptive_names.tsv with the basis `pdb-type-record+vtable-slot`.

**0x00C31230 `CWaveDataReader::OnRecord` takes the load log and an untyped record**, as 0x00C30F60, which stores its table, and the sister 0x00C313C0 declare it. It is the only slot of the table 0x012B4D3C; the next word, 0x012B4D40, is the start of the next table (stored at 0x00C3116C and 0x00C31218). The local class had three virtual functions that do not exist; they are gone. The code is the same: the function reads the record through a pointer of its own type.

**0x00C2D920 is `CAudioFormat::GetPCMBufferSize`.** The landed row had it on a local class `CSoundFormat`; the class is the 20-byte `CAudioFormat` of libpk/CAudioFormat.h, on which its two callees 0x00C2D800 and 0x00C2D820 are landed. Fable.exe calls it at three places, 0x00C1E2B8, 0x00C1E40F and 0x00C2614C; all three rows are in the kit. The function expands a constructor for an empty 16-bit PCM format at 44.1 kHz; the shared header has it now, behind a switch that only this row sets.

**0x00C26090 `CStreamBuffer::FinishLoading`** calls 0x00C2D920 and the decoder 0x00C34630 by the names of their rows now. The row keeps a derived local class for one member that the shared class does not declare: 0x00C2D7B0 (`CheckPlayable`), whose own row still has a name of another class.

**Tests.** The tests of the five `CDriver` functions and of 0x00C2D920 run the row's own code now; at HEAD they ran a copy of it. They ask for the same results as before, and 0x00C1E300 also for the offset inside a disc block. The tests of 0x00C26090 and 0x00C31230 are as at HEAD: they run a copy.

## Names

See the table above for the five interface names. `CWaveDataReader` and `CAudioFormat` are landed descriptive names; libpk has no PDB record and no RTTI for them.

Renamed functions of the kit:

- 0x00C1E280 `CDriver::CalculateNumBytesToHold16BitData` (at HEAD `?QueryDistance@CPathFinding_00c1e280@@QAEJXZ`)
- 0x00C1E300 `CDriver::SyncLoad16BitData` (at HEAD `?Read@CVtable_012b33f0@@UAEJPAXPAJ1@Z`)
- 0x00C1E4D0 `CDriver::GetNumChannels` (at HEAD `?GetShortValue@CAudioOwner_00c1e4d0@@QAEJXZ`)
- 0x00C1E500 `CDriver::GetApproxDurationInSecs` (at HEAD `?GetValue@CReactionFrequency_00c1e500@@QAEMXZ`)
- 0x00C1E570 `CDriver::GetSampleRate` (at HEAD `?GetAtmosOwnerId@CAtmosOwner_00c1e570@@QAEJXZ`)
- 0x00C2D920 `CAudioFormat::GetPCMBufferSize` (at HEAD `?GetPCMBufferSize@CSoundFormat@@QAEKXZ`)
- 0x00C31230 `CWaveDataReader::OnRecord` (at HEAD `?OnRecord@CWaveDataReader@@UAEXPAXPBUSWaveDataRecord@@@Z`)

## Headers

libpk/CAudioFormat.h gets one constructor behind `FABLE_RETAIL_CAUDIOFORMAT_PCM_CTOR`, off by default; 0x00C2D920 alone sets it. C_BANK_CLASS_1, a later kit, adds another constructor to the same header behind a switch of its own. The other headers, libpk/CCustomDriver.h and libpk/PKCProtectionInstance.h, are used with switches that are there.

## Compiler flags

No flags change.

## Callers

No landed row outside the kit calls one of the renamed functions by its old name. 0x00C267E0 calls 0x00C26090 as `FinishLoading(CPooledResourceManager*, long)`, a second spelling at HEAD already; 0x00C26090 keeps its name here, so this is open naming work.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Tables.** No object of the kit holds a class table: the five rows are the functions in the slots of 0x012B33F0. The rows that write the table are named above; the slots were read in Fable.exe and compared with the names of the kit's rows.
- **Copies that the rows use.** usedcopies.py: 0 used copies and 0 unused copies differ from their home.
- **Copies outside the kit (step 6b).** 0 clashes, 0 copies that differ.
- **Selection change (step 7d).** No home changes its selection.
- **Step 7b (owner link).** No unresolved name and no double definition is gained.
- **Tests.** 11 rows have a test and pass it with the text of the kit (kit_tests.log).
- **Rows that include the headers or a changed source (--headers).** 744 landed rows outside the kit include the changed header. In none of them does the text after the preprocessor change (hdreq.py, the comparison of gate step 4b).
- **Local models.** local_models.py: 11 sources, 0 new models. No row lays a local class over another object by a cast (viewcheck: 0).

**Names closed.** EXPECTED_MOVES.tsv has 14 addresses that got a name: 8 end as agree_descriptive, 3 end as agree_unverified, 3 end as agree_std.

**NONAME lines** (calls to a name without a home, in the objects of the rows): none.

**Signature check** (pdb_sig_check.py): no difference.

**LEFT.tsv.** No line: all 11 rows proved.

**Open work.** 0x00C2D7B0 is landed as `CTCInventory_CheckSlotTypeNegative`; it is a member of `CAudioFormat` (called at the place where 0x00C26090 asks if the data must be decoded). 0x00C347B0 keeps its landed name with an address. Both are naming work for a later kit.

**Not checked.** The game was not run.

**Gate.** The full gate passed on FullDecomp-C bd1d7752d4; stage sha 1d4d1551b4b26f5577c6b49af4bc2e27d52667bf.

## Landing

- Queue subject: land: the custom driver's class table gets the five names of its interface, 11 rows
- Body: 11 rows, 8 of them edited. The five functions in the class table of CDriver stood on local classes with names that say something else. They are the implementation of LHA::CDriver and take its names on the shared header; the PCM size function goes to CAudioFormat, and the wave data reader gets the signature under which its table is stored.
