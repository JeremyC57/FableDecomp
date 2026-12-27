# C_BANK_CLASS_2: the last 35 rows of the sound bank's family use its class, CStreamSoundBank, and libpk/CScriptHost.h has no user any more

Account C link-first kit, 46 rows: 35 rows with code of their own and 11 rows that are unwind code of them. Built from account A's hand-over (NE4, agents/A/WIP/NE4/BANK_CLASS_1), of which C_BANK_CLASS_1 was the first part, and on that kit's landed text. No name and no byte changes: every object refers to the same functions as before.

**What changes.** C_BANK_CLASS_1 gave the class with table 0x012B25A8 the one name CStreamSoundBank, in libpk/CStreamSoundBank.h. These rows did not name the class in a function, so they could wait:
- 0x00C0EEF0, 0x00C1D7F0, 0x00C1D9A0, 0x00C1E080, 0x00C1E090, 0x00C1E0C0, 0x00C1E0D0, 0x00C1E0E0, 0x00C1EA20, 0x00C1EA50, 0x00C1EA80, 0x00C1EB30, 0x00C1EBF0, 0x00C308A0, 0x00C30CA0 and 0x00C3AB50 included libpk/CScriptHost.h or set its switches; they include libpk/CStreamSoundBank.h with `FABLE_RETAIL_BANK_CLASS` now.
- 0x00C2E140 declared the class forward.
- The others named it in a comment.

**Rows.** 0x00C0EEF0, 0x00C0F110, 0x00C0F120, 0x00C0F130, 0x00C0F140, 0x00C0F150, 0x00C0F6E0, 0x00C0F8E0, 0x00C0FAE0, 0x00C12E50, 0x00C16E10, 0x00C17260, 0x00C1D7F0, 0x00C1D9A0, 0x00C1E080, 0x00C1E090, 0x00C1E0C0, 0x00C1E0D0, 0x00C1E0E0, 0x00C1EA20, 0x00C1EA50, 0x00C1EA80, 0x00C1EB30, 0x00C1EBF0, 0x00C2E140, 0x00C2E4D0, 0x00C2E610, 0x00C2E7A0, 0x00C2EB00, 0x00C308A0, 0x00C30BE0, 0x00C30CA0, 0x00C30D50, 0x00C3AB50, 0x00C3B0E0; unwind rows 0x012111C0, 0x01211200, 0x01211240, 0x012117A5, 0x012117AD, 0x01211DD3, 0x01211E13, 0x01213C05, 0x01213C1A, 0x01213F90, 0x01213FD0.

**Without users after this kit:** libpk/CScriptHost.h. The file stays as it is; A decides whether it goes.

## Proof

- **Bytes.** Every row's own function was compiled and compared with Fable.exe: the bytes with the relocation fields masked, and the length. All are equal, and every call and data reference with a known name goes to the address it has in Fable.exe.
- **Class tables.** TABLES
- **Copies.** COPIES
- **Copies outside the kit (step 6b).** OUTSIDE
- **Tests.** TESTX
- **Including rows (--headers).** No header changes.
- **Local models.** LOCALS

**Names closed.** EXPECTED_MOVES.tsv: MOVES. No name of A's wait list.

**LEFT.tsv.** LEFTX

**Not checked.** The game was not run.

## Landing

- Queue subject: land: the last 35 rows of the sound bank's family use its class, CStreamSoundBank
- Body: no name and no byte changes. The rows included libpk/CScriptHost.h or named its class in a comment; after this kit nothing uses that header. Built from account A's hand-over (NE4).
