# C_STRONG_2D: the queue interface of libpk has its class table again in 0x00C4BE80

One row, one header. Follow-up of C_STRONG_2C.

**What was wrong at the head.** 0x00C4BE80, the constructor of `PKCStaticQueue<unsigned long>`, set the switch `FABLE_RETAIL_PKCQUEUE_NOVTABLE`. libpk/PKCStaticQueue.h said for it that Fable.exe has no class table of the interface `PKCQueue`. That is not so. The constructor itself was equal, but its object lacked the table 0x012B8374 and held a wrong copy of 0x00C4BE70.

| in the object of 0x00C4BE80 | head | kit | Fable.exe |
|---|---|---|---|
| constructor of the queue, 0x00C4BE80 | 45 bytes, equal | 45 bytes, equal | 45 bytes |
| constructor of the interface, 0x00C4BE70 | 3 bytes (`mov eax,ecx / ret`), wrong | 9 bytes, equal | 9 bytes |
| class table of the interface, 0x012B8374 | missing | four pure slots | four pure slots (0x00BFEA08) |

## Changes

- Row 0x00C4BE80: the line with the switch is gone, two comment lines are new.
- Header: the switch, its branch with `novtable` and the wrong comment are gone. The comment in their place names the four interface tables: 0x012B3084, 0x012B8014, 0x012B80D8, 0x012B8374. No other row set the switch.
- TABLE_CHANGES.tsv: one new line for the table 0x012B8374. Its witness is the row; the storing instruction 0x00C4BE72 stands in the note.
- VT_ACCEPT.tsv: one line, allowed by account A. vtgate2 objects that no landed row binds 0x012B8374. All four slots are right, and the table is stored once in Fable.exe, in 0x00C4BE70. libpk has no type information that could show the name. Recorded verdict: logs/vt_00c4be80.expected and logs/vtnortti_00c4be80.txt.

0x00C4BE70 has no row and gets none here. Nothing in Fable.exe refers to it.

LATER_ROWS.tsv of C_NSOUND_3 asks to try the switch in 0x00C48F80 and 0x01215A30. They must not get it: Fable.exe has that interface table, at 0x012B8014.

## Results

- builder, at 7ae2d1899b: 1 row proven, 1 table line, 0 lines left
- header proof: 616 rows read the changed header, none has a different text
- strict leaf and headers: 1 of 1 PASS, no SHARED_HEADER_AVAILABLE note
- tests: 1 of 1 PASS
- 3d: orphan_check rc 0
- 6: 2 references, 0 bad; class tables 0 bad with the recorded verdict (vthead.sh, which does not read VT_ACCEPT.tsv, prints 1 refused for the same objection); 6b: 0 clashes
- 7b: gained 0
- tracker: 1 move, 1 expected (012b8374, new, descriptive)
- package gate PASS, pre-check PASS

Hand-written files: the row, the header, DESCRIPTIVE.tsv (1 line), VT_ACCEPT.tsv (1), EXPECTED_MOVES.tsv (1), the note of the line in TABLE_CHANGES.tsv.

## Not checked

- The test is the landed one; it runs the object of the row. It cannot show the missing table: the constructor stores its own table before anything reads the interface's. For that point only the comparison with Fable.exe speaks. No new wrong variants were made.
- No full link and no run of the game.

## Landing

- Queue subject: `land: the queue interface of libpk keeps its class table, as in Fable.exe`
- Body: `The object of 0x00C4BE80 lacked the class table 0x012B8374 of PKCQueue<unsigned long> and wrote 0x00C4BE70 with 3 bytes instead of 9, because a switch of PKCStaticQueue.h left the table out. The switch is gone. No other row reads a different text.`
