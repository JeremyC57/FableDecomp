# The class tables of libpk's queue interface PKCQueue<T> in Fable.exe (ED7, 1 January 2027)

Read from Fable.exe and from objects compiled at 3256e2a54f. Nothing of this is changed in C_STRONG_2C.

| item | queue table (stores) | interface table, four pure slots (0x00BFEA08) | store of the interface table | function that stores it |
|---|---|---|---|---|
| SFileRequest | 0x012B2FC8 (0x00C1AEA6, 0x00C1B350) | 0x012B3084 | 0x00C1B1D4 | 0x00C1B1D0 |
| SDecoderMessage | 0x012B8024 (0x00C48DB7, 0x00C48FA9) | 0x012B8014 | 0x00C48D84 | 0x00C48D80 |
| item of 0x00C49F10 (Pop) | 0x012B80C8 (0x00C49AF6, 0x00C49E10) | 0x012B80D8 | 0x00C49DC4 | 0x00C49DC0 |
| unsigned long | 0x012B8364 (0x00C4BB06, 0x00C4BE90) | 0x012B8374 | 0x00C4BE74 | 0x00C4BE70 |

Each of these addresses stands in the code only at the stores listed. The four functions are `mov eax,ecx / mov [eax],table / ret`, 9 bytes:
the constructor of the interface, written out by the compiler. None of the four has a direct call (E8/E9) or an address word in Fable.exe.
Which interface table belongs to which queue is read from the position (the table or the function stands directly beside the queue's own);
for SFileRequest and SDecoderMessage the compiled object also writes the constructor at the matching place.

## Does 0x00C4BE80 store a table of the interface?

No. It stores only its own table, 0x012B8364, at 0x00C4BE8E. 0x00C48F80 likewise stores only 0x012B8024.
But that does not need the switch FABLE_RETAIL_PKCQUEUE_NOVTABLE: the compiler drops the first of the two stores by itself.

| object | constructor of the queue | constructor of the interface in the object | interface table in the object |
|---|---|---|---|
| 0x00C4BE80 as landed (switch on) | 45 bytes, equal | `mov eax,ecx / ret`, 3 bytes, DIFFERENT from 0x00C4BE70 | none, Fable.exe has 0x012B8374 |
| 0x00C4BE80 without the switch | 45 bytes, equal | 9 bytes, equal to 0x00C4BE70 | four pure slots, as 0x012B8374 |
| 0x00C48F80 as landed (no switch, /EHsc) | 139 bytes, equal | 9 bytes, equal to 0x00C48D80 | four pure slots, as 0x012B8014 |

So the sentence in libpk/PKCStaticQueue.h ("Fable.exe holds no class table of this interface") is wrong, and the switch is wrong for 0x00C4BE80 as well:
with it the object lacks a table that Fable.exe has and writes a different 0x00C4BE70.
Proposal: take the line `#define FABLE_RETAIL_PKCQUEUE_NOVTABLE` out of 0x00C4BE80, take the switch out of the header, and do not set it in 0x00C48F80
(C_NSOUND_3, LATER_ROWS.tsv and the README line about 0x00C48F80 and 0x01215A30 ask for it). 0x00C4BE80 is the only row that sets it.

Not checked: the other readers of the header, the tests, and whether a link check counted the table as an extra name.
