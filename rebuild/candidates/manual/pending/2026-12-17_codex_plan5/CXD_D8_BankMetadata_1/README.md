# CXD_D8_BankMetadata_1

Base: 5661359264b925a010079cf9ea3ce75e07f4991c

Eleven decisions, five dependent unwind records and one unresolved caller. The pending check passed against 133 ledger lines. Kit reservation check passed. Scanning 19 addresses found one parked D4 caller at 00c09ae0. Decisions only. No source edits, header claims, builds or measured moves.

## Evidence

Retail table 012b1e24 slot 1 points to 00c09110. FableWin TPI 70b63 with field list 70b62 and engine/LHA_CSystem.h identify ExtractMetaData(const unsigned short*, LHA::CBinaryDataWriter&). The method passes a stack adapter and its +5ch PKCFileManager to 00c172f0. The third argument at +80h is Capacity in libpk/CSoundSystemOwner.h. Its type comes from the caller because this callee ignores it.

The metadata path opens the file, reads chunk 2000h and calls 00c17820. Failure appends “There was a problem serialising the extracted meta data.” The parser passes through 00c31d40, 00c31b50 and 00c31b30 to virtual slot 0 of the writer. Retain the landed PKSerialiseCWriter signature with an unsigned long length. The adapter forwards that 32-bit value to the unsigned int second argument of LHA::CBinaryDataWriter::Write. The seven bytes at 00c088b0 only replace ecx and jump through slot 0. The reader at 00c17940 supplies the established bool Transfer signature and the struct tag of PKSerialiseCParser. No PDB / RTTI name found for the private implementations. Insufficient naming evidence for proven concrete spellings.

## Dependencies

- This folder alone covers 00c09110 and its two unwinds. The earlier g17 reachable pick-any failure remains LEFT for a new proof with shared owner, adapter and both tables. SoundSystem covers other slots of the same owner. The private reader and writer models need coordination with 00c31970 and 00c31b30.
- The parked D4 deleting wrapper 00c09ae0 calls 00c09ad0. Coordinate the common T destructor and table spellings with the other affected units. Recheck the private convention of the static helper at 00c17260 in both copies.
- Orders 152 and 935 contributed 00c17260, 00c172f0 and 00c31990 by agreement. Order 139 supplied the three matching helper unwind records. Coordinate CBankData with libpk/CBankProcessor.h and the three list transfers 00c2f7d0, 00c2fa20 and 00c2fc70. Their owners are separate.

## Additional address references

- 00c08d20  `??0CBinaryDataWriterAdapter@@QAE@AAVCBinaryDataWriter@LHA@@@Z`  
  one-source:00c09110 and engine/LHA_CSystem.h. The ExtractMetaData caller passes the writer reference straight through. Stores table 012b1b40 and the address of the writer at +4.
- 00c09860  `??_GPKSerialiseCWriter@@UAEPAXI@Z`  
  compiler. Slot 1 in the abstract writer table 012b1aa0 resets the base table and conditionally frees the object.
- 00c2ee80  `?Transfer@CBankData@@QAE_NAAUPKSerialiseCParser@@@Z`  
  one-source:00c17940 and libpk/CBankProcessor.h. Established reading caller checks al. Version 1 precedes the three list transfers at +0, +10h and +20h, matching samples, drivers and events in CBankData.
- 012b1aa0  `??_7PKSerialiseCWriter@@6B@`  
  one-source:00c09ad0 and 00c31b30. Abstract writer table has purecall and 00c09860. The stack writer returns to it on leaving the metadata extraction method.
- 012b1b40  `??_7CBinaryDataWriterAdapter@@6B@`  
  one-source:00c08d20 and 00c088b0. Concrete writer table contains the forwarding Transfer and the 00c09ae0 deleting wrapper, with no additional slots before the .lut literal.
